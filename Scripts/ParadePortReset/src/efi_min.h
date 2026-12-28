#ifndef PARADE_PORT_RESET_EFI_MIN_H
#define PARADE_PORT_RESET_EFI_MIN_H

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

#define TPL_APPLICATION        4
#define TPL_CALLBACK           8
#define TPL_NOTIFY             16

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
typedef EFI_STATUS (EFIAPI *EFI_CLOSE_EVENT)(EFI_EVENT Event);
typedef EFI_STATUS (EFIAPI *EFI_HANDLE_PROTOCOL)(
    EFI_HANDLE Handle,
    EFI_GUID  *Protocol,
    VOID     **Interface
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
    EFI_TABLE_HEADER         Hdr;
    VOID                    *RaiseTPL;
    VOID                    *RestoreTPL;
    VOID                    *AllocatePages;
    VOID                    *FreePages;
    VOID                    *GetMemoryMap;
    VOID                    *AllocatePool;
    EFI_FREE_POOL            FreePool;
    VOID                    *CreateEvent;
    VOID                    *SetTimer;
    VOID                    *WaitForEvent;
    VOID                    *SignalEvent;
    EFI_CLOSE_EVENT          CloseEvent;
    VOID                    *CheckEvent;
    VOID                    *InstallProtocolInterface;
    VOID                    *ReinstallProtocolInterface;
    VOID                    *UninstallProtocolInterface;
    EFI_HANDLE_PROTOCOL      HandleProtocol;
    VOID                    *Reserved;
    VOID                    *RegisterProtocolNotify;
    VOID                    *LocateHandle;
    VOID                    *LocateDevicePath;
    VOID                    *InstallConfigurationTable;
    VOID                    *LoadImage;
    VOID                    *StartImage;
    VOID                    *Exit;
    VOID                    *UnloadImage;
    VOID                    *ExitBootServices;
    VOID                    *GetNextMonotonicCount;
    EFI_STALL                Stall;
    VOID                    *SetWatchdogTimer;
    EFI_CONNECT_CONTROLLER   ConnectController;
    VOID                    *DisconnectController;
    VOID                    *OpenProtocol;
    VOID                    *CloseProtocol;
    VOID                    *OpenProtocolInformation;
    VOID                    *ProtocolsPerHandle;
    EFI_LOCATE_HANDLE_BUFFER LocateHandleBuffer;
    VOID                    *LocateProtocol;
    VOID                    *InstallMultipleProtocolInterfaces;
    VOID                    *UninstallMultipleProtocolInterfaces;
    VOID                    *CalculateCrc32;
    VOID                    *CopyMem;
    VOID                    *SetMem;
    EFI_CREATE_EVENT_EX      CreateEventEx;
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

/* Device Path Protocol (UEFI Spec 2.10 Section 10.2) */
#pragma pack(push, 1)
typedef struct {
    UINT8 Type;
    UINT8 SubType;
    UINT8 Length[2];
} EFI_DEVICE_PATH_PROTOCOL;
#pragma pack(pop)

#define DP_TYPE_MESSAGING       0x03U
#define DP_SUBTYPE_MSG_USB      0x05U
#define DP_SUBTYPE_MSG_USB_CLS  0x0FU
#define DP_SUBTYPE_MSG_USB_WWID 0x10U
#define DP_TYPE_END             0x7FU
#define DP_SUBTYPE_END_ENTIRE   0xFFU

/* Loaded Image Protocol (UEFI Spec 2.10 Section 9.1) */
typedef struct {
    UINT32                    Revision;
    EFI_HANDLE                ParentHandle;
    EFI_SYSTEM_TABLE         *SystemTable;
    EFI_HANDLE                DeviceHandle;
    EFI_DEVICE_PATH_PROTOCOL *FilePath;
    VOID                     *Reserved;
    UINT32                    LoadOptionsSize;
    VOID                     *LoadOptions;
    VOID                     *ImageBase;
    UINT64                    ImageSize;
    UINT32                    ImageCodeType;
    UINT32                    ImageDataType;
    VOID                     *Unload;
} EFI_LOADED_IMAGE_PROTOCOL;

/* PCI I/O Protocol (UEFI Spec 2.10 Section 14.4) */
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

typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_GET_LOCATION)(
    EFI_PCI_IO_PROTOCOL *This,
    UINTN               *SegmentNumber,
    UINTN               *BusNumber,
    UINTN               *DeviceNumber,
    UINTN               *FunctionNumber
);

struct _EFI_PCI_IO_PROTOCOL {
    VOID                             *PollMem;
    VOID                             *PollIo;
    VOID                             *MemRead;
    VOID                             *MemWrite;
    VOID                             *IoRead;
    VOID                             *IoWrite;
    EFI_PCI_IO_PROTOCOL_CONFIG_ACCESS Pci;
    VOID                             *CopyMem;
    VOID                             *Map;
    VOID                             *Unmap;
    VOID                             *AllocateBuffer;
    VOID                             *FreeBuffer;
    VOID                             *Flush;
    EFI_PCI_IO_PROTOCOL_GET_LOCATION  GetLocation;
};

/* USB2 Host Controller Protocol (UEFI Spec 2.10 Section 17.1) */
#define EFI_USB_SPEED_FULL  0x00U
#define EFI_USB_SPEED_LOW   0x01U
#define EFI_USB_SPEED_HIGH  0x02U
#define EFI_USB_SPEED_SUPER 0x03U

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
#pragma pack(pop)

typedef struct {
    UINT8 TranslatorHubAddress;
    UINT8 TranslatorPortNumber;
} EFI_USB2_HC_TRANSACTION_TRANSLATOR;

typedef struct {
    UINT16 PortStatus;
    UINT16 PortChangeStatus;
} EFI_USB_PORT_STATUS;

typedef struct _EFI_USB2_HC_PROTOCOL EFI_USB2_HC_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_GET_CAPABILITY)(
    EFI_USB2_HC_PROTOCOL *This,
    UINT8                *MaxSpeed,
    UINT8                *PortNumber,
    UINT8                *Is64BitCapable
);

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_CONTROL_TRANSFER)(
    EFI_USB2_HC_PROTOCOL               *This,
    UINT8                               DeviceAddress,
    UINT8                               DeviceSpeed,
    UINTN                               MaximumPacketLength,
    EFI_USB_DEVICE_REQUEST             *Request,
    EFI_USB_DATA_DIRECTION              TransferDirection,
    VOID                               *Data,
    UINTN                              *DataLength,
    UINTN                               TimeOut,
    EFI_USB2_HC_TRANSACTION_TRANSLATOR *Translator,
    UINT32                             *TransferResult
);

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_GET_ROOTHUB_PORT_STATUS)(
    EFI_USB2_HC_PROTOCOL *This,
    UINT8                 PortNumber,
    EFI_USB_PORT_STATUS  *PortStatus
);

struct _EFI_USB2_HC_PROTOCOL {
    EFI_USB2_HC_PROTOCOL_GET_CAPABILITY          GetCapability;
    VOID                                        *Reset;
    VOID                                        *GetState;
    VOID                                        *SetState;
    EFI_USB2_HC_PROTOCOL_CONTROL_TRANSFER        ControlTransfer;
    VOID                                        *BulkTransfer;
    VOID                                        *AsyncInterruptTransfer;
    VOID                                        *SyncInterruptTransfer;
    VOID                                        *AsyncIsochronousTransfer;
    VOID                                        *IsochronousTransfer;
    EFI_USB2_HC_PROTOCOL_GET_ROOTHUB_PORT_STATUS GetRootHubPortStatus;
    VOID                                        *SetRootHubPortFeature;
    VOID                                        *ClearRootHubPortFeature;
    UINT16                                       MajorRevision;
    UINT16                                       MinorRevision;
};

/* USB I/O Protocol (UEFI Spec 2.10 Section 17.2) — secondary fallback if firmware exposes Hub UsbIo */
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

struct _EFI_USB_IO_PROTOCOL {
    EFI_USB_IO_CONTROL_TRANSFER      UsbControlTransfer;
    VOID                            *UsbBulkTransfer;
    VOID                            *UsbAsyncInterruptTransfer;
    VOID                            *UsbSyncInterruptTransfer;
    VOID                            *UsbIsochronousTransfer;
    VOID                            *UsbAsyncIsochronousTransfer;
    EFI_USB_IO_GET_DEVICE_DESCRIPTOR UsbGetDeviceDescriptor;
};

/* Compile-time ABI offset checks against UEFI 2.10 x86_64 spec */
_Static_assert(__builtin_offsetof(EFI_SYSTEM_TABLE, RuntimeServices) == 0x58, "ST.RT");
_Static_assert(__builtin_offsetof(EFI_SYSTEM_TABLE, BootServices) == 0x60, "ST.BS");
_Static_assert(__builtin_offsetof(EFI_RUNTIME_SERVICES, SetVariable) == 0x58, "RT.SetVariable");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, FreePool) == 0x48, "BS.FreePool");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, CloseEvent) == 0x70, "BS.CloseEvent");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, HandleProtocol) == 0x98, "BS.HandleProtocol");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, Stall) == 0xF8, "BS.Stall");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, ConnectController) == 0x108, "BS.ConnectController");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, LocateHandleBuffer) == 0x138, "BS.LocateHandleBuffer");
_Static_assert(__builtin_offsetof(EFI_USB_IO_PROTOCOL, UsbGetDeviceDescriptor) == 0x30, "USBIO.GetDevDesc");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, CreateEventEx) == 0x170, "BS.CreateEventEx");
_Static_assert(sizeof(EFI_BOOT_SERVICES) == 0x178, "sizeof BS");
_Static_assert(sizeof(EFI_DEVICE_PATH_PROTOCOL) == 4, "sizeof DP");
_Static_assert(__builtin_offsetof(EFI_LOADED_IMAGE_PROTOCOL, DeviceHandle) == 0x18, "LI.DeviceHandle");
_Static_assert(__builtin_offsetof(EFI_PCI_IO_PROTOCOL, Pci) == 0x30, "PCI.Pci");
_Static_assert(__builtin_offsetof(EFI_PCI_IO_PROTOCOL, GetLocation) == 0x70, "PCI.GetLocation");
_Static_assert(__builtin_offsetof(EFI_USB2_HC_PROTOCOL, ControlTransfer) == 0x20, "USB2HC.ControlTransfer");
_Static_assert(__builtin_offsetof(EFI_USB2_HC_PROTOCOL, GetRootHubPortStatus) == 0x50, "USB2HC.GetRootHubPortStatus");
_Static_assert(sizeof(EFI_USB2_HC_PROTOCOL) == 0x70, "sizeof USB2HC");
_Static_assert(sizeof(EFI_USB_DEVICE_REQUEST) == 8, "sizeof USB_REQ");
_Static_assert(sizeof(EFI_USB_DEVICE_DESCRIPTOR) == 18, "sizeof USB_DEV_DESC");
_Static_assert(__builtin_offsetof(EFI_USB_DEVICE_DESCRIPTOR, IdVendor) == 8, "IdVendor");
_Static_assert(__builtin_offsetof(EFI_USB_DEVICE_DESCRIPTOR, IdProduct) == 10, "IdProduct");

#endif /* PARADE_PORT_RESET_EFI_MIN_H */
