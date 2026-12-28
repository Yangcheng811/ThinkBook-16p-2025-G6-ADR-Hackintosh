# MtkBtReset.efi

Lightweight freestanding UEFI Boot Service Driver (`x86_64`) for OpenCore that performs a hardware **CONNV3 Bluetooth-only subsystem reset** on MediaTek MT7925 USB Bluetooth controllers (`0489:E111` and related MT7925 USB IDs) prior to OS boot.

## Problem Solved
On laptops such as the **Lenovo ThinkBook 16p 2025 (G6 ADR)**, warm-rebooting between Windows and macOS does not cut M.2 rail power to the MediaTek MT7925 combo card. The Bluetooth RAM retains firmware sections and runtime state from the previous OS:
- **Windows → macOS warm reboot**: `WTLWirelessBt` reuses Windows sections 0–1, uploads macOS section 2, then hangs on `WMT FUNC_CTRL 1` (`wmt op 6 flag 0: no event`), hard-locking EP0 (`uhw 70028610 read failed e00002d6`).
- **macOS → Windows warm reboot**: Windows `mtkbtfilterx` collides with residual macOS firmware/state and fails with Device Manager **Code 43 / Code 10**.

## How It Works (v1.1)
Loaded via OpenCore `EFI/OC/Drivers/MtkBtReset.efi` (`LoadEarly = False`, placed after `ParadePortReset.efi` if present), the driver runs before either macOS (`boot.efi`) or Windows (`bootmgfw.efi`) starts:
1. Scans `EFI_USB_IO_PROTOCOL` handles for MT7925 USB Bluetooth Interface 0 (`BT_ACL_If`, `0489:E111` and related MT7925 USB IDs).
2. If not found on initial scan (e.g., lazy BIOS USB enumeration before OpenCore `ConnectDrivers`), locates AMD `XHC1` (`1022:15B7`) via `EFI_PCI_IO_PROTOCOL` and calls `gBS->ConnectController(Xhc1Handle, NULL, NULL, TRUE)` with up to 3 × 150 ms retries (falling back to connecting all `EFI_USB2_HC_PROTOCOL` controllers if still missing).
3. Reads Chip ID (`0x70010200`) and verifies `0x7925` (if EP0 is already wedged, attempts one `UsbPortReset()` + 150 ms recovery retry).
4. Sets BT sleep protection bypass (`0x18011100 |= BIT(1)`).
5. Executes the Linux `btmtk.c` (`btmtk_usb_subsys_reset`, `0x7925` branch) CONNV3 BT-only subsystem reset sequence (`0x70028610`, `0x74011890`, `0x74000024`, `0x74000308`), waits 100 ms, polls `0x70002510` for `MTK_BT_RST_DONE` (`0x100`), and re-verifies Chip ID `0x7925`.
6. Calls `UsbPortReset()` + 50 ms settle to resynchronize host/device endpoint DATA0 toggles.
7. Writes a volatile (BS|RT only, non-NV, zero flash writes) diagnostic log (`v1.1 stg=... conn=... h=h0->h1 ...`) to UEFI variable `4D1FDA02-38C7-4A6A-9CC6-4BCCA8B30102:mtkbt-reset-log`.

## Building
```zsh
./build.sh
```
Requires only Apple `clang` and `python3` (uses `tools/coff2efi.py` to link `x86_64-unknown-windows` COFF to a verified PE32+ EFI Boot Service Driver).

## Checking Diagnostics in macOS
```zsh
nvram 4D1FDA02-38C7-4A6A-9CC6-4BCCA8B30102:mtkbt-reset-log
ioreg -rc WTLWirelessBt -l | grep -E 'MtkBtState|MtkBtSections|MtkBtWarmPath|MtkBtLog'
```
