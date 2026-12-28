#ifndef MTK_BT_RESET_EFI_MIN_H
#define MTK_BT_RESET_EFI_MIN_H

#include <stdint.h>

typedef uint8_t   BOOLEAN;
typedef uint8_t   UINT8;
typedef uint16_t  UINT16;
typedef uint32_t  UINT32;
typedef uint64_t  UINT64;
typedef uint64_t  UINTN;
typedef int64_t   INTN;
typedef uint16_t  CHAR16;
typedef void      VOID;
typedef VOID     *EFI_HANDLE;
typedef VOID     *EFI_EVENT;
typedef UINTN     EFI_STATUS;
typedef UINTN     EFI_TPL;

#define TRUE  ((BOOLEAN)1)
#define FALSE ((BOOLEAN)0)
#define NULL  ((VOID *)0)

#define EFIAPI __attribute__((ms_abi))

#define EFI_SUCCESS            ((EFI_STATUS)0)
#define EFI_ERROR_BIT          ((UINTN)1ULL << 63)
#define EFI_ERROR(s)           (((INTN)(s)) < 0)
#define EFI_NOT_FOUND          (EFI_ERROR_BIT | 14ULL)

#define TPL_APPLICATION        4
#define TPL_CALLBACK           8
#define TPL_NOTIFY             16

#define EVT_TIMER              0x80000000U
#define EVT_NOTIFY_SIGNAL      0x00000200U

#define EFI_VARIABLE_BOOTSERVICE_ACCESS 0x00000002U
#define EFI_VARIABLE_RUNTIME_ACCESS     0x00000004U

typedef struct {
    UINT32 Data1;
    UINT16 Data2;
    UINT16 Data3;
    UINT8  Data4[8];
} EFI_GUID;

typedef enum {
    TimerCancel   = 0,
    TimerPeriodic = 1,
    TimerRelative = 2
} EFI_TIMER_DELAY;

typedef enum {
    AllHandles       = 0,
    ByRegisterNotify = 1,
    ByProtocol       = 2
} EFI_LOCATE_SEARCH_TYPE;

typedef VOID (EFIAPI *EFI_EVENT_NOTIFY)(EFI_EVENT Event, VOID *Context);

typedef struct {
    UINT64 Signature;
    UINT32 Revision;
    UINT32 HeaderSize;
    UINT32 CRC32;
    UINT32 Reserved;
} EFI_TABLE_HEADER;

typedef EFI_STATUS (EFIAPI *EFI_FREE_POOL)(VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_CREATE_EVENT)(
    UINT32           Type,
    EFI_TPL          NotifyTpl,
    EFI_EVENT_NOTIFY NotifyFunction,
    VOID            *NotifyContext,
    EFI_EVENT       *Event
);
typedef EFI_STATUS (EFIAPI *EFI_SET_TIMER)(
    EFI_EVENT       Event,
    EFI_TIMER_DELAY Type,
    UINT64          TriggerTime
);
typedef EFI_STATUS (EFIAPI *EFI_CLOSE_EVENT)(EFI_EVENT Event);
typedef EFI_STATUS (EFIAPI *EFI_HANDLE_PROTOCOL)(
    EFI_HANDLE Handle,
    EFI_GUID  *Protocol,
    VOID     **Interface
);
typedef EFI_STATUS (EFIAPI *EFI_REGISTER_PROTOCOL_NOTIFY)(
    EFI_GUID  *Protocol,
    EFI_EVENT  Event,
    VOID     **Registration
);
typedef EFI_STATUS (EFIAPI *EFI_STALL)(UINTN Microseconds);
typedef EFI_STATUS (EFIAPI *EFI_CONNECT_CONTROLLER)(
    EFI_HANDLE  ControllerHandle,
    EFI_HANDLE *DriverImageHandle,
    VOID       *RemainingDevicePath,
    BOOLEAN     Recursive
);
typedef EFI_STATUS (EFIAPI *EFI_LOCATE_HANDLE_BUFFER)(
    EFI_LOCATE_SEARCH_TYPE SearchType,
    EFI_GUID              *Protocol,
    VOID                  *SearchKey,
    UINTN                 *NoHandles,
    EFI_HANDLE           **Buffer
);
typedef EFI_STATUS (EFIAPI *EFI_CREATE_EVENT_EX)(
    UINT32           Type,
    EFI_TPL          NotifyTpl,
    EFI_EVENT_NOTIFY NotifyFunction,
    const VOID      *NotifyContext,
    const EFI_GUID  *EventGroup,
    EFI_EVENT       *Event
);

typedef struct {
    EFI_TABLE_HEADER             Hdr;
    VOID                        *RaiseTPL;
    VOID                        *RestoreTPL;
    VOID                        *AllocatePages;
    VOID                        *FreePages;
    VOID                        *GetMemoryMap;
    VOID                        *AllocatePool;
    EFI_FREE_POOL                FreePool;
    EFI_CREATE_EVENT             CreateEvent;
    EFI_SET_TIMER                SetTimer;
    VOID                        *WaitForEvent;
    VOID                        *SignalEvent;
    EFI_CLOSE_EVENT              CloseEvent;
    VOID                        *CheckEvent;
    VOID                        *InstallProtocolInterface;
    VOID                        *ReinstallProtocolInterface;
    VOID                        *UninstallProtocolInterface;
    EFI_HANDLE_PROTOCOL          HandleProtocol;
    VOID                        *Reserved;
    EFI_REGISTER_PROTOCOL_NOTIFY RegisterProtocolNotify;
    VOID                        *LocateHandle;
    VOID                        *LocateDevicePath;
    VOID                        *InstallConfigurationTable;
    VOID                        *LoadImage;
    VOID                        *StartImage;
    VOID                        *Exit;
    VOID                        *UnloadImage;
    VOID                        *ExitBootServices;
    VOID                        *GetNextMonotonicCount;
    EFI_STALL                    Stall;
    VOID                        *SetWatchdogTimer;
    EFI_CONNECT_CONTROLLER       ConnectController;
    VOID                        *DisconnectController;
    VOID                        *OpenProtocol;
    VOID                        *CloseProtocol;
    VOID                        *OpenProtocolInformation;
    VOID                        *ProtocolsPerHandle;
    EFI_LOCATE_HANDLE_BUFFER     LocateHandleBuffer;
    VOID                        *LocateProtocol;
    VOID                        *InstallMultipleProtocolInterfaces;
    VOID                        *UninstallMultipleProtocolInterfaces;
    VOID                        *CalculateCrc32;
    VOID                        *CopyMem;
    VOID                        *SetMem;
    EFI_CREATE_EVENT_EX          CreateEventEx;
} EFI_BOOT_SERVICES;

typedef EFI_STATUS (EFIAPI *EFI_SET_VARIABLE)(
    CHAR16   *VariableName,
    EFI_GUID *VendorGuid,
    UINT32    Attributes,
    UINTN     DataSize,
    VOID     *Data
);

typedef struct {
    EFI_TABLE_HEADER Hdr;
    VOID            *GetTime;
    VOID            *SetTime;
    VOID            *GetWakeupTime;
    VOID            *SetWakeupTime;
    VOID            *SetVirtualAddressMap;
    VOID            *ConvertPointer;
    VOID            *GetVariable;
    VOID            *GetNextVariableName;
    EFI_SET_VARIABLE SetVariable;
} EFI_RUNTIME_SERVICES;

typedef struct {
    EFI_TABLE_HEADER      Hdr;
    CHAR16               *FirmwareVendor;
    UINT32                FirmwareRevision;
    EFI_HANDLE            ConsoleInHandle;
    VOID                 *ConIn;
    EFI_HANDLE            ConsoleOutHandle;
    VOID                 *ConOut;
    EFI_HANDLE            StandardErrorHandle;
    VOID                 *StdErr;
    EFI_RUNTIME_SERVICES *RuntimeServices;
    EFI_BOOT_SERVICES    *BootServices;
    UINTN                 NumberOfTableEntries;
    VOID                 *ConfigurationTable;
} EFI_SYSTEM_TABLE;

/* PCI I/O Protocol (UEFI Spec 2.10 Section 14.4) — used to prioritize XHC1 (1022:15B7) */
typedef enum {
    EfiPciIoWidthUint8  = 0,
    EfiPciIoWidthUint16 = 1,
    EfiPciIoWidthUint32 = 2,
    EfiPciIoWidthUint64 = 3
} EFI_PCI_IO_PROTOCOL_WIDTH;

typedef struct _EFI_PCI_IO_PROTOCOL EFI_PCI_IO_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_CONFIG)(
    EFI_PCI_IO_PROTOCOL      *This,
    EFI_PCI_IO_PROTOCOL_WIDTH Width,
    UINT32                    Offset,
    UINTN                     Count,
    VOID                     *Buffer
);

typedef struct {
    EFI_PCI_IO_PROTOCOL_CONFIG Read;
    EFI_PCI_IO_PROTOCOL_CONFIG Write;
} EFI_PCI_IO_PROTOCOL_CONFIG_ACCESS;

struct _EFI_PCI_IO_PROTOCOL {
    VOID                             *PollMem;
    VOID                             *PollIo;
    VOID                             *MemRead;
    VOID                             *MemWrite;
    VOID                             *IoRead;
    VOID                             *IoWrite;
    EFI_PCI_IO_PROTOCOL_CONFIG_ACCESS Pci;
};

/* USB I/O Protocol (UEFI Spec 2.10 Section 17.2) */

typedef enum {
    EfiUsbDataIn  = 0,
    EfiUsbDataOut = 1,
    EfiUsbNoData  = 2
} EFI_USB_DATA_DIRECTION;

#pragma pack(push, 1)
typedef struct {
    UINT8  RequestType;
    UINT8  Request;
    UINT16 Value;
    UINT16 Index;
    UINT16 Length;
} EFI_USB_DEVICE_REQUEST;

typedef struct {
    UINT8  Length;
    UINT8  DescriptorType;
    UINT16 BcdUSB;
    UINT8  DeviceClass;
    UINT8  DeviceSubClass;
    UINT8  DeviceProtocol;
    UINT8  MaxPacketSize0;
    UINT16 IdVendor;
    UINT16 IdProduct;
    UINT16 BcdDevice;
    UINT8  StrManufacturer;
    UINT8  StrProduct;
    UINT8  StrSerialNumber;
    UINT8  NumConfigurations;
} EFI_USB_DEVICE_DESCRIPTOR;

typedef struct {
    UINT8 Length;
    UINT8 DescriptorType;
    UINT8 InterfaceNumber;
    UINT8 AlternateSetting;
    UINT8 NumEndpoints;
    UINT8 InterfaceClass;
    UINT8 InterfaceSubClass;
    UINT8 InterfaceProtocol;
    UINT8 Interface;
} EFI_USB_INTERFACE_DESCRIPTOR;
#pragma pack(pop)

typedef struct _EFI_USB_IO_PROTOCOL EFI_USB_IO_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_CONTROL_TRANSFER)(
    EFI_USB_IO_PROTOCOL    *This,
    EFI_USB_DEVICE_REQUEST *Request,
    EFI_USB_DATA_DIRECTION  Direction,
    UINT32                  Timeout,
    VOID                   *Data,
    UINTN                   DataLength,
    UINT32                 *Status
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_GET_DEVICE_DESCRIPTOR)(
    EFI_USB_IO_PROTOCOL       *This,
    EFI_USB_DEVICE_DESCRIPTOR *DeviceDescriptor
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_GET_INTERFACE_DESCRIPTOR)(
    EFI_USB_IO_PROTOCOL          *This,
    EFI_USB_INTERFACE_DESCRIPTOR *InterfaceDescriptor
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_PORT_RESET)(
    EFI_USB_IO_PROTOCOL *This
);

struct _EFI_USB_IO_PROTOCOL {
    EFI_USB_IO_CONTROL_TRANSFER          UsbControlTransfer;
    VOID                                *UsbBulkTransfer;
    VOID                                *UsbAsyncInterruptTransfer;
    VOID                                *UsbSyncInterruptTransfer;
    VOID                                *UsbIsochronousTransfer;
    VOID                                *UsbAsyncIsochronousTransfer;
    EFI_USB_IO_GET_DEVICE_DESCRIPTOR     UsbGetDeviceDescriptor;
    VOID                                *UsbGetConfigDescriptor;
    EFI_USB_IO_GET_INTERFACE_DESCRIPTOR  UsbGetInterfaceDescriptor;
    VOID                                *UsbGetEndpointDescriptor;
    VOID                                *UsbGetStringDescriptor;
    VOID                                *UsbGetSupportedLanguages;
    EFI_USB_IO_PORT_RESET                UsbPortReset;
};

/* Compile-time ABI offset checks against UEFI 2.10 x86_64 spec */
_Static_assert(__builtin_offsetof(EFI_SYSTEM_TABLE, RuntimeServices) == 0x58, "ST.RT");
_Static_assert(__builtin_offsetof(EFI_SYSTEM_TABLE, BootServices) == 0x60, "ST.BS");
_Static_assert(__builtin_offsetof(EFI_RUNTIME_SERVICES, SetVariable) == 0x58, "RT.SetVariable");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, FreePool) == 0x48, "BS.FreePool");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, CreateEvent) == 0x50, "BS.CreateEvent");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, SetTimer) == 0x58, "BS.SetTimer");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, CloseEvent) == 0x70, "BS.CloseEvent");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, HandleProtocol) == 0x98, "BS.HandleProtocol");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, RegisterProtocolNotify) == 0xA8, "BS.RegisterProtocolNotify");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, Stall) == 0xF8, "BS.Stall");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, ConnectController) == 0x108, "BS.ConnectController");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, LocateHandleBuffer) == 0x138, "BS.LocateHandleBuffer");
_Static_assert(__builtin_offsetof(EFI_PCI_IO_PROTOCOL, Pci) == 0x30, "PCI.Pci");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, CreateEventEx) == 0x170, "BS.CreateEventEx");
_Static_assert(sizeof(EFI_BOOT_SERVICES) == 0x178, "sizeof BS");
_Static_assert(sizeof(EFI_USB_DEVICE_REQUEST) == 8, "sizeof USB_REQ");
_Static_assert(sizeof(EFI_USB_DEVICE_DESCRIPTOR) == 18, "sizeof USB_DEV_DESC");
_Static_assert(__builtin_offsetof(EFI_USB_DEVICE_DESCRIPTOR, IdVendor) == 8, "IdVendor");
_Static_assert(__builtin_offsetof(EFI_USB_DEVICE_DESCRIPTOR, IdProduct) == 10, "IdProduct");
_Static_assert(sizeof(EFI_USB_INTERFACE_DESCRIPTOR) == 9, "sizeof USB_INTF_DESC");
_Static_assert(__builtin_offsetof(EFI_USB_INTERFACE_DESCRIPTOR, InterfaceNumber) == 2, "InterfaceNumber");
_Static_assert(__builtin_offsetof(EFI_USB_IO_PROTOCOL, UsbControlTransfer) == 0x00, "UsbControlTransfer");
_Static_assert(__builtin_offsetof(EFI_USB_IO_PROTOCOL, UsbGetDeviceDescriptor) == 0x30, "UsbGetDeviceDescriptor");
_Static_assert(__builtin_offsetof(EFI_USB_IO_PROTOCOL, UsbGetInterfaceDescriptor) == 0x40, "UsbGetInterfaceDescriptor");
_Static_assert(__builtin_offsetof(EFI_USB_IO_PROTOCOL, UsbPortReset) == 0x60, "UsbPortReset");
_Static_assert(sizeof(EFI_USB_IO_PROTOCOL) == 0x68, "sizeof USB_IO");

#endif /* MTK_BT_RESET_EFI_MIN_H */
