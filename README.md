# Lenovo ThinkBook 16p 2025 (G6 ADR) Hackintosh EFI — AMD Radeon 610M iGPU (`RembrandtGfx`, `v0.3.1-alpha`)

<p align="center">
  <b>English</b> | <a href="README.zh-CN.md">简体中文</a>
</p>

> **Branch Notice (`igpu-610m-rembrandtgfx` — Dual-GPU Coexistence `v0.3.1-alpha`)**
> - This branch provides the **experimental AMD Radeon 610M (`1002:164e`) iGPU + RTX 5060 Dual-GPU OpenCore 1.0.9 EFI** powered by our custom-ported **`RembrandtGfx.kext`** ([source repository](https://github.com/Yangcheng811/raphael-610m-gfx), ported from [caoshiyuan0211-blip/winmax2-2022-6800u-hackintosh](https://github.com/caoshiyuan0211-blip/winmax2-2022-6800u-hackintosh) to **Raphael / `gfx1036`**, spoofing `0x73ff` RX 6600 on **macOS 26.7.4 (`25G422`)**) alongside **NullMoth 3.1** for the NVIDIA RTX 5060 Laptop GPU, with **Native Bidirectional MT7925 AirDrop**, **`MacBookPro16,1` Battery Low Power Mode**, and real **`AMD Ryzen 9 8945HX`** CPU name.
> - Looking for the **dGPU-only (RTX 5060) EFI**? Switch to the [`main`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/main) branch (latest stable [`v1.2.0`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.0)).
> - **SMBIOS Sanitized**: `PlatformInfo > Generic` contains placeholder values — **generate your own `MacBookPro16,1` SMBIOS before booting** (**do NOT boot with the all-zero `SystemUUID`, or macOS 26 Tahoe will stall during boot**).

---

## Screenshots (macOS 26.7.4 Tahoe — Hybrid / Dual-GPU Mode)

| About This Mac (`AMD Radeon RX 6600`) | System Information (610M `0x73ff` Metal + RTX 5060) |
| :---: | :---: |
| ![About This Mac - RX 6600](assets/igpu-about-this-mac.jpg) | ![System Information - Dual GPU](assets/igpu-system-info.jpg) |

---

## What's New in `v0.3.1-alpha`

### Native Battery Low Power Mode (`MacBookPro16,1`) & Real CPU Name
- Switched `PlatformInfo > Generic > SystemProductName` to **`MacBookPro16,1`** (native 16-inch MacBook Pro SMBIOS supported by macOS 26 Tahoe), unlocking the native **Low Power Mode** option in **System Settings → Battery**.
- Updated `boot-args` from `revpatch=sbvmm` to **`revpatch=sbvmm,cpuname`** so `RestrictEvents.kext` displays the real **`AMD Ryzen 9 8945HX`** in **About This Mac**.

### Native Bidirectional MT7925 AirDrop (`v0.3.0-alpha`+)
- **Native `awdl0` AWDL Engine in `WTLWireless.kext`** ([source: `Yangcheng811/WTLWireless@tahoe-awdl-airdrop`](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop)):
  - Implements native `IO80211AWDLProtocol` (`awdl0`) and an MT7925 off-channel ROC TDM engine aligned to the peer's 16-slot EAW schedule (`TLV 4` + `TLV 18`), with per-ROC `UNI_SNIFFER`, Connac3 `OMAC_IDX=1` / `WCID=2` (`STA_REC_MLD`), full PSF/MIF TLV assembly (`TLV 4/5/18/24/7`), `PeerServiceCache`, and in-place IPv6 L4 checksum completion.
- **MT7925 BLE Extended Advertising Fix via `BTLEAdvFixup.kext`** ([source: `Yangcheng811/ForbiddenItlwm@mt7925-btleadv`](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv), GPL-3.0):
  - Enables `bluetoothd` BLE extended advertising and scanning on third-party MT7925 USB Bluetooth (`0489:e111`) with `-btleadv -btleadvnodupfilter` (plus APFS `#62` integrity rescue), allowing Mac ↔ iPhone AirDrop discovery and `NeedsCLink` wake.
- **Current Beta Notes**:
  - **Bidirectional Mac ↔ iPhone file transfer works** with 0 packet errors; transfer speed is currently conservative (~1 MB/s legacy OFDM12) and will be accelerated (HT/VHT 80 MHz + 2×2 MIMO + A-MPDU) in upcoming updates.
  - **AirDrop Wakeup Tip**: By macOS design, `sharingd` stops the AirDrop Bonjour server on demand when nearby iPhones go idle (BLE `GOODBYE`). If your iPhone occasionally shows *"No People Found"* or Mac → iPhone stays on *"Waiting..."* (`DNS Error: Refused`), open **Finder → AirDrop** on macOS and toggle **"Allow me to be discovered by"** from **No One → Everyone** (and set iPhone AirDrop to **Everyone for 10 Minutes**) to immediately wake `sharingd` and refresh its BLE advertising session — no reboot required.
  - Before installing a macOS system update, temporarily remove `-btleadv` and `-btleadvnodupfilter` from `boot-args`.

---

## Previous Changes (`v0.2.0-alpha` – `v0.2.3-alpha`)

### AMD `XHC1` USB 3.0 & Bluetooth Stability Fix (`v0.2.3-alpha`)
- **Custom ThinkBook 16p G6 ADR USB Map (`UTBMap.kext`)**: Replaced `UTBDefault.kext` with a dedicated `UTBMap.kext` mapping `XHC0 (15b6)`, `XHC1 (15b7)`, and `XHC2 (15b8)`, explicitly disabling the buggy internal `XHC1` port 4 (`0x1da0:5511`).
- **Disable USB 3.0 UAS Streams on AMD `XHC1`**: Added an OpenCore `Kernel > Patch` for `IOUSBMassStorageInterfaceNub::CheckForAndEnableUAS` (`com.apple.iokit.IOUSBMassStorageDriver`) to force Bulk-Only Transport (BOT), eliminating USB 3.0 flash drive / SSD disconnects under heavy write loads and preventing cascading MT7925 Bluetooth dropouts on the shared `XHC1` controller.

### 0. Native 240 Hz + ProMotion (60–240 Hz VRR) via eDP DSC (`v0.2.2-alpha`, `RembrandtGfx` `f7efed5`)
- **eDP DSC 12 bpp Unlocked**: Patched 3 hardcoded `SIGNAL_TYPE_DISPLAY_PORT (0x20)` checks in Apple's `AmdDalServices` (`setupDsc`, `createStream`, `sendDscEnable`) to `testb $0xa0` (`DP 0x20 | eDP 0x80`), enabling native HBR2 4-lane DSC transport on the internal eDP panel (`-rmbno240` disables).
- **PMFW Clock Boost for High-Refresh eDP**: Automatically votes `DISPCLK/DPPCLK` up to `1200 MHz` when eDP pixel clock exceeds `600 MHz` (`165 Hz` / `240 Hz`).
- **Verified Hardware 240 Hz & ProMotion**: Run `Scripts/install-240hz-edid.command` once (double-click or run in Terminal, then reboot) to install `DisplayVendorID-e77/DisplayProductID-1659` into `/Library/Displays/Contents/Resources/Overrides/` and unlock `60 / 120 / 165 / 240 Hz` and **ProMotion (60–240 Hz Adaptive-Sync VRR)** in System Settings → Displays (measured `240.05 Hz` hardware VSync via `CVDisplayLink`).

### 1. Raphael 610M Stability Fixes (`RembrandtGfx` `3d8fa05`)
- **`collect_stb` Watchdog Deadlock Fixed**: Hooked `AMDRadeonX6000_AMDNavi23Hardware::collect_stb(AmdStbInfo*)` to return `false` on Raphael, eliminating the infinite STB register polling loop (`0xecc182`/`0xecc183`) that previously froze `WindowServer` for 40 s.
- **GC 10.3.6 Golden Registers & MMIO Safety**: Added GC 10.3.6 golden registers (`SQG_CONFIG`, `SX_DEBUG_1`; opt-out `-rmbnogoldenguard`) and guarded `0xFFFFFFFF` GC/MMIO reads.
- **Reduced Background Overhead**: Disabled 5 s periodic VRAM page-table scans by default (opt-in `-rmbptperiodic`), cleaned up SMU `DisallowGfxOff(0x17)` handling, and updated DCN/DMUB/SMCA diagnostics.
- **Recommended `boot-args` Stabilizers**: Added `-rmbnolinkwatch -rmbnopresdiag -rmbnodmubpoll -rmbsubmitscan` and `nvfbhotplugpoll=3`.

### 2. Dual-GPU Coexistence with NullMoth 3.1 RTX 5060
- **AMD 610M Marked `isLowPower = true`**: Patches `AMDRadeonX6000_AMDGraphicsAccelerator::populateAccelConfig` (`0x30804200 -> 0x30804600`, disable with `-rmbnoigpulowpower`) so macOS and Metal apps properly distinguish the low-power 610M iGPU from the high-power RTX 5060 dGPU.
- **RTX 5060 Marked `isRemovable = true`**: Patches `NVAccel::populateAccelConfig` (`0x30844300 -> 0x30846300`, disable with `-rmbnonvremovable`), enabling Finder's **"Prefer External GPU"** checkbox on any app's *Get Info* panel to offload Metal workloads (e.g., Chrome, Steam, games, video apps) to the 8 GB RTX 5060.
- **NullMoth 3.1 `nvcopy` BAR1 WC Acceleration**: Adapted the `NVDisplayPipe::performTransaction` 8-bit BGRA copy loop to a Write-Combining BAR1 `movnti` stub (`sysctl debug.rmb_nvcopy = 4`, disable with `-rmbnonvcopy`).
- **Automatic NullMoth Hotplug Arming**: Watches `NVRMNVDAFramebuffer` publication and automatically arms `debug.nvaccelfb`, `debug.nvrmfb_agdc_k5`, `debug.nvrmfb_agdc`, and `debug.nvaccel_iop` after boot (`-rmbnonvhotplug` disables).

---

## What Works

- **AMD Radeon 610M (`1002:164e`, Rev `0xd8`, Raphael `gfx1036`, 2 CU) Metal Acceleration**:
  - Boots into macOS 26.7.4 (`25G422`) desktop at native `2560 × 1600` (30-bit ARGB2101010) with Metal hardware acceleration (`102-RAPHAEL-008`, `2 GB` UMA VRAM recommended in BIOS).
- **DarkWake / Clamshell ~21 s Black Screen Fixed**:
  - `clamshell-sleep` block in `sleep.cpp` eliminates DarkWake / `setOutputPowerState(1)` black screens at boot.
- **NVIDIA RTX 5060 Laptop GPU (`10de:2d59`, `17aa:8036`) Co-Enabled**:
  - Both GPUs enumerate in Metal (`610M: lowPower=true`, `RTX 5060: lowPower=false, removable=true`); supports NVDEC video decode, per-app "Prefer External GPU", or global default Metal offloading to RTX 5060 via `defaults write -g GPUSelectionPolicy preferRemovable && defaults write com.apple.Metal deviceNameMatch "NVIDIA"`.
- **240 Hz Internal eDP + ProMotion (60–240 Hz VRR) via eDP DSC & MT7925 Native Wi-Fi / iPhone Personal Hotspot**:
  - `RembrandtGfx.kext` patches Apple's `AmdDalServices` (`setupDsc`, `createStream`, `sendDscEnable`) to allow DSC (`12 bpp`) on `SIGNAL_TYPE_EDP (0x80)` and boosts PMFW `DISPCLK/DPPCLK` up to `1200 MHz`;
  - Double-click **`Scripts/install-240hz-edid.command`** (or manually copy `Scripts/DisplayVendorID-e77/DisplayProductID-1659` into `/Library/Displays/Contents/Resources/Overrides/DisplayVendorID-e77/`) and reboot — this one-time post-install step unlocks `2560 × 1600 @ 60 / 120 / 165 / 240 Hz` and **ProMotion (60–240 Hz Adaptive-Sync VRR)** on the 610M iGPU (verified `240.05 Hz` hardware VSync via `CVDisplayLink`; pass `-rmbno240` to disable eDP DSC);
  - Synced `WTLWireless.kext` **v0.15.5** with the Tahoe `25G422` + `0x37/0x31/0x167` fix ([PR #15](https://github.com/watchthelight-labs/WTLWireless/pull/15)) for reliable iPhone Personal Hotspot and WPA2 connections.

---

## Known Issues & Recommendations

1. **610M UMA VRAM Exhaustion Under Heavy Desktop/Browser Load (`AMD ERROR! Failed to allocate`)**:
   - Even with 2 GB UMA VRAM allocated in BIOS, running `WindowServer` + Chrome (Skia/Dawn Metal) + Dynamic Wallpaper all on the 610M can exhaust VRAM and trigger a GFX hang / GPU Reset loop.
   - **Workaround**: In Finder, right-click **Google Chrome** (and other GPU-heavy apps) → **Get Info** → check **"Prefer External GPU"** so they render on the 8 GB RTX 5060 instead of the 2 GB 610M.
2. **Minimum Brightness Black Screen**: Setting internal panel brightness to minimum under iGPU still turns the backlight completely off.
3. **Sleep / Wake**: Still experimental; current `config.plist` passes `-rmbnousb4sleep -rmbnohalt -rmbnomode2 -rmbnosleep -rmbnodispsleep` to bypass S3/display sleep paths.

---

## Current Test EFI Configuration Summary

- **`boot-args`**:
  ```text
  -v debug=0x100 keepsyms=1 nvfb=1 nvaccel=1 nvfbheads=4 nvfbhotplugpoll=3 -nvkmsnosmooth amfi_get_out_of_my_way=0x1 amfi=0x80 ipc_control_port_options=0 gfxrst=4 -vi2c-force-polling mtkfe=native mtknativeif=1 revpatch=sbvmm nmxaudio=2 ps2kbdonly=1 ps2rst=0 -lilubetaall -rmbnousb4sleep -rmbnohalt -rmbnomode2 -rmbnosleep -rmbnodispsleep -rmbnolinkwatch -rmbnopresdiag -rmbnodmubpoll -rmbsubmitscan
  ```
- **`Booter > Quirks > ResizeAppleGpuBars`**: `10`
- **Recommended Deployment**: Test this branch on an **external USB drive (`OC_USB`)** first — keep your internal SSD's stable `main` (RTX 5060 dGPU-only) EFI untouched.
- **Source Code**: [`Yangcheng811/raphael-610m-gfx`](https://github.com/Yangcheng811/raphael-610m-gfx) (`RembrandtGfx` source).

---

## Credits

- Upstream iGPU bring-up architecture: [caoshiyuan0211-blip / winmax2-2022-6800u-hackintosh](https://github.com/caoshiyuan0211-blip/winmax2-2022-6800u-hackintosh) (`RembrandtGfx`)
- Full platform credits & component licenses: see `LICENSES/` and [`main` README](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/blob/main/README.md).
