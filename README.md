# Lenovo ThinkBook 16p 2025 (G6 ADR) Hackintosh EFI — AMD Radeon 610M Dual-GPU Stable (`RembrandtGfx`, `v1.2.0-igpu`)

<p align="center">
  <b>English</b> | <a href="README.zh-CN.md">简体中文</a>
</p>

> [!CAUTION]
> **Severe Bugs in Previous `v0.3.1-alpha` (and `raphael-610m-gfx` `v0.1.0-alpha`) — Please Upgrade to `v1.2.0-igpu`!**
> `v0.3.1-alpha` lacked the `displaypolicyd` GMUX bypass for `MacBookPro16,1` (causing a **backlight-on black screen at boot**), as well as the 2-CU `GE_PC_ALLOC` Metal/OpenGL fix and `alloclow` VRAM fallback (causing System Settings freezes and `?` icons). All of these severe bugs are fixed starting in `v1.0.0-igpu` (`RembrandtGfx v1.0.0`).

> **Branch Notice (`igpu-610m-rembrandtgfx` — Dual-GPU Stable `v1.2.0-igpu`)**
> - This branch provides the **stable OpenCore 1.0.9 EFI for BIOS Hybrid Graphics Mode** on the **Lenovo ThinkBook 16p 2025 G6 ADR (Ryzen 9 8945HX)**; latest stable [`v1.2.0-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.0-igpu) drives the **AMD Radeon 610M (`1002:164e` / Fire Range `1002:13c0`) iGPU** via our custom-ported **`RembrandtGfx.kext` `v1.3.0`** ([source: `Yangcheng811/raphael-610m-gfx`](https://github.com/Yangcheng811/raphael-610m-gfx)) and **Surgical PAT `PA6=WB`** alongside **NullMoth 3.1 / 3.4.1** for the **NVIDIA GeForce RTX 5060 Laptop GPU**.
> - Looking for **RTX 5060 Discrete-Direct mode (full dGPU-driven 240 Hz desktop animations & rendering)**? Switch to the [`main`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/main) branch (latest stable [`v1.2.8`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.8)).
> - **SMBIOS Sanitized**: `PlatformInfo > Generic` contains placeholder values — **generate your own `MacBookPro16,1` SMBIOS before booting** (**do NOT boot with the all-zero `SystemUUID`, or macOS 26 Tahoe will stall during boot**).
> - **Version History**: Only the latest stable release per branch is kept on GitHub Releases. Browse or download all historical versions in **[Version History (`VERSIONS.md`)](VERSIONS.md)**.

---

## Which Branch Should I Choose? (`main` dGPU-Direct vs. `igpu-610m-rembrandtgfx` Hybrid Dual-GPU)

> **Key macOS Architecture Fact**: macOS `WindowServer` (all desktop animations, Mission Control, Dock, Liquid Glass blur) **always runs on the GPU physically wired to the built-in display** — macOS cannot offload `WindowServer` compositing to a headless dGPU in Hybrid mode. Choose the branch that matches your workflow:

| Aspect | [`main`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/main) (`v1.2.8` · **dGPU-Direct Daily Driver**) | **`igpu-610m-rembrandtgfx`** (`v1.2.0-igpu` · **Hybrid Dual-GPU Stable**) |
|---|---|---|
| **BIOS Graphics Mode** | **Discrete Graphics (dGPU Direct)** | **Hybrid Graphics (Switchable)** |
| **Desktop & Animations** | **RTX 5060 (8 GB VRAM) drives `WindowServer` & all animations natively** | AMD 610M (2 CU / shared UMA) drives built-in eDP compositing; Metal compute & video decode offload to RTX 5060 |
| **Heavy Multi-App Smoothness** | **Best** (silky 240 Hz even with dozens of windows & animated wallpapers) | Smooth for light–medium workloads; **with 16 GB RAM + 1 GB UMA, many open HiDPI windows or live wallpapers will stutter on 2 CUs** (120 Hz + static wallpaper recommended) |
| **Windows AAA Gaming RAM** | **Full 16 GB available** (iGPU disabled, 0 MB reserved) | BIOS UMA reserves 1–2 GB (keep **1 GB** on 16 GB laptops so Windows retains 15 GB; 32 GB laptops can comfortably use **2 GB**) |
| **Battery Life & Thermals** | Higher idle power (dGPU always active) | **Lower idle power** on 610M + `MacBookPro16,1` Low Power Mode |
| **Dual-Boot Convenience** | Requires BIOS MUX switch if Windows uses Hybrid mode | **No BIOS switching needed** between Windows and macOS |
| **About This Mac** | `NVIDIA GeForce RTX 5060 Laptop GPU 8 GB` | **Natively displays BOTH `AMD Radeon 610M 1 GB` and `NVIDIA GeForce RTX 5060 Laptop GPU 8 GB`** |

**Recommendation:**
- **Choose `main` (Discrete-Direct — recommended for most daily users)**: If you want **buttery 240 Hz animations under heavy multi-window / Dynamic Wallpaper loads**, and play **RAM-hungry Windows AAA games on a 16 GB laptop** (keeps all 16 GB RAM available).
- **Choose `igpu-610m-rembrandtgfx` (Hybrid Dual-GPU Stable)**: If you prioritize **lighter power draw / battery life**, want **zero BIOS switching** between Windows and macOS, want to use **both 610M + RTX 5060 together**, or have **32 GB RAM** (where allocating 2 GB BIOS UMA is painless).

> [!NOTE]
> **Roadmap — Unified Single-Branch EFI Coming Soon**: In the coming weeks, `igpu-610m-rembrandtgfx` (Hybrid Dual-GPU) and `main` (Discrete-Direct) will be **merged into a single unified EFI branch** so one EFI works seamlessly under both BIOS graphics modes with zero manual switching. Existing **ThinkBook 16p G6 Toolbox** users will receive a smooth automatic migration.

---

## Screenshots (macOS 26.7.4 Tahoe — Hybrid / Dual-GPU Mode)

<table>
  <tr>
    <th width="50%">About This Mac (<code>MacBookPro16,1</code> · Ryzen 9 8945HX + Native Dual-GPU Display)</th>
    <th width="50%">System Information (AMD 610M Metal 3 + NVIDIA RTX 5060)</th>
  </tr>
  <tr>
    <td width="50%"><img src="assets/igpu-about-this-mac-dualgpu.jpg" alt="About This Mac - AMD Radeon 610M + NVIDIA RTX 5060 Dual GPU" width="100%"></td>
    <td width="50%"><img src="assets/igpu-system-info.jpg" alt="System Information - Dual GPU" width="100%"></td>
  </tr>
</table>

---

## What's New in `v1.2.0-igpu` (Latest Stable)

Powered by [`raphael-610m-gfx` `v1.3.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.3.0) (with community contributions from **[@Game-5040](https://github.com/Game-5040)** / [`gpumux-610m-macos`](https://github.com/Game-5040/gpumux-610m-macos), GPL-2.0) and a **dual-GPU-safe Surgical PAT `PA6=WB` kernel patch**:

1. **`RembrandtGfx.kext` `v1.3.0` — Fire Range `1002:13c0`, `WindowServer` VRAM Fast-Path, True Backlight-Off & SMU Sleep Downclock**
   - **AMD Fire Range 610M (`1002:13c0`, Ryzen 9000HX) Support**: Recognizes and spoofs `1002:13c0` alongside `1002:164e` (Raphael) with zero regression;
   - **`WindowServer` VRAM Fast-Path Layered Over GTT v2.5** (default ON `cap=180 MB` with `64 MB` free-VRAM safety floor, opt-out `-rmbnowsvram`): Keeps hot `WindowServer` compositing surfaces in fast native VRAM while routing remaining large surfaces through GTT v2.5 (`pool_hits == cpu_zeroes == maps_pruned`, zero icon corruption) and adds lock-free O(1) VRAM telemetry (`debug.rmb_vram_free_mb`, `debug.rmb_gtt_skip_ws_vram`);
   - **True Display-Off Backlight, DMUB Reset Race Fix, Opt-In `-rmbkeepdsc` & SMU 400 MHz Sleep Downclock**: Cleanly powers down eDP backlight (`BL_PWM_CNTL=0` + `PANEL_BLON=0` preserving `VDD`) while staying 100% compatible with `-rmbprobefloor` (CSOT `0e77:1659` 0-bar dim floor), drops `rmbmingfxclk` to `400 MHz` during sleep and restores on wake, and adds opt-in `-rmbkeepdsc` & `rmbqcshim=1`.
2. **Surgical PAT `PA6=WB` Kernel Patch (macOS 15.0+ / 26.x, Dual-GPU Safe)**
   - Replaces stock `Algrey / Zormeister` (`PA6=0x07 UC-`) with a surgical patch (`89c081e2ffff00ff81ca000001000f30` → `89c081e2ffff00ff81ca000006000f30`) that sets only `PA6=0x06 WB` while preserving `PA2/PA3/PA7=UC-/UC` to keep RTX 5060 `NVRM` MMIO (`caching=1 UC`) 100% intact.
   - Cold-boot verified on ThinkBook 16p 2025 (macOS 26.7.5 `25G450`, 610M + RTX 5060 NullMoth 3.4.1): `pool_hits == cpu_zeroes == maps_pruned = 13,401` (0 gap), `rmb_gtt_skip_ws_vram = 58`, `rmb_vram_free_mb = 801 MB`, `alloclarge_fails = 0`, 240 Hz ProMotion, 0-bar visible dim floor, I2C touchpad & Wi-Fi 7/BT all working cleanly.

---

## Highlights from `v1.1.0-igpu`

Powered by [`raphael-610m-gfx` `v1.2.1`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.1) (GTT Overflow v2.5) and **`SSDT-ALIBFix.aml` Rev 2**, **breaking through the 512 MB BIOS UMA wall with zero icon corruption while fixing Windows Modern Standby freezes**:

1. **Pooled GTT Overflow v2.5 (`rmbgttoverflow=3`, `rmbgttcpuzero=1`, `rmbgttprunemaps=2`) — Free VRAM Jumps from `2.16 MB` to `305.2 MB` with Zero Icon Corruption**
   - Intercepts `IOAccelResource2::allocMemory` strictly for 610M (zero impact on RTX 5060) to route eligible `0x40` textures and non-scanout `0xc0` App `IOSurface`s into Apple's native O(1) `orphanedReusableSysMemoryPool` while guarding active scanout framebuffers via `AMDHWDisplay::getDisplayPipeTransactionFlip`;
   - Replaces async `SDMA0_PAGE` zeroing with **synchronous CPU `bzero` + `flushProcessorCacheForOut()`** plus **native `IOAccelMemory::pruneOrphanedMappings()`** on every pool hit, guaranteeing fresh `IOAccelMemoryMap` / GPU VA / AMD PTEs with zero dirty-buffer leaks and halving `gartUsedBytes` (`338.5 MB / 6.0 GB`);
   - Cold-boot verified on 512 MB BIOS UMA: **`pool_hits == cpu_zeroes == maps_pruned` (`26,735 / 26,735`, 0 gap)**, **`vramFreeBytes = 305.2 MB / 512 MB`**, **`alloclarge_fails = 0`**, `vramEvictionWaitTime = 0`, `Swap = 0`, 93% SysMem reuse rate, 100% clean Dock & Apps icons, zero `gpuRestart` / WATCHDOG.
2. **Windows Modern Standby (S0ix) Fix (`SSDT-ALIBFix.aml` Rev 2, 112 B)**
   - Guards `Return (Zero)` strictly under `If (_OSI ("Darwin"))` and forwards `\_SB.XLIB(Arg0, Arg1)` on non-Darwin OSes (matching `main` branch bytecode), eliminating Windows unresponsiveness after automatic screen-off when booted through OpenCore.

---

## Highlights from `v1.0.8-igpu` – `v1.0.9-igpu`

Powered by [`raphael-610m-gfx` `v1.1.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.1.0), delivering two major iGPU usability upgrades:

1. **Pure-EFI Fix for Minimum Brightness Black Screen (`-rmbprobefloor`, CSOT `MNG007DA6-2` / `0e77:1659`)**
   - Root-caused 0-step blackout (backlight lit, pixels dimmed to black) to `CoreDisplay` writing `brightness-probe = 0` → `linear-brightness-probe = 6590` → normalized `0` → `SetLinearBrightness(0)`;
   - With `-rmbprobefloor` enabled in `RembrandtGfx.kext v1.1.0`, `brightness-probe` `0 -> 1` (`7405` / linear `0.013826`) is clamped strictly for panel `0e77:1659` only while the active video stream is running and no power-off is pending — keeping minimum brightness dimly visible with zero flicker and zero user-space daemons while leaving display sleep/DPMS/shutdown untouched.
2. **SMU 13.0.5 `GFXCLK` Floor (`rmbmingfxclk=1600`) & Small-UMA Telemetry**
   - Adds `PPSMC_MSG_SetSoftMinGfxclk` / `GetGfxclkFrequency` support with default boot-arg `rmbmingfxclk=1600`, eliminating 610M's `600 MHz` idle clock-ramp stutter for noticeably smoother desktop interaction (tunable via `sysctl debug.rmb_gfxclk` / `debug.rmb_min_gfxclk`);
   - Also exposes live `debug.rmb_alloclow_*` / `debug.rmb_alloclarge_*` counters and an off-by-default (`debug.rmb_gttoverflow=0`) experimental GTT overflow research hook.

---

## Core Capabilities from `v1.0.0-igpu`

Powered by [`raphael-610m-gfx` `v1.0.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.0.0), resolving all severe bugs from `v0.3.1-alpha`:

1. **Fixed `MacBookPro16,1` Backlight-On Boot Black Screen (`displaypolicyd` GMUX Bypass)**
   - Added a runtime `cs_validate_page/range` patch in `RembrandtGfx.kext` (`umdpatch.cpp`) that bypasses `/usr/libexec/displaypolicyd`'s GMUX board-id table on `MacBookPro16,1`, eliminating the infinite `AppleMuxControl` stall while preserving native **Battery Low Power Mode** and **240 Hz ProMotion** (opt-out: `-rmbnodpdpatch`).
2. **Fixed 2-CU Desktop Freezes & `?` Icons in System Settings (`GE_PC_ALLOC` Metal + OpenGL)**
   - Applies `GE_PC_ALLOC 0x3ff -> 0x7e` to both `AMDRadeonX6000MTLDriver` and `AMDRadeonX6000GLDriver`, eliminating 2-CU parameter-cache oversubscription hangs and VM fault loops (opt-out: `-rmbnopcalloc7e`).
3. **Native Dual-GPU Display in About This Mac + Real iGPU Model Name**
   - Updated `DeviceProperties` iGPU `model` to **`AMD Radeon 610M`**;
   - Added a zero-disk-modification `cs_validate_page/range` runtime patch in `RembrandtGfx.kext` (`umdpatch.cpp`) for `System Information.app` and `AboutExtension.appex` (`SPInfoDisplayList`) so macOS natively shows both **`AMD Radeon 610M 1 GB`** and **`NVIDIA GeForce RTX 5060 Laptop GPU 8 GB`** in **About This Mac** and **System Settings → General → About** (opt-out: `-rmbnoaboutdualgpu`).
4. **Ported `alloclow / allocboth` VRAM Fallback & Production `boot-args` Cleanup**
   - Ported `wzh4869`'s `alloclow / allocboth` full-VRAM non-contiguous retry fallback (including lower 256 MB BAR0) to `probe.cpp`, greatly reducing allocation failures and texture thrashing on 512 MB–1 GB UMA (opt-out: `-rmbnoalloclow`);
   - Removed `debug=0x100` and `-rmbsubmitscan` and added **`-rmbnodisklog`** to disable periodic 0.5 s kernel log `fsync` jitter for daily use.

---

## Previously Integrated Capabilities (`v0.2.0-alpha` – `v0.3.1-alpha`)

- **Native Battery Low Power Mode (`MacBookPro16,1`) & Real CPU Name (`AMD Ryzen 9 8945HX`)**: `revpatch=sbvmm,cpuname`.
- **Native High-Speed MT7925 AirDrop & 5 GHz WPA3 Hotspot**: `WTLWireless.kext` v0.15.5 native `awdl0` engine (VHT 80 MHz 2×2 MCS 9 + 64-frame A-MPDU + `MtkAwdlBurstDetector`, verified **35.84 MB/s Mac → iPhone with 0 packet loss**, [`Yangcheng811/WTLWireless@tahoe-awdl-airdrop`](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop)) + `BTLEAdvFixup.kext` v0.9.13 (zero cold-boot `STATUS 712` IRK fix, [`Yangcheng811/ForbiddenItlwm@mt7925-btleadv`](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv), GPL-3.0).
- **Native 240 Hz + ProMotion (60–240 Hz VRR) via eDP DSC**: Run **`Scripts/install-240hz-edid.command`** once and reboot to unlock `60 / 120 / 165 / 240 Hz` + ProMotion (opt-out `-rmbno240`).
- **AMD `XHC1` USB 3.0 & Dual-Guard Warm-Reboot USB/Bluetooth**: Bundled OpenCore UEFI pre-boot drivers **`ParadePortReset.efi` v1.1** (source in `Scripts/ParadePortReset/`, dual-half Port 1 VBUS power-cycle eliminating bidirectional warm-reboot `SET_ADDRESS_FAILURE` without disturbing shared receiver/BT) + **`MtkBtReset.efi` v1.1** (source in `Scripts/MtkBtReset/`, adds active `ConnectController` forced enumeration to prevent lazy-enumeration skips) + `WTLWirelessBt` kernel dirty-RAM CONNV3 self-healing, `HCI 0x1001` liveness guard, and **`-mtkbtaltmac`** RAM-only MAC isolation + custom `UTBMap.kext` + UAS Streams disable kernel patch.
- **`collect_stb` 40 s `WindowServer` Watchdog Fix** & **DarkWake ~21 s Black Screen Fix**.
- **NullMoth 3.1 / 3.4.1 Dual-GPU Coexistence**: 610M marked `isLowPower = true`, RTX 5060 marked `isRemovable = true` (supports Finder's *"Prefer External GPU"* checkbox or global Metal offload via `defaults write -g GPUSelectionPolicy preferRemovable && defaults write com.apple.Metal deviceNameMatch "NVIDIA"`).

---

## Hardware Limitations & Tuning Tips

1. **BIOS UMA VRAM & Refresh Rate Tuning**:
   - **16 GB RAM laptops (with Windows AAA gaming)**: Keep BIOS UMA at **`1 GB`** (leaving 15 GB for Windows), set macOS display refresh rate to **`120 Hz`**, and use a **static wallpaper** (live video wallpapers saturate 610M's 2 CUs & VRAM bandwidth);
   - **32 GB RAM laptops**: Set BIOS UMA to **`2 GB`** for much smoother multi-window animations;
   - **Heavy multitasking / full 240 Hz animations**: Use the [`main`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/main) **Discrete-Direct** branch instead.
2. **ACPI S3 Sleep**: This laptop's BIOS only exposes Windows S0ix Modern Standby (no ACPI S3); use **Display Sleep only**.
3. **RTX 5060 Online Video Green Screen / Intermittent Blackouts (NullMoth v3.4.1 / Blackwell NVDEC)**: If certain online streams (e.g., 1080p60 on Bilibili in Chrome) show a solid dark-green frame ([nvidia-macos-driver #472](https://github.com/nullmoth/nvidia-macos-driver/issues/472) / [#519](https://github.com/nullmoth/nvidia-macos-driver/issues/519)), or exhibit periodic blackouts with `NVMTL_NVENCVT=1`, run the following to disable NVDEC hardware decode (no EFI changes needed; keeps Metal rendering, 240 Hz display, and NVENC encoding intact while falling back to smooth Apple software decoding on the 16C/32T Ryzen 9 8945HX):
   ```bash
   sudo sed -i '' '/^NVMTL_NVENCVT=/d;/^NVMTL_NO_NVDEC/d' /Library/GPUBundles/nvmtl/nvrm610.conf
   printf 'NVMTL_NO_NVDEC=1\nNVMTL_NO_NVDEC_HEVC=1\n' | sudo tee -a /Library/GPUBundles/nvmtl/nvrm610.conf
   killall VTDecoderXPCService 2>/dev/null || true
   ```
   Quit (`Cmd+Q`) and reopen your browser afterward — or toggle this with one click inside **[`ThinkBook 16p G6 Toolbox v3.1.5.2`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2) → Drivers** *(also includes embedded OpenCanopy Theme Studio v1.0.1 with the GPL-3.0 [Tachibana Sherry Theme](https://github.com/Yangcheng811/Tachibana-Sherry-OpenCore-Theme), safe EFI auto-updater, and `-v` toggle)*. *(Future NullMoth driver upgrades may overwrite `/Library/GPUBundles/nvmtl/nvrm610.conf`; re-verify after upgrading.)*

---

## Current EFI Configuration Summary

- **`boot-args`**:
  ```text
  -v keepsyms=1 nvfb=1 nvaccel=1 nvfbheads=4 nvfbhotplugpoll=3 -nvkmsnosmooth amfi_get_out_of_my_way=0x1 amfi=0x80 ipc_control_port_options=0 gfxrst=4 -vi2c-force-polling mtkfe=native mtknativeif=1 revpatch=sbvmm,cpuname nmxaudio=2 ps2kbdonly=1 ps2rst=0 -lilubetaall -rmbnousb4sleep -rmbnohalt -rmbnomode2 -rmbnosleep -rmbnodispsleep -rmbnolinkwatch -rmbnopresdiag -rmbnodmubpoll -btleadv -btleadvnodupfilter -btleadvlocalkeys -btleadvirklist -rmbnodisklog -mtkbtaltmac -rmbprobefloor rmbmingfxclk=1600 rmbgttoverflow=3
  ```
- **`Booter > Quirks > ResizeAppleGpuBars`**: `10`
- **PAT Kernel Patch (15.0+)**: `Surgical | _mtrr_update_action / _pat_init | Fix PAT PA6=WB (keep PA2/3/7 UC) | 15.0+` (`Enabled = true`, replaces `Algrey / Zormeister 15.0+`)
- **Driver Source Repository**: [`Yangcheng811/raphael-610m-gfx`](https://github.com/Yangcheng811/raphael-610m-gfx) (Tag: [`v1.3.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.3.0)).

---

## Contributors & Credits

### Project Contributors
- **[@Yangcheng811](https://github.com/Yangcheng811)** — Project author, hardware testing & maintenance on Lenovo ThinkBook 16p 2025 (G6 ADR / `21U0`)
- **Google Antigravity (Gemini)** — Co-developed EFI bring-up, iGPU driver porting, SMU/VRAM engineering, release automation & bilingual documentation
- **OpenAI Codex** — Co-investigated `CoreDisplay` / `AppleBacklight` / `NVRMFB` binary reverse-engineering and authored the pure-EFI minimum-brightness floor fix (`-rmbprobefloor`)

### Open-Source Credits
- Upstream iGPU bring-up architecture: [caoshiyuan0211-blip / winmax2-2022-6800u-hackintosh](https://github.com/caoshiyuan0211-blip/winmax2-2022-6800u-hackintosh) (`RembrandtGfx`)
- Fire Range `1002:13c0`, `WS VRAM Fast-Path`, `-rmbkeepdsc`, true display-off backlight, DMUB reset fix, SMU sleep downclock & Surgical PAT `PA6=WB` verification: **[@Game-5040](https://github.com/Game-5040)** ([`gpumux-610m-macos`](https://github.com/Game-5040/gpumux-610m-macos), GPL-2.0; [`raphael-610m-gfx#1`](https://github.com/Yangcheng811/raphael-610m-gfx/issues/1))
- 2-CU `GE_PC_ALLOC` & `alloclow` VRAM fallback references: RLuf 610M patches & `wzh4869/Radeon-680M-Hackintosh`
- Full platform credits & component licenses: see `LICENSES/` and [`main` README](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/blob/main/README.md).
