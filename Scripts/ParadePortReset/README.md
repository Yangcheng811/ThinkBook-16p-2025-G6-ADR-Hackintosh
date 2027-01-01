# ParadePortReset.efi

OpenCore UEFI Boot Service Driver for ThinkBook 16p 2025 (G6 ADR) that performs a synchronized per-port VBUS power-cycle on **Port 1** of the internal Parade dual-tier USB Hub (`1DA0:5511` SuperSpeed + `1DA0:55A1` High-Speed, attached to AMD `XHC1` `1022:15B7`).

## Why

On ThinkBook 16p 2025 (G6 ADR), Windows drives Parade Hub Port 1 through the SuperSpeed half (`1DA0:5511`), while macOS `UTBMap.kext` masks `XHC1` Port 4 and drives Port 1 through the High-Speed half (`1DA0:55A1`). During warm reboots without cutting VBUS, USB 3.x flash drives (e.g. SanDisk `0781:55AD`) can deadlock on SS ↔ HS transition with `USB\SET_ADDRESS_FAILURE`.

Because the Parade hub advertises per-port power switching (`wHubCharacteristics=0x0009`, `bPwrOn2PwrGood=350ms`), synchronously issuing `CLEAR_FEATURE(PORT_POWER, 1)` on both `1DA0:5511` and `1DA0:55A1` (per USB 3.2 §10.11) for 300 ms followed by `SET_FEATURE(PORT_POWER, 1)` cleanly power-cycles Port 1 before either OS boots, without disturbing Port 2 (Logitech receiver) or Port 5 (MT7925 Bluetooth).

## Safety Guarantees & v1.2 Behavior (Scheme 2B)

- **Direct XHC1 discovery + lazy-enumeration resilience**: locates AMD `XHC1` (`1022:15B7`) via `EFI_PCI_IO_PROTOCOL`; if either `1DA0:5511` (SS) or `1DA0:55A1` (HS) is missing at driver entry, calls `gBS->ConnectController(Xhc1Handle, NULL, NULL, TRUE)` with up to 3 × 150 ms retries plus an `EFI_USB_IO_PROTOCOL` fallback.
- **500 ms VBUS power-off + HS-only re-power (Scheme 2B)**: issues synchronized `CLEAR_FEATURE(PORT_POWER)` on both `1DA0:5511` (SS) and `1DA0:55A1` (HS) for 500 ms, then re-powers **only** `1DA0:55A1` (HS) while leaving `1DA0:5511` (SS) powered off until OS handoff. macOS enumerates a clean HS state with zero `SS -> HS` transition race, while Windows `USBHUB3.SYS` automatically re-enables SS port power per USB 3.2 spec to restore full USB 3.0 speed.
- **Conditional Port 2 protection**: inspects `1DA0:5511` (SS) Port 2 status; only resets Port 2 when an actual SuperSpeed device is connected (`SsP2Pre & 0x0001`). USB 2.0 devices on Port 2 (e.g. Logitech receiver) are never disturbed (`p2=sk(...)`).
- **Port 5 strictly untouched**: never sends `PORT_POWER` requests to Port 5 (MT7925 Bluetooth `0489:e111`).
- **Boot-media protection**: compares `XHC1`'s `EFI_DEVICE_PATH_PROTOCOL` prefix against `LoadedImage->DeviceHandle`; automatically skips power-cycling (`skip=boot_on_xhc1`) if OpenCore itself booted from a USB device on `XHC1`.
- **OpenCore `UEFI -> Drivers` order**: place `ParadePortReset.efi` (`LoadEarly = False`) immediately **before** `MtkBtReset.efi`.
- **Zero flash writes**: diagnostic output (`v1.2 stg=entry c=... p1 ss=...* hs=... p2=... p5=...`) is published only as a volatile BS|RT UEFI variable (`4D1FDA02-38C7-4A6A-9CC6-4BCCA8B30102:parade-port-reset-log`), compatible with `Booter -> Quirks -> DisableVariableWrite = True`.

## Build

Requires only Apple `clang` and `python3` (zero external dependencies):

```bash
chmod +x build.sh
./build.sh
```

Output: `out/ParadePortReset.efi`

## Diagnostics in macOS

```bash
nvram 4D1FDA02-38C7-4A6A-9CC6-4BCCA8B30102:parade-port-reset-log
```
