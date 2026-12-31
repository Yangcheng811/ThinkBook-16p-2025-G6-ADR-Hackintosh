# Lenovo ThinkBook 16p 2025 (G6 ADR) Hackintosh EFI — macOS 26 Tahoe

<p align="center">
  <b>English</b> | <a href="README.zh-CN.md">简体中文</a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Co--built%20with-Google%20Antigravity%20(Gemini)-4285F4?logo=googlegemini&logoColor=white" alt="Co-built with Google Antigravity (Gemini)" />
</p>

**OpenCore 1.0.9** Hackintosh EFI and complete installation guide for the **Lenovo ThinkBook 16p 2025 (G6 ADR / Model `21U0`)**, powered by **NullMoth `1401` + `nvidia-macos-driver` v3.4.1** for **NVIDIA GeForce RTX 5060 Laptop GPU** Metal 3 acceleration, tested and verified on **macOS 26.7.3 – 26.7.5 (Tahoe)**.

> **Disclaimer & Safety Notes**
> 1. `PlatformInfo > Generic` (Serial Number / MLB / UUID / ROM) in this repository is sanitized with placeholders. **You MUST generate your own SMBIOS (`MacBookPro16,1`) before booting — do NOT boot with the all-zero `SystemUUID` (`00000000-...`), or macOS 26 Tahoe will stall during boot.**
> 2. **NEVER disable `Booter > Quirks > DisableVariableWrite = True` on this AMD platform** while `DevirtualiseMmio` or `SetupVirtualMap` is enabled — direct macOS NVRAM writes can cause certain AMD motherboards to fail POST.

> [!IMPORTANT]
> **Highly Recommended Companion App: [`ThinkBook 16p G6 Toolbox v3.1.5.2`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2)** ([Complete User Guide](https://github.com/Yangcheng811/thinkbook-toolbox/blob/thinkbook-16p-2025-g6-adr/README.en.md))
>
> Both `ThinkBookVPC.kext` and `SSDT-KBC0-MicMute.aml` are already bundled in this EFI — **simply download `ThinkBookToolbox-3.1.5.2.dmg` and drag the app to Applications**:
> - **Power, Thermal & Hardware Controls**: Switch Battery Saving / Intelligent Cooling / Extreme Performance (`DYTC v5` + `Fn + Q` with `ThinkBookVPC 1.5.0`), view live CPU/GPU temperatures, dual-fan RPM & 10-minute history charts, import Lenovo's **factory X-Rite color calibration**, toggle 80% battery conservation, rapid charge, always-on USB, Fn lock, 4-level keyboard backlight, and Dolby-style speaker tuning.
> - **Tailored G6 ADR Drivers, Boot Themes & Safe EFI Auto-Updater**: Live driver diagnostics, **OpenCore OpenCanopy Boot Theme Manager** (ships with stock `GoldenGate` + the 2560×1600 HiDPI GPL-3.0 [**Tachibana Sherry Theme**](https://github.com/Yangcheng811/Tachibana-Sherry-OpenCore-Theme) + custom theme import wizard, preserved across EFI updates), **one-click RTX 5060 online video green-screen fix** (safely manages NullMoth `nvrm610.conf`), **opt-in App & OpenCore EFI Beta update channels**, **one-click online/local OpenCore EFI upgrades & rollbacks** (branch switching, strict SHA-256 verification, full backup, and automatic **SMBIOS preservation**), plus a **one-click `-v` verbose boot toggle**.

---

## Branches & Releases (Which Branch Should I Choose?)

> [!TIP]
> **AMD Radeon 610M iGPU + RTX 5060 Dual-GPU Branch Latest Stable: [`v1.2.0-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.0-igpu)** (Driver source: [`raphael-610m-gfx v1.3.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.3.0))
>
> To run **AMD Radeon 610M + RTX 5060 Dual-GPU in BIOS Hybrid Mode**, switch to the **[`igpu-610m-rembrandtgfx`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/igpu-610m-rembrandtgfx)** branch and download the stable **[`v1.2.0-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.0-igpu)** package (`RembrandtGfx v1.3.0`: Fire Range `1002:13c0`, `WS VRAM Fast-Path` + GTT v2.5, true display-off backlight, SMU 400 MHz sleep downclock + dual-GPU Surgical PAT `PA6=WB`).
> *(Note: Older `v0.3.1-alpha` and `raphael-610m-gfx v0.1.0-alpha` contain severe bugs including `MacBookPro16,1` boot black screen and System Settings freezes — do not use them.)*

| Aspect | **`main`** *(Default · dGPU-Direct Daily Driver)* | **[`igpu-610m-rembrandtgfx`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/igpu-610m-rembrandtgfx)** *(Hybrid Dual-GPU Stable)* |
|---|---|---|
| **Latest Stable Release** | [`v1.2.8`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.8) *(Bidirectional Warm-Reboot USB & BT Dual-Guard Fix + 35.84 MB/s AirDrop)* | [`v1.2.0-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.0-igpu) *(`RembrandtGfx v1.3.0`: Fire Range `1002:13c0`, `WS VRAM Fast-Path` + GTT v2.5, Surgical PAT `PA6=WB` + Windows S0ix `ALIB` Fix)* |
| **BIOS Graphics Mode** | **Discrete Graphics (dGPU Direct)** | **Hybrid Graphics (Switchable)** |
| **Desktop & Animations** | **RTX 5060 (8 GB VRAM) drives `WindowServer` & all animations natively** | AMD 610M (2 CU / shared UMA) drives built-in eDP compositing; Metal compute & video decode offload to RTX 5060 |
| **Heavy Multi-App Smoothness** | **Best** (silky 240 Hz even with dozens of windows & live wallpapers) | Smooth for light–medium workloads; **on 16 GB RAM + 1 GB UMA, heavy multi-window / live wallpapers can stutter on 2 CUs** (120 Hz + static wallpaper recommended) |
| **Windows AAA Gaming RAM** | **Full 16 GB available** (iGPU disabled, 0 MB reserved) | BIOS UMA reserves 1–2 GB (keep **1 GB** on 16 GB laptops for 15 GB Windows RAM; 32 GB laptops can comfortably use **2 GB**) |
| **Battery & Dual-Boot** | Higher idle draw; requires BIOS switch if Windows uses Hybrid mode | **Better light-use battery life** & **zero BIOS switching** between Windows and macOS |
| **About This Mac** | `NVIDIA GeForce RTX 5060 Laptop GPU 8 GB` | **Natively displays BOTH `AMD Radeon 610M 1 GB` + `NVIDIA GeForce RTX 5060 Laptop GPU 8 GB`** |

**Quick Selection Guide:**
- **Choose `main` (recommended daily driver for most users)**: If you want **full RTX 5060-driven 240 Hz animations**, heavy multitasking / live wallpapers, or **16 GB RAM + Windows AAA gaming** (keeps all 16 GB RAM available).
- **Choose `igpu-610m-rembrandtgfx` (Dual-GPU Stable)**: If you prefer **lower light-use power draw**, **no BIOS MUX toggling** between Windows and macOS, **native dual-GPU display & coexistence**, or have **32 GB RAM**.

- **Verified & Fixed in `igpu-610m-rembrandtgfx` (`v1.0.0-igpu`)**:
  - Fixed `MacBookPro16,1` `displaypolicyd` GMUX boot black screen, 2-CU `GE_PC_ALLOC` (Metal + OpenGL) System Settings freezes / `?` icons, `collect_stb` 40 s watchdog deadlocks, and DarkWake ~21 s blackouts;
  - Includes zero-disk-modification **native Dual-GPU display in About This Mac**, real `AMD Radeon 610M` name, `alloclow / allocboth` VRAM fallback, native **240 Hz + ProMotion (60–240 Hz VRR)** via eDP DSC, **native bidirectional MT7925 AirDrop**, and **`MacBookPro16,1` Low Power Mode**;
  - **Driver Source Code**: [`Yangcheng811/raphael-610m-gfx`](https://github.com/Yangcheng811/raphael-610m-gfx) ([`v1.3.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.3.0)).
- **Version Archive**: The Releases page only displays the latest stable release per branch. Browse or download all historical releases in **[Version History (`VERSIONS.md`)](VERSIONS.md)**.

> [!NOTE]
> **Roadmap — Unified Single-Branch EFI Coming Soon**: In the coming weeks, `main` (Discrete-Direct) and `igpu-610m-rembrandtgfx` (Hybrid Dual-GPU) will be **merged into a single unified EFI branch** so one EFI works seamlessly under both BIOS graphics modes with zero manual switching. Existing **ThinkBook 16p G6 Toolbox** users will receive a smooth automatic migration.

---

## Screenshots

<table>
  <tr>
    <th width="50%">macOS 26.7.4 Tahoe Desktop (Liquid Glass & Native Wi-Fi 7)</th>
    <th width="50%">About This Mac (<code>MacBookPro16,1</code> · Ryzen 9 8945HX + RTX 5060 8 GB)</th>
  </tr>
  <tr>
    <td width="50%"><img src="assets/macos-desktop.jpg" alt="macOS 26.7.4 Tahoe Desktop" width="100%"></td>
    <td width="50%"><img src="assets/about-this-mac-mbp161.jpg" alt="About This Mac - MacBookPro16,1 RTX 5060" width="100%"></td>
  </tr>
</table>

<details>
<summary>Windows 11 Hardware Verification (ThinkBook 16p G6 ADR / Ryzen 9 8945HX / RTX 5060)</summary>

![Windows 11 Hardware Info](assets/windows-hardware-info.jpg)

</details>

---

## Hardware Specifications & Status

| Component | Specification | Status | Driver / Notes |
|---|---|---|---|
| **Laptop / Board** | Lenovo ThinkBook 16p 2025 (G6 ADR, `21U0`, `LNVNB161216`) | Working | BIOS `R7CN28WW` (Discrete GPU / dGPU-Direct mode required) |
| **CPU** | AMD Ryzen 9 8945HX (Dragon Range / Zen 4, 16C/32T) | Working | AMD Vanilla Patches + `ForgedInvariant.kext` v1.5.0 |
| **dGPU** | NVIDIA GeForce RTX 5060 Laptop GPU (`10DE:2D59`, 8 GB) | Working | **Full Metal 3 hardware acceleration** via NullMoth v3.4.1 |
| **iGPU** | AMD Radeon 610M (`1002:164E`) | Disabled (`main`) | Disabled via `DeviceProperties` (`disable-gpu`) on `main`; stable dual-GPU iGPU EFI available on [`igpu-610m-rembrandtgfx`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/igpu-610m-rembrandtgfx) ([`v1.0.0-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.0-igpu)) |
| **Internal Display** | CSOT `MNG007DA6-2` (2560×1600, eDP, wired to dGPU) | Working | Brightness & `F5`/`F6` hotkeys work (see Known Limitations) |
| **Wi-Fi** | MediaTek Wi-Fi 7 MT7925 (`14C3:7925`, `17AA:E0FF`) | Working | `WTLWireless.kext` v0.15.5 + `WTLWirelessNative.kext` (**Native Wi-Fi, 5 GHz WPA3-SAE Hotspot & 80 MHz VHT 2×2 Bidirectional AirDrop — 35.84 MB/s Mac → iPhone** on 26.7.5+; [AWDL source](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop)) |
| **Bluetooth** | MediaTek Bluetooth (`0489:E111`) | Working | `MtkBtReset.efi` v1.1 (OpenCore pre-boot `ConnectController` forced enumeration + CONNV3 reset; source in `Scripts/MtkBtReset/`) + `WTLWirelessBt` v0.15.5 (kernel-level dirty-RAM CONNV3 self-healing + `HCI 0x1001` liveness guard + `-mtkbtaltmac` RAM-only MAC isolation) + `BlueToolFixup` v2.7.2 + `LegionBtFix` v0.3.0 + `BTLEAdvFixup` v0.9.13 ([MT7925 BLE Adv & Cold-Boot Fix](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv), GPL-3.0) |
| **USB & Warm-Reboot** | AMD `XHC0/1/2` + Parade `1DA0:5511/55A1` Hub | Working | Custom `UTBMap.kext` + XHC1 UAS disable kernel patch + **`ParadePortReset.efi` v1.1** (pre-boot dual-half Port 1 VBUS power-cycle eliminating bidirectional warm-reboot `SET_ADDRESS_FAILURE` without disturbing shared receiver/BT; source in `Scripts/ParadePortReset/`) |
| **Audio** | Realtek ALC3287 / ALC257 (`10EC:0257`, `17AA:3E22`, AMD `1022:15E3`) | Working | **`SimpleHDA` v1.0.3 + `AppleALC` v1.9.9** (`layout-id = 18` + `nmxaudio=2`), both internal stereo speakers & 3.5mm auto-switching work |
| **HDMI/DP Audio** | NVIDIA High Definition Audio (`10DE:22EB`) | Working | `NMXAudio.kext` (`nmxaudio=2` restricts it to NVIDIA HDMI/DP only) |
| **Touchpad** | I2C HID Touchpad (`SYNA2BA6`) | Working | `VoodooI2C` + `VoodooI2CHID` + `-vi2c-force-polling` (`VoodooGPIOAMD` stripped to prevent boot hang) |
| **Keyboard & Hotkeys** | PS/2 Keyboard (`KBC8042`) + `F5`/`F6` Brightness + 4-level Backlight / `F4` Mic-Mute | Working | `VoodooPS2Controller` v2.3.8 (`ps2kbdonly=1 ps2rst=0`) + `BrightnessKeys` v1.0.4 + `ThinkBookVPC` v1.3.0 + `SSDT-KBC0-MicMute.aml` |
| **NVMe SSD** | UMIS 1 TB NVMe (`1CC4:6C14`) | Working | `NVMeFix.kext` v1.1.4 |
| **Battery & Lenovo Control** | ACPI Battery + `VPC0` / `WMIU` / `EC0` | Working | `VirtualSMC` + `SMCBatteryManager` + **`ThinkBookVPC.kext`** (pair with [**ThinkBook 16p G6 Toolbox `v3.1.5.2`**](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2) — [Full Guide](https://github.com/Yangcheng811/thinkbook-toolbox/blob/thinkbook-16p-2025-g6-adr/README.en.md) — for power modes, CPU/GPU temps & dual fan RPM, 80% conservation mode, Dolby speaker tuning, tailored G6 ADR Drivers dashboard, one-click RTX 5060 green-screen fix, Beta update channels, safe SHA-256 OpenCore EFI auto-updater, and `-v` verbose boot toggle) |
| **Bootloader & Security** | OpenCore 1.0.9 + UEFI Secure Boot | Working | Graphical `OpenCanopy` (`Acidanthera\GoldenGate`); **UEFI Secure Boot verified** (`UEFISecureBootEnabled = 1`) with custom signed `.efi` + Lenovo factory keys |

### Known Limitations
- **Backlight Low-Brightness Wrap-Around**: NullMoth v3.0 has a known bug on this eDP panel (`DPCD 0x701=0x9b 0x702=0xa7`, [nvidia-macos-driver #556](https://github.com/nullmoth/nvidia-macos-driver/issues/556)). Hardware brightness works smoothly from **25%–100%**, but wraps back to full brightness below ~20%. If you need smooth 0%–100% dimming, add `nvfbedpbl=0` to `boot-args` and use open-source **MonitorControl** (or **BetterDisplay**) for software dimming via `F5`/`F6`.
- **RTX 5060 Online Video Green Screen / Intermittent Blackouts (NullMoth v3.4.1 / Blackwell NVDEC)**: Playing certain online streams (e.g., 1080p60 on Bilibili in Chrome) can show a solid dark-green frame due to Blackwell (`NVCFB0`) `libnvdec_h264.dylib` issues ([nvidia-macos-driver #472](https://github.com/nullmoth/nvidia-macos-driver/issues/472) / [#519](https://github.com/nullmoth/nvidia-macos-driver/issues/519)), while enabling `NVMTL_NVENCVT=1` alone can cause periodic blackouts from NVDEC engine timeouts. **Verified Fix** (no EFI changes needed; keeps Metal rendering, 240 Hz display, and NVENC hardware encoding intact while falling back to Apple's software decoder, which runs smoothly on the 16C/32T Ryzen 9 8945HX):
  ```bash
  sudo sed -i '' '/^NVMTL_NVENCVT=/d;/^NVMTL_NO_NVDEC/d' /Library/GPUBundles/nvmtl/nvrm610.conf
  printf 'NVMTL_NO_NVDEC=1\nNVMTL_NO_NVDEC_HEVC=1\n' | sudo tee -a /Library/GPUBundles/nvmtl/nvrm610.conf
  killall VTDecoderXPCService 2>/dev/null || true
  ```
  Quit (`Cmd+Q`) and reopen your browser afterward — or toggle this directly with one click inside **[`ThinkBook 16p G6 Toolbox v3.1.2+`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.2) → Drivers**. *(Note: Future NullMoth driver upgrades may overwrite `/Library/GPUBundles/nvmtl/nvrm610.conf`; re-verify these two lines after upgrading.)*
- **AirDrop / Instant Hotspot / Sidecar**: **Native bidirectional AirDrop (Mac ↔ iPhone)** (80 MHz VHT + 64-frame A-MPDU Block Ack) and **iPhone Instant Hotspot** are integrated on MT7925 + macOS 26.7.3 – 26.7.5 (`25G450`) (`v1.2.5` / `v1.0.5-igpu` replace exact-XNU allow-listing with live Darwin 25 class-size verification for future 26.x security updates, alongside native **WPA3-SAE + PMF 802.11w** 5 GHz hotspot with Maximize Compatibility OFF and cold-boot AWDL/BLE fixes). Temporarily remove `-btleadv -btleadvnodupfilter -btleadvlocalkeys -btleadvirklist` from `boot-args` before macOS system updates. Sidecar remains unsupported; for large multi-GB LAN transfers, **LocalSend** is still recommended.
- **Sleep / Wake**: This laptop's BIOS only supports Windows Modern Standby (**S0ix**) and does not expose legacy **ACPI S3** sleep required by macOS. Verified via `pmset sleepnow` and `pmset -g log`, macOS cannot enter true system sleep (no `Entering Sleep` entry — only display sleep / `DarkWake to FullWake from Invalid` with fans spinning), and upstream `WTLWireless` does not yet implement S3 sleep/wake recovery either. Wi-Fi and Bluetooth remain working after display sleep / DarkWake; disabling automatic system sleep in macOS System Settings and using **Display Sleep only** is recommended.

---

## Key Platform Fixes Included in This EFI

If you are building a Hackintosh on a similar AMD Ryzen 9 8945HX (Dragon Range) + RTX 5060/5070 Laptop, the following fixes are already integrated:

1. **Fix `pci (build ...)` Boot Hang** (classic AMD 8945HX + RTX 5060 stall):
   - Enabled kernel patch `CaseySJ | IOPCIIsHotplugPort | Fix PCI bus enumeration on AM5 | 13.0+`;
   - Blocked `com.apple.iokit.IONDRVSupport` under `Kernel > Block`;
   - Added `ForgedInvariant.kext` v1.5.0 (Zen 4 TSC synchronization);
   - Disabled `WhateverGreen.kext`, set `ProcessorType = 3841` and `CustomSMBIOSGuid = True` (SMBIOS `MacBookPro16,1` on `main`);
   - Enabled `DisableRtcChecksum = True`, `LapicKernelPanic = True`, `DevirtualiseMmio = True` + full sub-4G `MmioWhitelist` (including `0xFF000000`) + `DisableVariableWrite = True` + `ResizeAppleGpuBars = 0` (for installation).
2. **Fix Lenovo AMD Laptop `VoodooGPIOAMD` Hang**:
   - Kept `VoodooGPIO.kext` for `VoodooI2C` symbol resolution, stripped the `VoodooGPIOAMD` personality from `Contents/Info.plist`, and paired with `-vi2c-force-polling` to drive the `SYNA2BA6` I2C touchpad cleanly.
3. **Fix Silent Internal Speakers on macOS 26 Tahoe**:
   - macOS 26 removes vanilla `AppleHDA.kext`; NullMoth's `NMXAudio.kext` only outputs to the 3.5mm headphone jack on this laptop (missing Lenovo ALC257/ALC3287 speaker EAPD/COEF initialization).
   - Integrated **`SimpleHDA.kext` v1.0.3** to dynamically restore vanilla `AppleHDA` via OpenCore (without breaking the APFS root seal), loaded strictly in `Lilu → AppleALC → SimpleHDA` order, with `DeviceProperties` `layout-id = <12000000>` (`18`) and **`nmxaudio=2`** in `boot-args` (restricting `NMXAudio` to NVIDIA HDMI/DP only).
4. **Fix Intermittent OpenCore Keyboard Freeze on Lenovo Insyde H2O BIOS**:
   - Added **`ps2kbdonly=1 ps2rst=0`** to `boot-args` to prevent `VoodooPS2Controller` from probing non-existent PS/2 mouse ports or hard-resetting the 8042 EC across warm macOS reboots;
   - Set `UEFI > Input` `TimerResolution = 0` (respecting Insyde's native 10ms timer), `KeyFiltering = True`, and `TakeoffDelay = 500000`;
   - Disabled Windows Fast Startup (`HiberbootEnabled = 0`).
5. **Fix macOS S5 Shutdown Turning into Reboot & Improve Dual-Boot Windows Compatibility**:
   - Added custom **`SSDT-FixShutdown.aml`** + DSDT `_PTS -> ZPTS` (`5F50545301` → `5A50545301`, `Count = 1`) guarded by `_OSI("Darwin") && Arg0 == 0x05`: dynamically walks the PCI Capability List (Cap ID `0x01`) on `\_SB.PCI0.GP17.XHC0`, `\_SB.PCI0.GP17.XHC1`, and `\_SB.PCI0.GP19.XHC2` to clear `PME_En` and `PME_Status` before S5 power-off;
   - Added `_OSI("Darwin")` guard to **`SSDT-ALIBFix.aml`** so non-macOS OSes forward `\_SB.ALIB` back to `\_SB.XLIB`;
   - Upgraded **`WTLWireless.kext` to v0.15.5** (including `HDR_TRANS` broadcast DHCP fix and 5.9 GHz SKU tables), added **macOS 26.7.4 (`25G422`)** native ABI, and fixed Tahoe missing `0x37`/`0x31` WCL-ready events + `getHW_ADDR (0x167)` which caused **iPhone Personal Hotspots and networks with Private Wi-Fi Address Off to fail with `0xe00002c2`** (submitted upstream in [Issue #14](https://github.com/watchthelight-labs/WTLWireless/issues/14) / [PR #15](https://github.com/watchthelight-labs/WTLWireless/pull/15)), plus restored `Scripts/WTLWireless-Recovery/` helper scripts;
   - **Dual-Boot Tip**: If you use Windows 11 Hibernate / Fast Startup, set **`Windows Boot Manager`** first in BIOS and press **`F12`** to boot `OpenCore` for macOS so Windows never receives OpenCore's global DSDT IRQ patches.
6. **Fix AMD `XHC1` USB 3.0 Drive Disconnects & Cascading Bluetooth Dropouts (`v1.1.2`)**:
   - Replaced `UTBDefault.kext` with a custom ThinkBook 16p G6 ADR **`UTBMap.kext`** mapping `XHC0 (15b6)`, `XHC1 (15b7)`, and `XHC2 (15b8)`, explicitly disabling the buggy internal `XHC1` port 4 (`0x1da0:5511`);
   - Added an OpenCore `Kernel > Patch` for **`IOUSBMassStorageInterfaceNub::CheckForAndEnableUAS`** (`com.apple.iokit.IOUSBMassStorageDriver`) to disable USB 3.0 UAS Streams on AMD `XHC1` and force Bulk-Only Transport (BOT), eliminating USB 3.0 disconnects under heavy write load and preventing MT7925 Bluetooth dropouts on the shared controller.
7. **Enable Native High-Speed Bidirectional MT7925 AWDL / AirDrop**:
   - Upgraded `WTLWireless.kext` with native `IO80211AWDLProtocol` (`awdl0`), peer-slot-aligned MT7925 off-channel ROC engine, **80 MHz VHT + 64-frame RX/TX Block Ack**, and fixes for false-positive `MtkStall` chip reloads & post-reload AWDL state cleanup ([`Yangcheng811/WTLWireless@tahoe-awdl-airdrop`](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop));
   - Upgraded `BTLEAdvFixup.kext` to v0.9.13 (rebased on `v0.7.0-beta.4`, [`Yangcheng811/ForbiddenItlwm@mt7925-btleadv`](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv), GPL-3.0, loaded after `LegionBtFix.kext`) with `-btleadv -btleadvnodupfilter -btleadvlocalkeys` and cold-boot Random Static Address fallback (`Own_Address_Type == 1/3`), fixing `STATUS 718` discovery failures without needing a Bluetooth toggle;
   - **AirDrop Usage Tip**: By macOS design, `sharingd` stops the AirDrop Bonjour server on demand when nearby iPhones go idle (BLE `GOODBYE`). If your iPhone occasionally shows *"No People Found"* or Mac → iPhone stays on *"Waiting..."* (`DNS Error: Refused`), open **Finder → AirDrop** on macOS and toggle **"Allow me to be discovered by"** from **No One → Everyone** (and set iPhone AirDrop to **Everyone for 10 Minutes**) to immediately wake `sharingd` and refresh its BLE advertising session — no reboot required.
8. **Enable Native Battery Low Power Mode & Real CPU Name in About This Mac**:
   - Switched `PlatformInfo > Generic > SystemProductName` to **`MacBookPro16,1`** (native 16-inch MacBook Pro SMBIOS supported by macOS 26 Tahoe), unlocking the native **Low Power Mode** dropdown in **System Settings → Battery**;
   - Updated `boot-args` from `revpatch=sbvmm` to **`revpatch=sbvmm,cpuname`** so `RestrictEvents.kext` no longer overrides NVRAM's `cpuname` patch and displays the real **`AMD Ryzen 9 8945HX`** in **About This Mac**.
9. **Integrated macOS Lenovo Vantage Replacement (`ThinkBook 16p G6 Toolbox`)**:
   - Bundled **`ThinkBookVPC.kext`** (with our read-only AMD `EC0` ACPI sensor fallback for `CPUT`/`GPUT`/`FANS`/`FA2S`) and **`SSDT-KBC0-MicMute.aml`** (for `\_SB.PCI0.LPC0.KBC0` F4 mic-mute remapping);
   - Pair with our standalone [**ThinkBook 16p G6 Toolbox `v3.1.5.2`**](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2) app (forked from [`pandariayu/thinkbook-toolbox`](https://github.com/pandariayu/thinkbook-toolbox), upstream [PR #1](https://github.com/pandariayu/thinkbook-toolbox/pull/1); see [Complete User Guide](https://github.com/Yangcheng811/thinkbook-toolbox/blob/thinkbook-16p-2025-g6-adr/README.en.md)) for `DYTC v5` power modes, live CPU/GPU temps & dual fan RPM, 80% battery conservation, rapid charge, always-on USB, Fn lock, 4-level keyboard backlight, CoreAudio Tap Dolby speaker tuning, tailored G6 ADR Drivers diagnostics, one-click RTX 5060 video green-screen fix, App/EFI Beta update channels, safe SHA-256 verified OpenCore EFI auto-updates/rollbacks (preserving SMBIOS), and a one-click `-v` verbose boot toggle.

---

## Complete Installation Guide

### 1. BIOS & Hardware Prerequisites
Press `F2` at boot to enter Lenovo BIOS:
1. **Graphics Mode (Required)**: Switch to **Discrete Graphics (dGPU Direct)** in BIOS or Lenovo Vantage / Legion Zone so the internal eDP panel is wired directly to the RTX 5060.
2. **Secure Boot**: Set to **Disabled** during initial installation (you can re-enable UEFI Secure Boot afterward — see Step 6).
3. **Fast Boot**: Set to **Disabled**.
4. Disable Windows Fast Startup in Windows (prevents EC keyboard lockouts and NTFS dirty-mount issues in dual-boot):
   ```cmd
   reg add "HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\Power" /v HiberbootEnabled /t REG_DWORD /d 0 /f
   ```

---

### 2. Create the macOS 26 Tahoe Installer USB
1. Prepare a ≥ 16 GB USB flash drive (will be erased; back up your data first).
2. Download the latest `1401` Windows tool from [nullmoth/1401 Releases](https://github.com/nullmoth/1401/releases) and build the **macOS 26 Tahoe** Recovery USB (this automatically writes `com.apple.recovery.boot` plus the offline `NullMoth/` GPU driver package and NVIDIA firmware).
3. **Replace EFI**: Delete the `EFI` folder on the USB drive and copy this repository's `EFI` folder to the USB root.
4. **Generate Your Own SMBIOS**:
   - Run [GenSMBIOS](https://github.com/corpnewt/GenSMBIOS), pick **`MacBookPro16,1`**, and generate new `SystemSerialNumber`, `MLB`, and `SystemUUID`.
   - Open `EFI/OC/config.plist` with ProperTree / OCAT and replace the placeholders under `PlatformInfo > Generic`.
5. **Copy Helper Scripts to USB** (already normalized to Unix `LF` line endings in `Scripts/`):
   - Copy `Scripts/WTLWireless-Recovery/` to the USB root and rename it to `WTLWireless/` (for Wi-Fi in macOS Recovery);
   - Overwrite `NullMoth/finish-setup.sh` on the USB with `Scripts/finish-setup.sh` (prevents `CRLF` `set: invalid option` errors in Recovery Terminal).

---

### 3. Boot from USB & Install macOS 26.7.3
1. Reboot, press `F12` to select the USB drive, and choose **`1401`** (macOS Recovery) in OpenCore.
2. **Connect to Wi-Fi in Recovery**:
   - Open **Utilities → Terminal** from the top menu bar and run:
     ```bash
     diskutil mount 1401
     bash /Volumes/1401/WTLWireless/recovery-wifi.sh
     ```
     *(If `diskutil mount 1401` says volume not found, run `diskutil list` to find the `1401` partition identifier e.g. `disk2s1`, then `diskutil mount disk2s1`.)*
3. Open **Disk Utility**, erase your prepared macOS partition as **APFS** (e.g., named `MacOS`), and close Disk Utility.
4. Select **Reinstall macOS Tahoe**, choose the `MacOS` partition, and let it download and install.
5. The installer will **automatically reboot 3–4 times**:
   - Because `DisableVariableWrite = True` is enabled for AMD safety, manually select **`macOS Installer`** in OpenCore on each reboot;
   - After the final stage, `macOS Installer` becomes **`MacOS`** (alongside `Recovery 26.7.3`). The first boot into `MacOS` will finish the progress bar and reboot once more cleanly.

---

### 4. Bypass Black-Screen Setup Assistant (Known macOS 26 Issue)
Before the RTX 5060 driver is installed, macOS 26 cannot render the initial Setup Assistant UI and shows a **black screen with only a white cursor** (1401 Issue #86). Bypass it in 1 minute:
1. Reboot into OpenCore and select **`Recovery 26.7.3`**.
2. Open **Utilities → Terminal**, mount the USB, and run:
   ```bash
   diskutil mount 1401
   sh /Volumes/1401/NullMoth/finish-setup.sh
   ```
   *(If you get `: invalid option`, strip Windows carriage returns first: `tr -d '\r' < /Volumes/1401/NullMoth/finish-setup.sh > /tmp/fs.sh && sh /tmp/fs.sh`.)*
3. Follow the prompts to enter a lowercase username, full name (press Enter), and password (twice). The script creates your admin account, writes `.AppleSetupDone`, and temporarily enables auto-login.
4. Type `reboot` and select **`MacOS`** in OpenCore to land directly on the macOS 26.7.3 desktop (unaccelerated UI will be sluggish at first — give it 20–30 seconds).

---

### 5. Install RTX 5060 Metal 3 Driver
1. On the desktop, open `NullMoth/` on the `1401` USB drive, extract and run **`1401-Mac-3.0.zip`** (if Gatekeeper blocks it, run `xattr -cr ~/Downloads/1401.app` in Terminal).
2. Follow `1401.app` to install the driver (it automatically uses the offline `nullmoth-nvidia-3.0.tar.gz` and NVIDIA firmware from the same folder, and adds the `NullMothSafe` fallback tool to OpenCore).
3. Reboot into `MacOS` and enjoy **full RTX 5060 Metal 3 acceleration**, **native Wi-Fi 7**, **internal speakers & headphones**, and **I2C touchpad**!
4. Once the login screen renders normally, disable the temporary "Automatic Login" in **System Settings → Users & Groups**.

---

### 6. Post-Install Polish (Recommended)
1. **Install Companion Control Center — [`ThinkBook 16p G6 Toolbox v3.1.5.2`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2) (Highly Recommended)**:
   - Both `ThinkBookVPC.kext` and `SSDT-KBC0-MicMute.aml` are already enabled in this EFI — **no extra EFI setup needed**. Download **`ThinkBookToolbox-3.1.5.2.dmg`** from our Release assets and drag `ThinkBookToolbox.app` into **Applications** (if Gatekeeper blocks first launch, right-click → Open, or run `xattr -dr com.apple.quarantine "/Applications/ThinkBookToolbox.app"`).
   - Unlocks `DYTC v5` power modes, live CPU/GPU temperatures & dual-fan RPM, 80% battery conservation, Dolby speaker tuning, tailored G6 ADR driver diagnostics, one-click RTX 5060 video green-screen fix, and **one-click SHA-256 verified OpenCore EFI auto-updates with automatic SMBIOS preservation** (see [Complete User Guide](https://github.com/Yangcheng811/thinkbook-toolbox/blob/thinkbook-16p-2025-g6-adr/README.en.md)).
2. **Fix 8-Hour Dual-Boot Time Drift (Windows vs macOS)**:
   - Right-click **`Scripts/Fix-Windows-UTC-Time.bat`** in Windows → **Run as Administrator** (sets `RealTimeIsUniversal = 1` and forces an NTP resync).
3. **Boot Directly from Internal SSD (No USB Needed)**:
   - Copy `EFI/OC` into your internal NVMe ESP at `\EFI\OC` (**do NOT overwrite `\EFI\Microsoft`**), then register `\EFI\OC\OpenCore.efi` as the first UEFI boot entry via `bcdedit` or BIOS.
4. **Optional — Clean Apple Logo Boot (Toggle Verbose `-v`)**:
   - **Recommended**: Toggle **Verbose boot (`-v`)** with one click inside **ThinkBook 16p G6 Toolbox → Drivers** (or **Settings → General**) — automatically backs up and validates `config.plist`, taking effect on next reboot.
   - **Manual**: Remove `-v` from `NVRAM > Add > 7C436110-AB2A-4BBB-A880-FE41995C9F82 > boot-args` and set `Misc > Debug > Target = 3`. You can still hold `Win + V` (`Cmd + V`) after selecting macOS in OpenCore for one-time verbose logging.
5. **Optional — Re-Enable UEFI Secure Boot (Verified Working)**:
   - Set `UEFI > Quirks > DisableSecurityPolicy = True` in `config.plist` (keeps `Misc > Security > SecureBootModel = Disabled` for NullMoth's unsigned kexts, while allowing Apple's `boot.efi` to pass firmware verification);
   - Generate your own RSA-2048 SHA-256 Authenticode certificate, sign all 8 `.efi` binaries in `EFI/OC/` (`OpenCore.efi`, `HfsPlus.efi`, `OpenCanopy.efi`, `OpenRuntime.efi`, `ResetNvramEntry.efi`, `ParadePortReset.efi`, `MtkBtReset.efi`, `NullMothSafe.efi`), enter BIOS **Setup Mode** (Clear/Reset Secure Boot Keys), enroll Lenovo's factory `dbxDefault` + `dbDefault` + your custom cert into `db` + `KEKDefault` + Lenovo's original `PKDefault`, and re-enable Secure Boot in BIOS.

---

## Contributors & Credits

### Project Contributors
- **[@Yangcheng811](https://github.com/Yangcheng811)** — Project author, hardware testing & maintenance on Lenovo ThinkBook 16p 2025 (G6 ADR / `21U0`)
- **Google Antigravity (Gemini)** — Co-developed EFI bring-up, ACPI/DSDT patching, driver troubleshooting, release automation & bilingual documentation
- **OpenAI Codex** — Co-investigated `CoreDisplay` / `AppleBacklight` / `NVRMFB` binary reverse-engineering and authored the pure-EFI minimum-brightness floor fix (`-rmbprobefloor`)

### Open-Source Credits & Licenses

This repository builds upon the amazing open-source Hackintosh community (original component licenses are included in `LICENSES/`):

- [Acidanthera / OpenCorePkg](https://github.com/acidanthera/OpenCorePkg) & `Lilu`, `VirtualSMC`, `AppleALC`, `RestrictEvents`, `BlueToolFixup`, `NVMeFix`, `VoodooPS2`, `BrightnessKeys`
- [NullMoth / 1401](https://github.com/nullmoth/1401) & [nvidia-macos-driver](https://github.com/nullmoth/nvidia-macos-driver) (RTX 5060 Metal 3 driver & 1401 builder)
- [watchthelight-labs / WTLWireless](https://github.com/watchthelight-labs/WTLWireless) & [WTLLegionBtFix](https://github.com/watchthelight-labs/WTLLegionBtFix) (MediaTek MT7925 native Wi-Fi 7 & Bluetooth)
- [retropineaple / ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm) (`BTLEAdvFixup` GPL-3.0 & Tahoe AWDL protocol reference)
- [laobamac / SimpleHDA](https://github.com/laobamac/SimpleHDA) (Dynamic vanilla AppleHDA restoration on macOS 26 Tahoe)
- [AMD-OSX / AMD_Vanilla](https://github.com/AMD-OSX/AMD_Vanilla) & [ChefKissInc / ForgedInvariant](https://github.com/ChefKissInc/ForgedInvariant)
- [VoodooI2C / VoodooI2C](https://github.com/VoodooI2C/VoodooI2C) & [USBToolBox / kext](https://github.com/USBToolBox/kext)
- [dortania / OpenCore-Install-Guide](https://dortania.github.io/OpenCore-Install-Guide/)
