/*
 * MtkBtReset.efi — Pre-boot MediaTek MT7925 USB Bluetooth CONNV3 Subsystem Reset Driver
 *
 * Target: ThinkBook 16p 2025 (G6 ADR) and other MT7925 USB BT (0489:E111, etc.) systems
 *         experiencing bidirectional Windows <-> macOS warm-reboot Bluetooth loss.
 *
 * Mechanism (ported from Linux drivers/bluetooth/btmtk.c v6.18 btmtk_usb_subsys_reset
 * 0x7925 branch and cross-checked with WTLWirelessBt.cpp):
 *   1. Locate MT7925 USB Bluetooth interface 0 via EFI_USB_IO_PROTOCOL.
 *   2. Verify chip ID 0x7925 via vendor control read (0xC0/0x63, reg 0x70010200).
 *      If EP0 is already wedged from a prior crash, attempt one UsbPortReset() + retry.
 *   3. Ensure BT sleep protection bypass (UHW reg 0x18011100 |= BIT(1)).
 *   4. Execute MT7925 CONNV3 BT-only subsystem reset via UHW registers:
 *        - 0x70028610 |= BIT(5); re-read
 *        - 0x70028610 = (val & 0xFFFF00FF) | BIT(13)
 *        - 0x74011890 = 0x00010001 (MTK_EP_RST_IN_OUT_OPT)
 *        - 0x70028610 |= BIT(0)
 *        - Clear UDMA interrupt status: 0x74000024 = 0xFF + read; 0x74000308 = 0xFF + read
 *        - Wait 100 ms, then poll 0x70002510 for BIT(8) (MTK_BT_RST_DONE) up to 1000 ms
 *        - Re-read chip ID (0x70010200) to confirm clean ROM Bootloader state
 *   5. Perform UsbPortReset() + 50 ms settle so host/device endpoint toggles are DATA0.
 *   6. Publish a volatile diagnostic summary to NVRAM variable
 *      4D1FDA02-38C7-4A6A-9CC6-4BCCA8B30102:mtkbt-reset-log (BS|RT only, zero flash writes).
 *
 * Safety:
 *   - Only touches MT7925 BT USB interface 0 (never touches PCIe Wi-Fi 14C3:7925 or other USB devices).
 *   - Every USB control transfer uses a strict 500 ms timeout; never deadlocks boot.
 *   - Never performs USB I/O inside RegisterProtocolNotify or ExitBootServices.
 */

#include "efi_min.h"

/* Standard UEFI GUIDs */
static EFI_GUID gEfiUsbIoProtocolGuid = {
    0x2B2F68D6U, 0x0CD2U, 0x44CFU,
    { 0x8EU, 0x8BU, 0xBBU, 0xA2U, 0x0BU, 0x1BU, 0x5BU, 0x75U }
};

static EFI_GUID gEfiPciIoProtocolGuid = {
    0x4CF5B200U, 0x68B8U, 0x4CA5U,
    { 0x9EU, 0xECU, 0xB2U, 0x3EU, 0x3FU, 0x50U, 0x02U, 0x9AU }
};

static EFI_GUID gEfiUsb2HcProtocolGuid = {
    0x3E745226U, 0x9818U, 0x45B6U,
    { 0xA2U, 0xACU, 0xD7U, 0xCDU, 0x0EU, 0x8BU, 0xA2U, 0xBCU }
};

static const EFI_GUID gEfiEventReadyToBootGuid = {
    0x7CE88FB3U, 0x4BD7U, 0x4679U,
    { 0x87U, 0xA8U, 0xA8U, 0xD8U, 0xDEU, 0xE5U, 0x0DU, 0x2BU }
};

/* OpenCore vendor variable GUID (same namespace as opencore-version) */
static EFI_GUID gOcVendorVariableGuid = {
    0x4D1FDA02U, 0x38C7U, 0x4A6AU,
    { 0x9CU, 0xC6U, 0x4BU, 0xCCU, 0xA8U, 0xB3U, 0x01U, 0x02U }
};

/* MT7925 USB register addresses (Linux btmtk.h / mt792x_regs.h) */
#define MTK_REG_CHIP_ID         0x70010200U
#define MTK_REG_FW_VER          0x80021004U
#define MTK_REG_HW_EMI_CTL      0x18011100U
#define MTK_SLPPROT_BYPASS_BIT  0x00000002U
#define MTK_REG_BT_MISC         0x70002510U
#define MTK_BT_RST_DONE_BIT     0x00000100U
#define MTK_REG_RESET_CONNV3    0x70028610U
#define MTK_REG_EP_RST_OPT      0x74011890U
#define MTK_EP_RST_IN_OUT_OPT   0x00010001U
#define MTK_REG_UDMA_INT_STA_BT 0x74000024U
#define MTK_REG_UDMA_INT_STA_1  0x74000308U

#define MTK_USB_CTRL_TIMEOUT_MS 500U
#define MTK_RST_SETTLE_MS       100U
#define MTK_RST_POLL_STEP_MS    20U
#define MTK_RST_POLL_MAX_TRIES  50U
#define MTK_PORT_RST_SETTLE_MS  50U

#define TARGET_XHC1_VID         0x1022U
#define TARGET_XHC1_PID         0x15B7U
#define MTK_CONNECT_RETRIES     3U
#define MTK_CONNECT_RETRY_MS    150U

/* Global Boot-Services state (reclaimed automatically on ExitBootServices) */
static EFI_BOOT_SERVICES    *gBS            = NULL;
static EFI_RUNTIME_SERVICES *gRT            = NULL;
static EFI_EVENT             gUsbNotifyEvt  = NULL;
static EFI_EVENT             gTimerEvt      = NULL;
static EFI_EVENT             gReadyToBootEv = NULL;
static VOID                 *gUsbReg        = NULL;
static BOOLEAN               gResetDone     = FALSE;
static BOOLEAN               gInProgress    = FALSE;
static BOOLEAN               gTimerArmed    = FALSE;

/* Tiny freestanding string/log builder */
static char   gLogBuf[256];
static UINT32 gLogLen = 0;

static void LogReset(void) {
    gLogLen = 0;
    gLogBuf[0] = '\0';
}

static void LogChar(char c) {
    if (gLogLen + 1 < sizeof(gLogBuf)) {
        gLogBuf[gLogLen++] = c;
        gLogBuf[gLogLen] = '\0';
    }
}

static void LogStr(const char *s) {
    while (*s) {
        LogChar(*s++);
    }
}

static void LogHex(UINT32 val, UINT32 digits) {
    static const char kHex[] = "0123456789abcdef";
    for (UINT32 i = digits; i > 0; i--) {
        UINT32 shift = (i - 1) * 4;
        LogChar(kHex[(val >> shift) & 0xFU]);
    }
}

static void LogDec(UINT32 val) {
    char tmp[12];
    UINT32 n = 0;
    if (val == 0) {
        LogChar('0');
        return;
    }
    while (val > 0 && n < sizeof(tmp)) {
        tmp[n++] = (char)('0' + (val % 10U));
        val /= 10U;
    }
    while (n > 0) {
        LogChar(tmp[--n]);
    }
}

static void PublishLog(void) {
    static CHAR16 kVarName[] = u"mtkbt-reset-log";
    if (!gRT || !gRT->SetVariable) {
        return;
    }
    (void)gRT->SetVariable(
        kVarName,
        &gOcVendorVariableGuid,
        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
        (UINTN)gLogLen,
        gLogBuf
    );
}

static void SleepMs(UINT32 ms) {
    if (gBS && gBS->Stall && ms > 0) {
        gBS->Stall((UINTN)ms * 1000ULL);
    }
}

static BOOLEAN IsTargetMt7925UsbId(UINT16 vid, UINT16 pid) {
    /* Primary ThinkBook 16p 2025 (G6 ADR): Foxconn / MT7925 */
    if (vid == 0x0489U && (pid == 0xE111U || pid == 0xE113U || pid == 0xE118U || pid == 0xE11EU)) {
        return TRUE;
    }
    /* MediaTek reference / AMD RZ717 MT7925 */
    if (vid == 0x0E8DU && (pid == 0x7925U || pid == 0x0717U || pid == 0xE025U)) {
        return TRUE;
    }
    /* AzureWave / IMC MT7925 variants */
    if (vid == 0x13D3U && (pid == 0x3602U || pid == 0x3603U || pid == 0x3604U)) {
        return TRUE;
    }
    return FALSE;
}

static UINT32 ReadLe32(const UINT8 b[4]) {
    return (UINT32)b[0]
         | ((UINT32)b[1] << 8)
         | ((UINT32)b[2] << 16)
         | ((UINT32)b[3] << 24);
}

static void WriteLe32(UINT8 b[4], UINT32 v) {
    b[0] = (UINT8)(v & 0xFFU);
    b[1] = (UINT8)((v >> 8) & 0xFFU);
    b[2] = (UINT8)((v >> 16) & 0xFFU);
    b[3] = (UINT8)((v >> 24) & 0xFFU);
}

/* btmtk_usb_reg_read: bmRequestType 0xC0, bRequest 0x63 */
static BOOLEAN MtkRegRead(EFI_USB_IO_PROTOCOL *UsbIo, UINT32 Reg, UINT32 *OutVal) {
    EFI_USB_DEVICE_REQUEST Req;
    UINT8  Buf[4] = { 0, 0, 0, 0 };
    UINT32 UsbStatus = 0;

    Req.RequestType = 0xC0U;
    Req.Request     = 0x63U;
    Req.Value       = (UINT16)(Reg >> 16);
    Req.Index       = (UINT16)(Reg & 0xFFFFU);
    Req.Length      = 4U;

    EFI_STATUS St = UsbIo->UsbControlTransfer(
        UsbIo, &Req, EfiUsbDataIn, MTK_USB_CTRL_TIMEOUT_MS, Buf, 4U, &UsbStatus
    );
    if (EFI_ERROR(St) || UsbStatus != 0) {
        return FALSE;
    }
    *OutVal = ReadLe32(Buf);
    return TRUE;
}

/* btmtk_usb_uhw_reg_read: bmRequestType 0xDE, bRequest 0x01 */
static BOOLEAN MtkUhwRead(EFI_USB_IO_PROTOCOL *UsbIo, UINT32 Reg, UINT32 *OutVal) {
    EFI_USB_DEVICE_REQUEST Req;
    UINT8  Buf[4] = { 0, 0, 0, 0 };
    UINT32 UsbStatus = 0;

    Req.RequestType = 0xDEU;
    Req.Request     = 0x01U;
    Req.Value       = (UINT16)(Reg >> 16);
    Req.Index       = (UINT16)(Reg & 0xFFFFU);
    Req.Length      = 4U;

    EFI_STATUS St = UsbIo->UsbControlTransfer(
        UsbIo, &Req, EfiUsbDataIn, MTK_USB_CTRL_TIMEOUT_MS, Buf, 4U, &UsbStatus
    );
    if (EFI_ERROR(St) || UsbStatus != 0) {
        return FALSE;
    }
    *OutVal = ReadLe32(Buf);
    return TRUE;
}

/* btmtk_usb_uhw_reg_write: bmRequestType 0x5E, bRequest 0x02 */
static BOOLEAN MtkUhwWrite(EFI_USB_IO_PROTOCOL *UsbIo, UINT32 Reg, UINT32 Val) {
    EFI_USB_DEVICE_REQUEST Req;
    UINT8  Buf[4];
    UINT32 UsbStatus = 0;

    WriteLe32(Buf, Val);
    Req.RequestType = 0x5EU;
    Req.Request     = 0x02U;
    Req.Value       = (UINT16)(Reg >> 16);
    Req.Index       = (UINT16)(Reg & 0xFFFFU);
    Req.Length      = 4U;

    EFI_STATUS St = UsbIo->UsbControlTransfer(
        UsbIo, &Req, EfiUsbDataOut, MTK_USB_CTRL_TIMEOUT_MS, Buf, 4U, &UsbStatus
    );
    return (!EFI_ERROR(St) && UsbStatus == 0) ? TRUE : FALSE;
}

static BOOLEAN ResetMt7925Device(EFI_USB_IO_PROTOCOL *UsbIo,
                                 UINT16               Vid,
                                 UINT16               Pid,
                                 const char          *Stage,
                                 UINT32               ConnMode,
                                 EFI_STATUS           ConnSt,
                                 UINT32               H0,
                                 UINT32               H1,
                                 UINT32               TryIdx) {
    UINT32 ChipId = 0;
    UINT32 FwVer  = 0;
    UINT32 Val    = 0;

    LogReset();
    LogStr("v1.1 stg=");
    LogStr(Stage);
    LogStr(" conn=");
    LogDec(ConnMode);
    if (ConnMode > 0) {
        LogChar('(');
        LogHex((UINT32)(ConnSt & 0xFFU), 2);
        LogChar(')');
    }
    LogStr(" h=");
    LogDec(H0);
    LogStr("->");
    LogDec(H1);
    if (TryIdx > 0) {
        LogStr(" try=");
        LogDec(TryIdx);
    }
    LogStr(" dev=");
    LogHex(Vid, 4);
    LogChar(':');
    LogHex(Pid, 4);

    /* Step 1: Read Chip ID (with one UsbPortReset recovery if EP0 was wedged) */
    if (!MtkRegRead(UsbIo, MTK_REG_CHIP_ID, &ChipId)) {
        LogStr(" id0=fail pr0=");
        EFI_STATUS Pr0 = UsbIo->UsbPortReset(UsbIo);
        LogHex((UINT32)(Pr0 & 0xFFFFFFFFU), 2);
        SleepMs(150);
        if (!MtkRegRead(UsbIo, MTK_REG_CHIP_ID, &ChipId)) {
            LogStr(" id1=fail");
            PublishLog();
            return FALSE;
        }
    }

    LogStr(" id=");
    LogHex(ChipId & 0xFFFFU, 4);

    if ((ChipId & 0xFFFFU) != 0x7925U) {
        LogStr(" skip=not7925");
        PublishLog();
        return FALSE;
    }

    if (MtkRegRead(UsbIo, MTK_REG_FW_VER, &FwVer)) {
        LogStr(" fw=");
        LogHex(FwVer, 8);
    }

    /* Step 2: Best-effort SLPPROT bypass so UHW/BT core answers cleanly */
    if (MtkUhwRead(UsbIo, MTK_REG_HW_EMI_CTL, &Val)) {
        LogStr(" slp=");
        LogHex(Val, 8);
        if ((Val & MTK_SLPPROT_BYPASS_BIT) == 0) {
            (void)MtkUhwWrite(UsbIo, MTK_REG_HW_EMI_CTL, Val | MTK_SLPPROT_BYPASS_BIT);
        }
    } else {
        LogStr(" slp=err");
    }

    /* Step 3: MT7925 CONNV3 BT-only subsystem reset (Linux btmtk_usb_subsys_reset 0x7925) */
    if (!MtkUhwRead(UsbIo, MTK_REG_RESET_CONNV3, &Val)) {
        LogStr(" c3r1=err");
        PublishLog();
        return FALSE;
    }
    LogStr(" c3=");
    LogHex(Val, 8);

    Val |= (1U << 5);
    if (!MtkUhwWrite(UsbIo, MTK_REG_RESET_CONNV3, Val) ||
        !MtkUhwRead(UsbIo, MTK_REG_RESET_CONNV3, &Val)) {
        LogStr(" c3w5=err");
        PublishLog();
        return FALSE;
    }

    Val = (Val & 0xFFFF00FFU) | (1U << 13);
    if (!MtkUhwWrite(UsbIo, MTK_REG_RESET_CONNV3, Val) ||
        !MtkUhwWrite(UsbIo, MTK_REG_EP_RST_OPT, MTK_EP_RST_IN_OUT_OPT) ||
        !MtkUhwRead(UsbIo, MTK_REG_RESET_CONNV3, &Val)) {
        LogStr(" c3w13=err");
        PublishLog();
        return FALSE;
    }

    Val |= 1U;
    if (!MtkUhwWrite(UsbIo, MTK_REG_RESET_CONNV3, Val) ||
        !MtkUhwWrite(UsbIo, MTK_REG_UDMA_INT_STA_BT, 0xFFU) ||
        !MtkUhwRead(UsbIo, MTK_REG_UDMA_INT_STA_BT, &Val) ||
        !MtkUhwWrite(UsbIo, MTK_REG_UDMA_INT_STA_1, 0xFFU) ||
        !MtkUhwRead(UsbIo, MTK_REG_UDMA_INT_STA_1, &Val)) {
        LogStr(" c3trig=err");
        PublishLog();
        return FALSE;
    }

    SleepMs(MTK_RST_SETTLE_MS);

    /* Step 4: Poll MTK_BT_MISC (0x70002510) for MTK_BT_RST_DONE (0x100) */
    BOOLEAN RstDone = FALSE;
    UINT32  PollMs  = 0;
    UINT32  MiscVal = 0;
    for (UINT32 i = 0; i < MTK_RST_POLL_MAX_TRIES; i++) {
        if (MtkUhwRead(UsbIo, MTK_REG_BT_MISC, &MiscVal) &&
            (MiscVal & MTK_BT_RST_DONE_BIT) != 0) {
            RstDone = TRUE;
            break;
        }
        SleepMs(MTK_RST_POLL_STEP_MS);
        PollMs += MTK_RST_POLL_STEP_MS;
    }

    LogStr(RstDone ? " rst=ok(" : " rst=tmo(");
    LogDec(PollMs);
    LogStr("ms,");
    LogHex(MiscVal, 4);
    LogChar(')');

    /* Step 5: Confirm chip ID after reset */
    UINT32 ChipIdAfter = 0;
    if (MtkRegRead(UsbIo, MTK_REG_CHIP_ID, &ChipIdAfter)) {
        LogStr(" id2=");
        LogHex(ChipIdAfter & 0xFFFFU, 4);
    } else {
        LogStr(" id2=err");
    }

    /* Step 6: USB Port Reset to resync host/device endpoint DATA0 toggles */
    EFI_STATUS Pr = UsbIo->UsbPortReset(UsbIo);
    LogStr(" pr=");
    LogHex((UINT32)(Pr & 0xFFFFFFFFU), 2);
    SleepMs(MTK_PORT_RST_SETTLE_MS);

    PublishLog();
    return TRUE;
}

static void CloseHelperEvents(void) {
    if (!gBS) {
        return;
    }
    if (gTimerEvt) {
        (void)gBS->SetTimer(gTimerEvt, TimerCancel, 0);
    }
    if (gUsbNotifyEvt) {
        (void)gBS->CloseEvent(gUsbNotifyEvt);
        gUsbNotifyEvt = NULL;
    }
}

static EFI_USB_IO_PROTOCOL *FindMt7925UsbIo(UINT16 *OutVid, UINT16 *OutPid, UINT32 *OutHandleCount) {
    UINTN       Count   = 0;
    EFI_HANDLE *Handles = NULL;
    EFI_USB_IO_PROTOCOL *Found = NULL;

    EFI_STATUS St = gBS->LocateHandleBuffer(
        ByProtocol, &gEfiUsbIoProtocolGuid, NULL, &Count, &Handles
    );
    if (OutHandleCount) {
        *OutHandleCount = (!EFI_ERROR(St)) ? (UINT32)Count : 0U;
    }

    if (!EFI_ERROR(St) && Handles != NULL && Count > 0) {
        for (UINTN i = 0; i < Count; i++) {
            EFI_USB_IO_PROTOCOL *UsbIo = NULL;
            if (EFI_ERROR(gBS->HandleProtocol(Handles[i], &gEfiUsbIoProtocolGuid, (VOID **)&UsbIo)) ||
                UsbIo == NULL) {
                continue;
            }
            EFI_USB_DEVICE_DESCRIPTOR DevDesc;
            if (EFI_ERROR(UsbIo->UsbGetDeviceDescriptor(UsbIo, &DevDesc))) {
                continue;
            }
            if (!IsTargetMt7925UsbId(DevDesc.IdVendor, DevDesc.IdProduct)) {
                continue;
            }
            EFI_USB_INTERFACE_DESCRIPTOR IntfDesc;
            if (EFI_ERROR(UsbIo->UsbGetInterfaceDescriptor(UsbIo, &IntfDesc))) {
                continue;
            }
            if (IntfDesc.InterfaceNumber != 0) {
                continue;
            }
            if (OutVid) { *OutVid = DevDesc.IdVendor; }
            if (OutPid) { *OutPid = DevDesc.IdProduct; }
            Found = UsbIo;
            break;
        }
    }

    if (Handles != NULL) {
        (void)gBS->FreePool(Handles);
    }
    return Found;
}

static EFI_STATUS ConnectXhc1Controller(BOOLEAN *OutMatched) {
    if (OutMatched) {
        *OutMatched = FALSE;
    }
    if (!gBS || !gBS->ConnectController) {
        return EFI_NOT_FOUND;
    }

    UINTN       Count   = 0;
    EFI_HANDLE *Handles = NULL;
    EFI_STATUS  Ret     = EFI_NOT_FOUND;

    EFI_STATUS St = gBS->LocateHandleBuffer(
        ByProtocol, &gEfiPciIoProtocolGuid, NULL, &Count, &Handles
    );
    if (!EFI_ERROR(St) && Handles != NULL && Count > 0) {
        for (UINTN i = 0; i < Count; i++) {
            EFI_PCI_IO_PROTOCOL *PciIo = NULL;
            if (EFI_ERROR(gBS->HandleProtocol(Handles[i], &gEfiPciIoProtocolGuid, (VOID **)&PciIo)) ||
                PciIo == NULL) {
                continue;
            }
            UINT32 VidPid = 0;
            if (EFI_ERROR(PciIo->Pci.Read(PciIo, EfiPciIoWidthUint32, 0x00U, 1U, &VidPid))) {
                continue;
            }
            if ((VidPid & 0xFFFFU) == TARGET_XHC1_VID && ((VidPid >> 16) & 0xFFFFU) == TARGET_XHC1_PID) {
                if (OutMatched) {
                    *OutMatched = TRUE;
                }
                Ret = gBS->ConnectController(Handles[i], NULL, NULL, TRUE);
                break;
            }
        }
    }

    if (Handles != NULL) {
        (void)gBS->FreePool(Handles);
    }
    return Ret;
}

static EFI_STATUS ConnectAllUsb2Controllers(UINT32 *OutConnectedCount) {
    if (OutConnectedCount) {
        *OutConnectedCount = 0;
    }
    if (!gBS || !gBS->ConnectController) {
        return EFI_NOT_FOUND;
    }

    UINTN       Count   = 0;
    EFI_HANDLE *Handles = NULL;
    EFI_STATUS  LastSt  = EFI_NOT_FOUND;

    EFI_STATUS St = gBS->LocateHandleBuffer(
        ByProtocol, &gEfiUsb2HcProtocolGuid, NULL, &Count, &Handles
    );
    if (!EFI_ERROR(St) && Handles != NULL && Count > 0) {
        for (UINTN i = 0; i < Count; i++) {
            LastSt = gBS->ConnectController(Handles[i], NULL, NULL, TRUE);
            if (OutConnectedCount) {
                (*OutConnectedCount)++;
            }
        }
    }

    if (Handles != NULL) {
        (void)gBS->FreePool(Handles);
    }
    return LastSt;
}

static BOOLEAN ScanAndReset(const char *Stage, BOOLEAN AllowForceConnect) {
    if (gResetDone || gInProgress || !gBS) {
        return gResetDone;
    }
    gInProgress = TRUE;

    UINT16 Vid = 0;
    UINT16 Pid = 0;
    UINT32 H0  = 0;
    UINT32 H1  = 0;
    UINT32 ConnMode = 0;
    UINT32 TryIdx   = 0;
    EFI_STATUS ConnSt = EFI_SUCCESS;

    EFI_USB_IO_PROTOCOL *UsbIo = FindMt7925UsbIo(&Vid, &Pid, &H0);
    H1 = H0;

    if (UsbIo == NULL && AllowForceConnect) {
        /* First prioritize XHC1 (1022:15B7) recursive connect + up to 3x150ms retries */
        BOOLEAN MatchedXhc1 = FALSE;
        ConnSt = ConnectXhc1Controller(&MatchedXhc1);
        if (MatchedXhc1) {
            ConnMode = 1U;
            for (UINT32 t = 1U; t <= MTK_CONNECT_RETRIES; t++) {
                TryIdx = t;
                UsbIo = FindMt7925UsbIo(&Vid, &Pid, &H1);
                if (UsbIo != NULL) {
                    break;
                }
                if (t < MTK_CONNECT_RETRIES) {
                    SleepMs(MTK_CONNECT_RETRY_MS);
                    (void)ConnectXhc1Controller(&MatchedXhc1);
                }
            }
        }

        /* Fallback: recursively connect all EFI_USB2_HC_PROTOCOL controllers if still not found */
        if (UsbIo == NULL) {
            UINT32 HcCnt = 0;
            ConnSt = ConnectAllUsb2Controllers(&HcCnt);
            if (HcCnt > 0) {
                ConnMode = 2U;
                SleepMs(MTK_CONNECT_RETRY_MS);
                TryIdx++;
                UsbIo = FindMt7925UsbIo(&Vid, &Pid, &H1);
            }
        }
    }

    if (UsbIo != NULL) {
        (void)ResetMt7925Device(UsbIo, Vid, Pid, Stage, ConnMode, ConnSt, H0, H1, TryIdx);
        gResetDone = TRUE;
        CloseHelperEvents();
    } else {
        LogReset();
        LogStr("v1.1 stg=");
        LogStr(Stage);
        LogStr(" notfound conn=");
        LogDec(ConnMode);
        if (ConnMode > 0) {
            LogChar('(');
            LogHex((UINT32)(ConnSt & 0xFFU), 2);
            LogChar(')');
        }
        LogStr(" h=");
        LogDec(H0);
        LogStr("->");
        LogDec(H1);
        LogStr(" try=");
        LogDec(TryIdx);
        PublishLog();
    }

    gInProgress = FALSE;
    return gResetDone;
}

static VOID EFIAPI OnDeferredTimer(EFI_EVENT Event, VOID *Context) {
    (void)Event;
    (void)Context;
    gTimerArmed = FALSE;
    if (!gResetDone) {
        (void)ScanAndReset("timer", FALSE);
    }
}

/*
 * NEVER perform USB I/O or UsbPortReset inside RegisterProtocolNotify:
 * UsbBusDxe is mid-enumeration (e.g., installing interfaces 0/1/2).
 * Only arm a 250 ms one-shot timer so enumeration finishes cleanly first.
 */
static VOID EFIAPI OnUsbIoInstalled(EFI_EVENT Event, VOID *Context) {
    (void)Event;
    (void)Context;
    if (gResetDone || gTimerArmed || !gBS || !gTimerEvt) {
        return;
    }
    if (!EFI_ERROR(gBS->SetTimer(gTimerEvt, TimerRelative, 250ULL * 10000ULL))) {
        gTimerArmed = TRUE;
    }
}

static VOID EFIAPI OnReadyToBoot(EFI_EVENT Event, VOID *Context) {
    (void)Event;
    (void)Context;
    if (gTimerEvt && gBS) {
        (void)gBS->SetTimer(gTimerEvt, TimerCancel, 0);
    }
    if (!gResetDone) {
        (void)ScanAndReset("rtb", TRUE);
    }
}

EFI_STATUS EFIAPI EfiMain(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    (void)ImageHandle;
    if (!SystemTable || !SystemTable->BootServices) {
        return EFI_SUCCESS;
    }

    gBS = SystemTable->BootServices;
    gRT = SystemTable->RuntimeServices;

    /* Stage 1: Scan immediately; if BIOS lazy-enumerated USB, force ConnectController on XHC1/USB2HC */
    if (ScanAndReset("entry", TRUE)) {
        return EFI_SUCCESS;
    }

    /* Stage 2: Deferred timer triggered when OpenCore ConnectDrivers enumerates USB */
    if (!EFI_ERROR(gBS->CreateEvent(
            EVT_TIMER | EVT_NOTIFY_SIGNAL, TPL_CALLBACK, OnDeferredTimer, NULL, &gTimerEvt))) {
        if (!EFI_ERROR(gBS->CreateEvent(
                EVT_NOTIFY_SIGNAL, TPL_CALLBACK, OnUsbIoInstalled, NULL, &gUsbNotifyEvt))) {
            (void)gBS->RegisterProtocolNotify(&gEfiUsbIoProtocolGuid, gUsbNotifyEvt, &gUsbReg);
        }
    }

    /* Stage 3: ReadyToBoot final safety net (runs before macOS boot.efi or Windows bootmgfw.efi) */
    if (gBS->CreateEventEx) {
        (void)gBS->CreateEventEx(
            EVT_NOTIFY_SIGNAL,
            TPL_CALLBACK,
            OnReadyToBoot,
            NULL,
            &gEfiEventReadyToBootGuid,
            &gReadyToBootEv
        );
    }

    return EFI_SUCCESS;
}
