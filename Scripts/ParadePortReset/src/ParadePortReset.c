/*
 * ParadePortReset.efi v1.1 — Pre-boot Parade Dual-Tier Hub (1DA0:5511 SS / 1DA0:55A1 HS)
 *                            Port 1 Synchronized VBUS Power-Cycle Driver
 *
 * Target: ThinkBook 16p 2025 (G6 ADR) experiencing bidirectional Windows <-> macOS
 *         warm-reboot USB drive loss (USB\SET_ADDRESS_FAILURE) on the external USB-A
 *         port wired to Parade Hub Port 1 (XHC1 1022:15B7 -> 1DA0:5511 SS / 1DA0:55A1 HS).
 *
 * v1.1 improvements:
 *   - Locate XHC1 (1022:15B7) directly via EFI_PCI_IO_PROTOCOL so lazy BIOS USB init
 *     never hides XHC1 before OpenCore ConnectDrivers runs.
 *   - If either Parade half (1DA0:5511 SS or 1DA0:55A1 HS) is missing on initial scan,
 *     call gBS->ConnectController(Xhc1Handle, NULL, NULL, TRUE) with up to 3x150ms retries.
 *   - Fallback scan via EFI_USB_IO_PROTOCOL if firmware exposes hub handles directly.
 *   - Extended volatile diagnostic log (c=, uio=, rp=, err=) with zero flash writes.
 *
 * Safety:
 *   - Strictly touches Port 1 only (never touches Port 2 Logitech receiver or Port 5 MT7925 BT).
 *   - Automatically skips power-cycling if OpenCore itself booted from XHC1 USB media.
 *   - Strict per-transfer USB timeouts; never blocks boot or writes non-volatile NVRAM.
 */

#include "efi_min.h"

/* Standard UEFI GUIDs */
static EFI_GUID gEfiLoadedImageProtocolGuid = {
    0x5B1B31A1U, 0x9562U, 0x11D2U,
    { 0x8EU, 0x3FU, 0x00U, 0xA0U, 0xC9U, 0x69U, 0x72U, 0x3BU }
};

static EFI_GUID gEfiDevicePathProtocolGuid = {
    0x09576E91U, 0x6D3FU, 0x11D2U,
    { 0x8EU, 0x39U, 0x00U, 0xA0U, 0xC9U, 0x69U, 0x72U, 0x3BU }
};

static EFI_GUID gEfiPciIoProtocolGuid = {
    0x4CF5B200U, 0x68B8U, 0x4CA5U,
    { 0x9EU, 0xECU, 0xB2U, 0x3EU, 0x3FU, 0x50U, 0x02U, 0x9AU }
};

static EFI_GUID gEfiUsb2HcProtocolGuid = {
    0x3E745226U, 0x9818U, 0x45B6U,
    { 0xA2U, 0xACU, 0xD7U, 0xCDU, 0x0EU, 0x8BU, 0xA2U, 0xBCU }
};

static EFI_GUID gEfiUsbIoProtocolGuid = {
    0x2B2F68D6U, 0x0CD2U, 0x44CFU,
    { 0x8EU, 0x8BU, 0xBBU, 0xA2U, 0x0BU, 0x1BU, 0x5BU, 0x75U }
};

static const EFI_GUID gEfiEventReadyToBootGuid = {
    0x7CE88FB3U, 0x4BD7U, 0x4679U,
    { 0x87U, 0xA8U, 0xA8U, 0xD8U, 0xDEU, 0xE5U, 0x0DU, 0x2BU }
};

/* OpenCore vendor variable GUID (same namespace as opencore-version / mtkbt-reset-log) */
static EFI_GUID gOcVendorVariableGuid = {
    0x4D1FDA02U, 0x38C7U, 0x4A6AU,
    { 0x9CU, 0xC6U, 0x4BU, 0xCCU, 0xA8U, 0xB3U, 0x01U, 0x02U }
};

/* Hardware IDs */
#define TARGET_XHC_VID          0x1022U
#define TARGET_XHC_PID          0x15B7U /* AMD XHC1 hosting Parade dual-tier hub */
#define PARADE_VID              0x1DA0U
#define PARADE_PID_SS           0x5511U
#define PARADE_PID_HS           0x55A1U
#define USB_CLASS_HUB           0x09U

/* Strictly Port 1 ONLY (Port 2 = Logitech receiver, Port 5 = MT7925 BT) */
#define TARGET_HUB_PORT         1U

/* USB Hub Class requests */
#define USB_REQ_GET_STATUS      0x00U
#define USB_REQ_CLEAR_FEATURE   0x01U
#define USB_REQ_SET_FEATURE     0x03U
#define USB_REQ_GET_DESCRIPTOR  0x06U
#define USB_FEAT_PORT_POWER     0x0008U

#define USB_PROBE_TIMEOUT_MS    150U
#define USB_CTRL_TIMEOUT_MS     500U
#define POWER_OFF_HOLD_MS       300U
#define POWER_ON_SETTLE_MS      360U /* >= bPwrOn2PwrGood (350 ms) */
#define CONNECT_RETRIES         3U
#define CONNECT_RETRY_MS        150U
#define MAX_SCAN_USB_ADDR       64U

/* Global Boot-Services state */
static EFI_BOOT_SERVICES        *gBS            = NULL;
static EFI_RUNTIME_SERVICES     *gRT            = NULL;
static EFI_DEVICE_PATH_PROTOCOL *gBootDevPath   = NULL;
static EFI_EVENT                 gReadyToBootEv = NULL;
static BOOLEAN                   gDone          = FALSE;
static BOOLEAN                   gInProgress    = FALSE;

/* Aligned DMA scratch buffers */
static __attribute__((aligned(16))) EFI_USB_DEVICE_DESCRIPTOR gDevDescBuf;
static __attribute__((aligned(16))) UINT8                     gStatusBuf[8];

/* Freestanding compact log builder */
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
    static CHAR16 kVarName[] = u"parade-port-reset-log";
    if (!gRT || !gRT->SetVariable) {
        return;
    }
    /* Volatile BS|RT only: zero flash writes, compatible with DisableVariableWrite=True */
    (void)gRT->SetVariable(
        kVarName,
        &gOcVendorVariableGuid,
        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
        (UINTN)gLogLen,
        gLogBuf
    );
}

static void SleepMs(UINT32 ms) {
    if (!gBS || !gBS->Stall) {
        return;
    }
    while (ms > 0) {
        UINT32 chunk = (ms > 50U) ? 50U : ms;
        (void)gBS->Stall((UINTN)chunk * 1000ULL);
        ms -= chunk;
    }
}

/* DevicePath utilities */
static UINT16 DpNodeLen(const EFI_DEVICE_PATH_PROTOCOL *Node) {
    return (UINT16)((UINT16)Node->Length[0] | ((UINT16)Node->Length[1] << 8));
}

static BOOLEAN DpIsEnd(const EFI_DEVICE_PATH_PROTOCOL *Node) {
    return (Node->Type == DP_TYPE_END && Node->SubType == DP_SUBTYPE_END_ENTIRE) ? TRUE : FALSE;
}

static UINTN DpPrefixByteLen(const EFI_DEVICE_PATH_PROTOCOL *Dp) {
    if (!Dp) {
        return 0;
    }
    const UINT8 *Base = (const UINT8 *)Dp;
    const UINT8 *Cur  = Base;
    for (UINT32 guard = 0; guard < 64U; guard++) {
        const EFI_DEVICE_PATH_PROTOCOL *Node = (const EFI_DEVICE_PATH_PROTOCOL *)Cur;
        UINT16 Len = DpNodeLen(Node);
        if (Len < 4U) {
            return 0;
        }
        if (DpIsEnd(Node)) {
            return (UINTN)(Cur - Base);
        }
        Cur += Len;
    }
    return 0;
}

static BOOLEAN DpContainsUsbNode(const EFI_DEVICE_PATH_PROTOCOL *Dp) {
    if (!Dp) {
        return FALSE;
    }
    const UINT8 *Cur = (const UINT8 *)Dp;
    for (UINT32 guard = 0; guard < 64U; guard++) {
        const EFI_DEVICE_PATH_PROTOCOL *Node = (const EFI_DEVICE_PATH_PROTOCOL *)Cur;
        UINT16 Len = DpNodeLen(Node);
        if (Len < 4U || DpIsEnd(Node)) {
            break;
        }
        if (Node->Type == DP_TYPE_MESSAGING &&
            (Node->SubType == DP_SUBTYPE_MSG_USB ||
             Node->SubType == DP_SUBTYPE_MSG_USB_CLS ||
             Node->SubType == DP_SUBTYPE_MSG_USB_WWID)) {
            return TRUE;
        }
        Cur += Len;
    }
    return FALSE;
}

static BOOLEAN DpHasPrefix(const EFI_DEVICE_PATH_PROTOCOL *Full,
                           const EFI_DEVICE_PATH_PROTOCOL *Prefix) {
    UINTN PrefixLen = DpPrefixByteLen(Prefix);
    UINTN FullLen   = DpPrefixByteLen(Full);
    if (PrefixLen == 0 || FullLen < PrefixLen) {
        return FALSE;
    }
    const UINT8 *A = (const UINT8 *)Full;
    const UINT8 *B = (const UINT8 *)Prefix;
    for (UINTN i = 0; i < PrefixLen; i++) {
        if (A[i] != B[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

typedef struct {
    BOOLEAN              Found;
    BOOLEAN              ViaUsbIo;
    EFI_USB_IO_PROTOCOL *UsbIo;
    UINT8                Addr;
    UINT8                Speed;
    UINTN                MaxPkt;
    UINT16               Pid;
} PARADE_HUB_HALF;

static BOOLEAN HcGetDeviceDescriptor(EFI_USB2_HC_PROTOCOL      *Hc,
                                     UINT8                      Addr,
                                     UINT8                      Speed,
                                     UINTN                      MaxPkt,
                                     EFI_USB_DEVICE_DESCRIPTOR *OutDesc,
                                     EFI_STATUS                *OutSt,
                                     UINT32                    *OutUsbStat) {
    EFI_USB_DEVICE_REQUEST Req;
    Req.RequestType = 0x80U; /* Device-to-Host | Standard | Device */
    Req.Request     = USB_REQ_GET_DESCRIPTOR;
    Req.Value       = 0x0100U; /* DEVICE descriptor */
    Req.Index       = 0x0000U;
    Req.Length      = sizeof(EFI_USB_DEVICE_DESCRIPTOR);

    UINT8 *Raw = (UINT8 *)&gDevDescBuf;
    for (UINTN i = 0; i < sizeof(gDevDescBuf); i++) {
        Raw[i] = 0;
    }

    UINTN  Len     = sizeof(EFI_USB_DEVICE_DESCRIPTOR);
    UINT32 UsbStat = 0;
    EFI_STATUS St  = Hc->ControlTransfer(
        Hc,
        Addr,
        Speed,
        MaxPkt,
        &Req,
        EfiUsbDataIn,
        &gDevDescBuf,
        &Len,
        USB_PROBE_TIMEOUT_MS,
        NULL,
        &UsbStat
    );
    if (OutSt)      { *OutSt = St; }
    if (OutUsbStat) { *OutUsbStat = UsbStat; }
    if (EFI_ERROR(St) || UsbStat != 0 || Len < sizeof(EFI_USB_DEVICE_DESCRIPTOR)) {
        return FALSE;
    }
    if (gDevDescBuf.Length < 18U || gDevDescBuf.DescriptorType != 0x01U) {
        return FALSE;
    }
    *OutDesc = gDevDescBuf;
    return TRUE;
}

static BOOLEAN HubGetPortStatus(EFI_USB2_HC_PROTOCOL  *Hc,
                                const PARADE_HUB_HALF *Hub,
                                UINT8                  Port,
                                UINT16                *OutStatus,
                                UINT16                *OutChange) {
    EFI_USB_DEVICE_REQUEST Req;
    Req.RequestType = 0xA3U; /* Device-to-Host | Class | Other (Port) */
    Req.Request     = USB_REQ_GET_STATUS;
    Req.Value       = 0x0000U;
    Req.Index       = Port;
    Req.Length      = 4U;

    gStatusBuf[0] = 0;
    gStatusBuf[1] = 0;
    gStatusBuf[2] = 0;
    gStatusBuf[3] = 0;

    UINT32     UsbStat = 0;
    EFI_STATUS St;

    if (Hub->ViaUsbIo && Hub->UsbIo != NULL) {
        St = Hub->UsbIo->UsbControlTransfer(
            Hub->UsbIo, &Req, EfiUsbDataIn, USB_CTRL_TIMEOUT_MS, gStatusBuf, 4U, &UsbStat
        );
    } else {
        UINTN Len = 4U;
        St = Hc->ControlTransfer(
            Hc, Hub->Addr, Hub->Speed, Hub->MaxPkt, &Req, EfiUsbDataIn,
            gStatusBuf, &Len, USB_CTRL_TIMEOUT_MS, NULL, &UsbStat
        );
        if (Len < 4U) {
            return FALSE;
        }
    }

    if (EFI_ERROR(St) || UsbStat != 0) {
        return FALSE;
    }
    *OutStatus = (UINT16)((UINT16)gStatusBuf[0] | ((UINT16)gStatusBuf[1] << 8));
    *OutChange = (UINT16)((UINT16)gStatusBuf[2] | ((UINT16)gStatusBuf[3] << 8));
    return TRUE;
}

static EFI_STATUS HubSetClearPortPower(EFI_USB2_HC_PROTOCOL  *Hc,
                                       const PARADE_HUB_HALF *Hub,
                                       UINT8                  ReqCode,
                                       UINT8                  Port,
                                       UINT32                *OutUsbStat) {
    EFI_USB_DEVICE_REQUEST Req;
    Req.RequestType = 0x23U; /* Host-to-Device | Class | Other (Port) */
    Req.Request     = ReqCode;
    Req.Value       = USB_FEAT_PORT_POWER;
    Req.Index       = Port;
    Req.Length      = 0U;

    UINT32     UsbStat = 0U;
    EFI_STATUS St;

    if (Hub->ViaUsbIo && Hub->UsbIo != NULL) {
        St = Hub->UsbIo->UsbControlTransfer(
            Hub->UsbIo, &Req, EfiUsbNoData, USB_CTRL_TIMEOUT_MS, NULL, 0U, &UsbStat
        );
    } else {
        UINTN Len = 0U;
        St = Hc->ControlTransfer(
            Hc, Hub->Addr, Hub->Speed, Hub->MaxPkt, &Req, EfiUsbNoData,
            NULL, &Len, USB_CTRL_TIMEOUT_MS, NULL, &UsbStat
        );
    }
    if (OutUsbStat) {
        *OutUsbStat = UsbStat;
    }
    return St;
}

static void ScanHubsOnHc(EFI_USB2_HC_PROTOCOL *Hc,
                         PARADE_HUB_HALF      *SsHub,
                         PARADE_HUB_HALF      *HsHub,
                         UINT32               *OutScannedFound,
                         EFI_STATUS           *OutSampleErrSt,
                         UINT32               *OutSampleErrUsb) {
    UINT32 Found = 0;
    EFI_STATUS FirstErrSt = EFI_SUCCESS;
    UINT32 FirstErrUsb = 0;

    for (UINT8 addr = 1U; addr <= MAX_SCAN_USB_ADDR; addr++) {
        if (SsHub->Found && HsHub->Found) {
            break;
        }

        EFI_USB_DEVICE_DESCRIPTOR Desc;
        BOOLEAN    GotDesc = FALSE;
        UINT8      UsedSpd = EFI_USB_SPEED_SUPER;
        UINTN      UsedMps = 512U;
        EFI_STATUS St1 = EFI_SUCCESS, St2 = EFI_SUCCESS;
        UINT32     U1 = 0, U2 = 0;

        if (HcGetDeviceDescriptor(Hc, addr, EFI_USB_SPEED_SUPER, 512U, &Desc, &St1, &U1)) {
            GotDesc = TRUE;
        } else if (HcGetDeviceDescriptor(Hc, addr, EFI_USB_SPEED_HIGH, 64U, &Desc, &St2, &U2)) {
            GotDesc = TRUE;
            UsedSpd = EFI_USB_SPEED_HIGH;
            UsedMps = 64U;
        } else if (addr == 1U) {
            FirstErrSt  = St2;
            FirstErrUsb = U2;
        }

        if (!GotDesc) {
            continue;
        }

        Found++;
        if (Desc.IdVendor != PARADE_VID || Desc.DeviceClass != USB_CLASS_HUB) {
            continue;
        }

        if (Desc.IdProduct == PARADE_PID_SS && !SsHub->Found) {
            SsHub->Found    = TRUE;
            SsHub->ViaUsbIo = FALSE;
            SsHub->Addr     = addr;
            SsHub->Speed    = UsedSpd;
            SsHub->MaxPkt   = UsedMps;
        } else if (Desc.IdProduct == PARADE_PID_HS && !HsHub->Found) {
            EFI_USB_DEVICE_DESCRIPTOR HsCheck;
            if (UsedSpd != EFI_USB_SPEED_HIGH &&
                HcGetDeviceDescriptor(Hc, addr, EFI_USB_SPEED_HIGH, 64U, &HsCheck, NULL, NULL) &&
                HsCheck.IdVendor == PARADE_VID && HsCheck.IdProduct == PARADE_PID_HS) {
                UsedSpd = EFI_USB_SPEED_HIGH;
                UsedMps = 64U;
            }
            HsHub->Found    = TRUE;
            HsHub->ViaUsbIo = FALSE;
            HsHub->Addr     = addr;
            HsHub->Speed    = UsedSpd;
            HsHub->MaxPkt   = UsedMps;
        }
    }

    if (OutScannedFound) { *OutScannedFound = Found; }
    if (OutSampleErrSt)  { *OutSampleErrSt  = FirstErrSt; }
    if (OutSampleErrUsb) { *OutSampleErrUsb = FirstErrUsb; }
}

static UINT32 ScanHubsViaUsbIo(PARADE_HUB_HALF *SsHub, PARADE_HUB_HALF *HsHub) {
    UINTN       Count   = 0;
    EFI_HANDLE *Handles = NULL;
    EFI_STATUS  St = gBS->LocateHandleBuffer(
        ByProtocol, &gEfiUsbIoProtocolGuid, NULL, &Count, &Handles
    );

    if (!EFI_ERROR(St) && Handles != NULL && Count > 0) {
        for (UINTN i = 0; i < Count; i++) {
            if (SsHub->Found && HsHub->Found) {
                break;
            }
            EFI_USB_IO_PROTOCOL *UsbIo = NULL;
            if (EFI_ERROR(gBS->HandleProtocol(Handles[i], &gEfiUsbIoProtocolGuid, (VOID **)&UsbIo)) ||
                UsbIo == NULL) {
                continue;
            }
            EFI_USB_DEVICE_DESCRIPTOR Desc;
            if (EFI_ERROR(UsbIo->UsbGetDeviceDescriptor(UsbIo, &Desc))) {
                continue;
            }
            if (Desc.IdVendor != PARADE_VID || Desc.DeviceClass != USB_CLASS_HUB) {
                continue;
            }
            if (Desc.IdProduct == PARADE_PID_SS && !SsHub->Found) {
                SsHub->Found    = TRUE;
                SsHub->ViaUsbIo = TRUE;
                SsHub->UsbIo    = UsbIo;
                SsHub->Addr     = 0;
            } else if (Desc.IdProduct == PARADE_PID_HS && !HsHub->Found) {
                HsHub->Found    = TRUE;
                HsHub->ViaUsbIo = TRUE;
                HsHub->UsbIo    = UsbIo;
                HsHub->Addr     = 0;
            }
        }
    }

    if (Handles != NULL) {
        (void)gBS->FreePool(Handles);
    }
    return (!EFI_ERROR(St)) ? (UINT32)Count : 0U;
}

static void LogStatusTriplet(const char *Tag,
                             const PARADE_HUB_HALF *Hub,
                             BOOLEAN     OkPre,  UINT16 Pre,
                             BOOLEAN     OkOff,  UINT16 Off,
                             BOOLEAN     OkPost, UINT16 Post,
                             EFI_STATUS  StOff,
                             EFI_STATUS  StOn) {
    LogStr(Tag);
    if (!Hub->Found) {
        LogStr("=none");
        return;
    }
    if (Hub->ViaUsbIo) {
        LogStr("=u:");
    } else {
        LogStr("=a");
        LogDec(Hub->Addr);
        LogChar(':');
    }
    if (OkPre)  { LogHex(Pre, 4);  } else { LogStr("err"); }
    LogStr("->");
    if (OkOff)  { LogHex(Off, 4);  } else { LogStr("err"); }
    LogStr("->");
    if (OkPost) { LogHex(Post, 4); } else { LogStr("err"); }
    if (EFI_ERROR(StOff) || EFI_ERROR(StOn)) {
        LogStr("(e");
        LogHex((UINT32)(StOff & 0xFFU), 2);
        LogChar('/');
        LogHex((UINT32)(StOn & 0xFFU), 2);
        LogChar(')');
    }
}

static EFI_HANDLE FindXhc1PciHandle(UINT32 *OutPciCount) {
    UINTN       Count   = 0;
    EFI_HANDLE *Handles = NULL;
    EFI_HANDLE  Found   = NULL;

    EFI_STATUS St = gBS->LocateHandleBuffer(
        ByProtocol, &gEfiPciIoProtocolGuid, NULL, &Count, &Handles
    );
    if (OutPciCount) {
        *OutPciCount = (!EFI_ERROR(St)) ? (UINT32)Count : 0U;
    }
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
            if ((VidPid & 0xFFFFU) == TARGET_XHC_VID && ((VidPid >> 16) & 0xFFFFU) == TARGET_XHC_PID) {
                Found = Handles[i];
                break;
            }
        }
    }
    if (Handles != NULL) {
        (void)gBS->FreePool(Handles);
    }
    return Found;
}

static BOOLEAN RunPortReset(const char *Stage) {
    if (gDone || gInProgress || !gBS) {
        return gDone;
    }
    gInProgress = TRUE;

    UINT32 PciCnt = 0;
    EFI_HANDLE Xhc1Handle = FindXhc1PciHandle(&PciCnt);
    if (Xhc1Handle == NULL) {
        LogReset();
        LogStr("v1.1 stg=");
        LogStr(Stage);
        LogStr(" xhc1_notfound pci=");
        LogDec(PciCnt);
        PublishLog();
        gInProgress = FALSE;
        return FALSE;
    }

    /* Safety check: never power-cycle XHC1 Port 1 if OpenCore itself booted from XHC1 USB */
    if (gBootDevPath != NULL) {
        EFI_DEVICE_PATH_PROTOCOL *Xhc1Dp = NULL;
        EFI_STATUS DpSt = gBS->HandleProtocol(Xhc1Handle, &gEfiDevicePathProtocolGuid, (VOID **)&Xhc1Dp);
        if (!EFI_ERROR(DpSt) && Xhc1Dp != NULL) {
            if (DpHasPrefix(gBootDevPath, Xhc1Dp)) {
                LogReset();
                LogStr("v1.1 stg=");
                LogStr(Stage);
                LogStr(" skip=boot_on_xhc1");
                PublishLog();
                gDone = TRUE;
                gInProgress = FALSE;
                return TRUE;
            }
        } else if (DpContainsUsbNode(gBootDevPath)) {
            LogReset();
            LogStr("v1.1 stg=");
            LogStr(Stage);
            LogStr(" skip=boot_usb_nodp");
            PublishLog();
            gDone = TRUE;
            gInProgress = FALSE;
            return TRUE;
        }
    }

    UINT32     ConnCalled = 0;
    EFI_STATUS ConnSt     = EFI_SUCCESS;
    EFI_USB2_HC_PROTOCOL *Xhc1Hc = NULL;

    if (EFI_ERROR(gBS->HandleProtocol(Xhc1Handle, &gEfiUsb2HcProtocolGuid, (VOID **)&Xhc1Hc)) ||
        Xhc1Hc == NULL) {
        if (gBS->ConnectController) {
            ConnCalled = 1U;
            ConnSt = gBS->ConnectController(Xhc1Handle, NULL, NULL, TRUE);
        }
        (void)gBS->HandleProtocol(Xhc1Handle, &gEfiUsb2HcProtocolGuid, (VOID **)&Xhc1Hc);
    }

    if (Xhc1Hc == NULL) {
        LogReset();
        LogStr("v1.1 stg=");
        LogStr(Stage);
        LogStr(" no_xhc1_usb2hc c=");
        LogDec(ConnCalled);
        LogChar('(');
        LogHex((UINT32)(ConnSt & 0xFFU), 2);
        LogChar(')');
        PublishLog();
        gInProgress = FALSE;
        return FALSE;
    }

    PARADE_HUB_HALF SsHub = { FALSE, FALSE, NULL, 0, EFI_USB_SPEED_SUPER, 512U, PARADE_PID_SS };
    PARADE_HUB_HALF HsHub = { FALSE, FALSE, NULL, 0, EFI_USB_SPEED_HIGH,   64U, PARADE_PID_HS };
    UINT32     ScannedFound = 0;
    EFI_STATUS SampleErrSt  = EFI_SUCCESS;
    UINT32     SampleErrUsb = 0;
    UINT32     UioCnt       = 0;

    ScanHubsOnHc(Xhc1Hc, &SsHub, &HsHub, &ScannedFound, &SampleErrSt, &SampleErrUsb);

    /* If either half is missing, force recursive ConnectController on XHC1 + up to 3x150ms retries */
    if ((!SsHub.Found || !HsHub.Found) && gBS->ConnectController) {
        for (UINT32 t = 0; t < CONNECT_RETRIES; t++) {
            ConnCalled++;
            ConnSt = gBS->ConnectController(Xhc1Handle, NULL, NULL, TRUE);
            ScanHubsOnHc(Xhc1Hc, &SsHub, &HsHub, &ScannedFound, &SampleErrSt, &SampleErrUsb);
            if (!SsHub.Found || !HsHub.Found) {
                UioCnt = ScanHubsViaUsbIo(&SsHub, &HsHub);
            }
            if (SsHub.Found && HsHub.Found) {
                break;
            }
            if (t + 1U < CONNECT_RETRIES) {
                SleepMs(CONNECT_RETRY_MS);
            }
        }
    } else if (!SsHub.Found || !HsHub.Found) {
        UioCnt = ScanHubsViaUsbIo(&SsHub, &HsHub);
    }

    if (!SsHub.Found && !HsHub.Found) {
        LogReset();
        LogStr("v1.1 stg=");
        LogStr(Stage);
        LogStr(" notfound c=");
        LogDec(ConnCalled);
        LogChar('(');
        LogHex((UINT32)(ConnSt & 0xFFU), 2);
        LogStr(") d=");
        LogDec(ScannedFound);
        LogStr(" u=");
        LogDec(UioCnt);
        LogStr(" e=");
        LogHex((UINT32)(SampleErrSt & 0xFFU), 2);
        LogChar('/');
        LogHex(SampleErrUsb & 0xFFU, 2);

        /* Also dump XHC1 Root Hub port statuses for instant diagnosis */
        UINT8 MaxSpd = 0, NumPorts = 0, Is64 = 0;
        if (Xhc1Hc->GetCapability &&
            !EFI_ERROR(Xhc1Hc->GetCapability(Xhc1Hc, &MaxSpd, &NumPorts, &Is64))) {
            LogStr(" rp=");
            LogDec(NumPorts);
            LogChar(':');
            UINT8 Lim = (NumPorts > 6U) ? 6U : NumPorts;
            for (UINT8 p = 0; p < Lim; p++) {
                EFI_USB_PORT_STATUS Ps;
                Ps.PortStatus = 0;
                Ps.PortChangeStatus = 0;
                if (p > 0) { LogChar(','); }
                if (Xhc1Hc->GetRootHubPortStatus &&
                    !EFI_ERROR(Xhc1Hc->GetRootHubPortStatus(Xhc1Hc, p, &Ps))) {
                    LogHex(Ps.PortStatus, 4);
                } else {
                    LogStr("err");
                }
            }
        }

        PublishLog();
        gInProgress = FALSE;
        return FALSE;
    }

    /* Read pre-reset Port 1 status on both halves */
    UINT16 SsPre = 0, SsOff = 0, SsPost = 0, ChDummy = 0;
    UINT16 HsPre = 0, HsOff = 0, HsPost = 0;
    UINT16 P2Post = 0, P5Post = 0;
    BOOLEAN SsOkPre = FALSE, SsOkOff = FALSE, SsOkPost = FALSE;
    BOOLEAN HsOkPre = FALSE, HsOkOff = FALSE, HsOkPost = FALSE;
    BOOLEAN P2Ok = FALSE, P5Ok = FALSE;

    if (SsHub.Found) {
        SsOkPre = HubGetPortStatus(Xhc1Hc, &SsHub, TARGET_HUB_PORT, &SsPre, &ChDummy);
    }
    if (HsHub.Found) {
        HsOkPre = HubGetPortStatus(Xhc1Hc, &HsHub, TARGET_HUB_PORT, &HsPre, &ChDummy);
    }

    /* Synchronized CLEAR_FEATURE(PORT_POWER, 1) on both SS & HS halves */
    EFI_STATUS SsStOff = EFI_SUCCESS, HsStOff = EFI_SUCCESS;
    EFI_STATUS SsStOn  = EFI_SUCCESS, HsStOn  = EFI_SUCCESS;
    UINT32 UsbStat = 0;

    if (SsHub.Found) {
        SsStOff = HubSetClearPortPower(Xhc1Hc, &SsHub, USB_REQ_CLEAR_FEATURE, TARGET_HUB_PORT, &UsbStat);
    }
    if (HsHub.Found) {
        HsStOff = HubSetClearPortPower(Xhc1Hc, &HsHub, USB_REQ_CLEAR_FEATURE, TARGET_HUB_PORT, &UsbStat);
    }

    SleepMs(POWER_OFF_HOLD_MS);

    if (SsHub.Found) {
        SsOkOff = HubGetPortStatus(Xhc1Hc, &SsHub, TARGET_HUB_PORT, &SsOff, &ChDummy);
    }
    if (HsHub.Found) {
        HsOkOff = HubGetPortStatus(Xhc1Hc, &HsHub, TARGET_HUB_PORT, &HsOff, &ChDummy);
    }

    /* Synchronized SET_FEATURE(PORT_POWER, 1) on both SS & HS halves */
    if (SsHub.Found) {
        SsStOn = HubSetClearPortPower(Xhc1Hc, &SsHub, USB_REQ_SET_FEATURE, TARGET_HUB_PORT, &UsbStat);
    }
    if (HsHub.Found) {
        HsStOn = HubSetClearPortPower(Xhc1Hc, &HsHub, USB_REQ_SET_FEATURE, TARGET_HUB_PORT, &UsbStat);
    }

    SleepMs(POWER_ON_SETTLE_MS);

    if (SsHub.Found) {
        SsOkPost = HubGetPortStatus(Xhc1Hc, &SsHub, TARGET_HUB_PORT, &SsPost, &ChDummy);
    }
    if (HsHub.Found) {
        HsOkPost = HubGetPortStatus(Xhc1Hc, &HsHub, TARGET_HUB_PORT, &HsPost, &ChDummy);
        P2Ok     = HubGetPortStatus(Xhc1Hc, &HsHub, 2U, &P2Post, &ChDummy);
        P5Ok     = HubGetPortStatus(Xhc1Hc, &HsHub, 5U, &P5Post, &ChDummy);
    }

    LogReset();
    LogStr("v1.1 stg=");
    LogStr(Stage);
    LogStr(" c=");
    LogDec(ConnCalled);
    LogStr(" p1 ");
    LogStatusTriplet("ss", &SsHub, SsOkPre, SsPre, SsOkOff, SsOff, SsOkPost, SsPost, SsStOff, SsStOn);
    LogChar(' ');
    LogStatusTriplet("hs", &HsHub, HsOkPre, HsPre, HsOkOff, HsOff, HsOkPost, HsPost, HsStOff, HsStOn);
    if (HsHub.Found) {
        LogStr(" p2=");
        if (P2Ok) { LogHex(P2Post, 4); } else { LogStr("err"); }
        LogStr(" p5=");
        if (P5Ok) { LogHex(P5Post, 4); } else { LogStr("err"); }
    }
    PublishLog();

    gDone = TRUE;
    gInProgress = FALSE;
    return TRUE;
}

static VOID EFIAPI OnReadyToBoot(EFI_EVENT Event, VOID *Context) {
    (void)Event;
    (void)Context;
    if (!gDone) {
        (void)RunPortReset("rtb");
    }
}

EFI_STATUS EFIAPI EfiMain(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    if (!SystemTable || !SystemTable->BootServices) {
        return EFI_SUCCESS;
    }

    gBS = SystemTable->BootServices;
    gRT = SystemTable->RuntimeServices;

    /* Capture OpenCore boot volume DevicePath for boot-media protection */
    EFI_LOADED_IMAGE_PROTOCOL *LoadedImage = NULL;
    if (ImageHandle != NULL &&
        !EFI_ERROR(gBS->HandleProtocol(ImageHandle, &gEfiLoadedImageProtocolGuid, (VOID **)&LoadedImage)) &&
        LoadedImage != NULL && LoadedImage->DeviceHandle != NULL) {
        (void)gBS->HandleProtocol(
            LoadedImage->DeviceHandle, &gEfiDevicePathProtocolGuid, (VOID **)&gBootDevPath
        );
    }

    /* Stage 1: Execute immediately at OpenCore driver load (before MtkBtReset.efi) */
    if (RunPortReset("entry")) {
        return EFI_SUCCESS;
    }

    /* Stage 2: ReadyToBoot fallback */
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
