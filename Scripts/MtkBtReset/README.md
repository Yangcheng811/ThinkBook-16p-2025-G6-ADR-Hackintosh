# MtkBtReset.efi

Lightweight freestanding UEFI Boot Service Driver (`x86_64`) for OpenCore that performs a hardware **CONNV3 Bluetooth-only subsystem reset** on MediaTek MT7925 USB Bluetooth controllers (`0489:E111` and related MT7925 USB IDs) prior to OS boot.

## Problem Solved
On laptops such as the **Lenovo ThinkBook 16p 2025 (G6 ADR)**, warm-rebooting between Windows and macOS does not cut M.2 rail power to the MediaTek MT7925 combo card. The Bluetooth RAM retains firmware sections and runtime state from the previous OS:
- **Windows → macOS warm reboot**: `WTLWirelessBt` reuses Windows sections 0–1, uploads macOS section 2, then hangs on `WMT FUNC_CTRL 1` (`wmt op 6 flag 0: no event`), hard-locking EP0 (`uhw 70028610 read failed e00002d6`).
- **macOS → Windows warm reboot**: Windows `mtkbtfilterx` collides with residual macOS firmware/state and fails with Device Manager **Code 43 / Code 10**.

## How It Works
Loaded via OpenCore `EFI/OC/Drivers/MtkBtReset.efi` (`LoadEarly = False`), the driver runs before either macOS (`boot.efi`) or Windows (`bootmgfw.efi`) starts:
1. Locates MT7925 USB Bluetooth Interface 0 (`BT_ACL_If`) via `EFI_USB_IO_PROTOCOL` (at `EfiMain`, or via a 250 ms deferred timer after `EFI_USB_IO_PROTOCOL` registration, or at `EFI_EVENT_GROUP_READY_TO_BOOT`).
2. Reads Chip ID (`0x70010200`) and verifies `0x7925` (if EP0 is already wedged, attempts one `UsbPortReset()` + 150 ms recovery retry).
3. Sets BT sleep protection bypass (`0x18011100 |= BIT(1)`).
4. Executes the Linux `btmtk.c` (`btmtk_usb_subsys_reset`, `0x7925` branch) CONNV3 BT-only subsystem reset sequence (`0x70028610`, `0x74011890`, `0x74000024`, `0x74000308`), waits 100 ms, polls `0x70002510` for `MTK_BT_RST_DONE` (`0x100`), and re-verifies Chip ID `0x7925`.
5. Calls `UsbPortReset()` + 50 ms settle to resynchronize host/device endpoint DATA0 toggles.
6. Writes a volatile (non-NV, zero flash writes) diagnostic log to UEFI variable `4D1FDA02-38C7-4A6A-9CC6-4BCCA8B30102:mtkbt-reset-log`.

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
