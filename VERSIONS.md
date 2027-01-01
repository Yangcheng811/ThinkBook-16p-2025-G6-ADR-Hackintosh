# 版本列表与更新日志 / Version History & Changelogs

本页归档 **ThinkBook 16p 2025 (G6 ADR · 21U0) Hackintosh** 全部正式版与历史版本的详细更新日志、精确更新时间、下载链接与 **EFI 目录树 SHA-256 校验值**。

- GitHub [Releases 页面](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases) 仅保留各分支**最新正式版**（`v1.2.11` / `v1.2.3-igpu`）以保持整洁。
- 其余所有历史版本均完整保留为 Git Tag，可直接通过本页链接下载，并由 **ThinkBook 16p G6 Toolbox** 自动读取本页加载完整历史版本列表、更新日志与严格 SHA-256 校验。

> All historical versions are archived below with detailed bilingual changelogs, exact timestamps (`+08:00`), direct archive links, and deterministic **EFI Tree SHA-256** checksums. Only the latest stable release per branch is kept on [GitHub Releases](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases). **ThinkBook 16p G6 Toolbox** reads this file directly to display every version's changelog and verify historical downloads.

---

## 独显直连分支（`main` — RTX 5060 Discrete Direct）

### `v1.2.11`
<!-- tb-efi: tag=v1.2.11 channel=discrete prerelease=false deprecated=false published=2027-01-01T10:26:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/download/v1.2.11/ThinkBook-16p-2025-G6-ADR-Hackintosh-v1.2.11-EFI.zip efi_sha256=44c4f1beeffb173ec7d71370791b8982936ebe00e7a4d6c63ddcee9850b64fc4 -->
- **更新时间 / Published**: `2027-01-01 10:26 +08:00` · **最新正式版 / Latest**
- **下载 / Download**: [GitHub Release (`v1.2.11`)](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.11) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.11)
- **EFI Tree SHA-256**: `44c4f1beeffb173ec7d71370791b8982936ebe00e7a4d6c63ddcee9850b64fc4`

**中文更新日志**：
- **重大突破：升级 `EFI/OC/ACPI/SSDT-ALIBFix.aml` 至 Rev 3（120 B，源码见 `Scripts/SSDT-ALIBFix/`，SHA-256 `e2dbe42a...168a`）— 彻底根治 Ryzen 9 8945HX 95–99°C 待机发热与开机狂转**：
  - 查明旧版 Rev 2 对 macOS 一刀切 `Return (0)` 连带拦截了 **AMD DPTCi 温控/功耗墙通道 `\_SB.ALIB(0x0C)`**，导致联想原厂 `DYTC` 电池节能（`70°C / 45 W`）与 Custom Mode 全部无法到达 AMD SMU；
  - Rev 3 在 macOS 下**仅精准放行 `Arg0 == 0x0C`** 转调 BIOS 原厂 `\_SB.XLIB(0x0C, Arg1)`（自带 BIOS 互斥锁 `\_SB.AM00`、零 PCIe/dGPU 副作用），其余功能码继续拦截，Windows 仍全放行（S0ix 零回归）；实机冷启验收即降近 `20°C`（`95–99°C → 79°C`，双风扇 `2600 RPM` 静音）。
- **升级 `EFI/OC/Kexts/ThinkBookVPC.kext` 至 [`v1.7.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.3.0)（SHA-256 `e573f4a8...1671`）+ 配套 [`ThinkBook 16p G6 Toolbox v3.3.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.3.0)**：
  - 新增官方 BIOS `ALIB(0x0C)` DPTCi + `GZFD.WMAE` **CPU 温度墙（`70–100°C`）与功耗墙（`SPL 25–90/125 W` / `sPPT` / `fPPT`）控制**（零裸 SMN/PCI 写入），新增双标签「散热与温控中心」与 `tbctl power-limit` CLI；
  - 调优 8945HX 专属 6 点温和静音风扇曲线 + 开机登录即时接管，保留一键全速 `5500 RPM` 与 RTX 5060 纯用户态遥测。
- **清爽引导界面优化**：开启 `Misc → Boot → HideAuxiliary = True`，平时开机仅居中显示主系统图标（不遮挡浅色/橘雪莉等主题立绘），需要进入 **BIOS（Firmware Settings）/ Reset NVRAM / Recovery** 时在 OpenCore 界面按一下 **空格键（Space）** 即可一键展开。

**English Changelog**:
- **Major Thermal Breakthrough: Upgraded `EFI/OC/ACPI/SSDT-ALIBFix.aml` to Rev 3 (120 B, source in `Scripts/SSDT-ALIBFix/`, SHA-256 `e2dbe42a...168a`) — Tames Ryzen 9 8945HX 95–99°C Idle/Boot Spikes**:
  - Root-caused 8945HX thermal spikes to Rev 2's blanket `Return (0)` under Darwin blocking **AMD DPTCi (`\_SB.ALIB(0x0C)`)**, which prevented Lenovo's stock `DYTC` Battery Saving (`70°C / 45 W`) and Custom Mode limits from reaching the AMD SMU;
  - Rev 3 passes through **only `Arg0 == 0x0C`** to `\_SB.XLIB(0x0C, Arg1)` on Darwin (guarded by BIOS mutex `\_SB.AM00`, zero PCIe/dGPU side effects), keeps all other codes blocked, and preserves full pass-through on Windows (S0ix intact); hardware-verified ~20°C drop on boot (`95–99°C → 79°C` at `2600 RPM`).
- **Upgraded `EFI/OC/Kexts/ThinkBookVPC.kext` to [`v1.7.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.3.0) (SHA-256 `e573f4a8...1671`) + Bundled [`ThinkBook 16p G6 Toolbox v3.3.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.3.0)**:
  - Adds official BIOS `ALIB(0x0C)` / `GZFD.WMAE` **CPU temp wall (`70–100°C`) & power limits (`SPL / sPPT / fPPT`)** with zero bare SMN/PCI poking, dual-tab Thermal Control UI, `tbctl power-limit` CLI, and an 8945HX-tuned 6-point quiet fan curve with instant login takeover.
- **Cleaner OpenCore Boot Picker**: Enabled `Misc → Boot → HideAuxiliary = True` so auxiliary tools stay tucked away by default (keeping custom themes clean); press **Space** in the OpenCore picker anytime to reveal **Firmware Settings (BIOS) / Reset NVRAM / Recovery**.

### `v1.2.10`
<!-- tb-efi: tag=v1.2.10 channel=discrete prerelease=false deprecated=false published=2027-01-01T09:56:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.10.zip efi_sha256=ab41be610af1e4e02ea2fcd52d914445e5137bcc0f5ba26a3103d4c60a96dce0 -->
- **更新时间 / Published**: `2027-01-01 09:56 +08:00`
- **下载 / Download**: [v1.2.10.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.10.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.10)
- **EFI Tree SHA-256**: `ab41be610af1e4e02ea2fcd52d914445e5137bcc0f5ba26a3103d4c60a96dce0`

**中文更新日志**：
- **升级 `ThinkBookVPC.kext` 至 [`v1.6.1`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.1)（SHA-256 `daedc4f4...d921`）+ 配套 [`ThinkBook 16p G6 Toolbox v3.2.1`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.1)**：
  - **「一键全速」真拉满 `5500 RPM`**：开启全速时同步向 `WMAE 0x04030001`/`0x04030002` 写入固件 `WQAB maxRPM` 并挂 `2–15 s` 内核看门狗租约，彻底解决 `21U0` 智能散热模式下单独写 `EC0.FNST=1` 不提速的问题（实机验收满转）；
  - **8945HX 过温保护升级**：CPU 应急线上调至 `100°C`（回落 `93°C`；GPU `87°C`/`80°C`），触发时改为自动拉满 `maxRPM` 强力降温且禁止 `< 80%` 低速锁定（超时/崩溃/休眠仍严格写 `0` 交还 EC）。
- **OpenCore 启动菜单新增「进入 BIOS / UEFI 固件设置」入口（`FirmwareSettingsEntry.efi`，SHA-256 `93cd9a01...61f9`）**：
  - 采用与现有 OpenCore 1.0.9 (`ebea824`) 100% 同批次构建，`HideAuxiliary=False` 主界面直接与 `Reset NVRAM` 并排显示，`GoldenGate` 与橘雪莉主题均原生自带图标，免猛按 `F2` 一键进 BIOS（实机验收通过）。
- **热重启触控板与全端口 USB 稳定性全面加固**：
  - **新增 `SSDT-TPDD-Fix.aml`（源码见 `Scripts/SSDT-TPDD-Fix/`，SHA-256 `e89ec835...fa5d`）**：纯 Darwin 零 DSDT Rename 兜底，正常启动完全休眠，仅当连续热重启 BIOS 漏探触控板（`\TPTY == 0`）时自动调用 `\_SB.I2CA.RSET()` + `_PS0()` 并拉起 `SYNA2BA6`；
  - **升级 `ParadePortReset.efi` 至 v1.2（源码见 `Scripts/ParadePortReset/`，SHA-256 `461bfd16...d6c7`）**：断电拉长至 `500 ms`，断电后仅复电 HS (`1DA0:55A1`) 留 SS (`1DA0:5511`) 交 OS 接管以根除 `SS→HS` 竞态，新增条件式 Port 2 SS 保护（USB 2.0 接收器 0 干预，严格禁碰 Port 5 蓝牙）；
  - **升级 `UTBMap.kext` 至 v1.2（`Info.plist` SHA-256 `b934f863...4176`）**：修正 `XHC1` `HS01`/`SS01` 接口类型 `9 → 3`（对齐 DSDT `_UPC = 0x03`）。

**English Changelog**:
- **Upgraded `ThinkBookVPC.kext` to [`v1.6.1`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.1) (SHA-256 `daedc4f4...d921`) + Bundled [`ThinkBook 16p G6 Toolbox v3.2.1`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.1)**:
  - **True `5500 RPM` One-Click FullSpeed**: Explicitly drives both fans to `WQAB maxRPM` under the `2–15 s` kernel watchdog lease so FullSpeed works immediately in Intelligent Cooling mode;
  - **8945HX-Tuned Overheat Protection**: Raises CPU emergency threshold to `100°C` (clear `93°C`; GPU `87°C`/`80°C`) and boosts to `maxRPM` instead of handing back to a slower EC curve (watchdog timeout/crash/sleep still return `0` to EC).
- **Added OpenCore "UEFI Firmware Settings" (Reboot to BIOS) Boot Entry (`FirmwareSettingsEntry.efi`, SHA-256 `93cd9a01...61f9`)**:
  - Exact same-build OpenCore 1.0.9 (`ebea824`) driver displayed directly in the main picker alongside `Reset NVRAM`, with native icons in both `GoldenGate` and Tachibana Sherry themes (hardware-verified).
- **Warm-Reboot Touchpad & USB Reliability Hardening**:
  - **Added `SSDT-TPDD-Fix.aml` (`Scripts/SSDT-TPDD-Fix/`, SHA-256 `e89ec835...fa5d`)**: Pure-Darwin, zero-rename fallback that stays dormant on normal boots and automatically resets `\_SB.I2CA` + restores `SYNA2BA6` when warm-reboot BIOS POST writes `\TPTY == 0`;
  - **Upgraded `ParadePortReset.efi` to v1.2 (`Scripts/ParadePortReset/`, SHA-256 `461bfd16...d6c7`)**: Extends VBUS off-hold to `500 ms`, re-powers HS (`1DA0:55A1`) only while leaving SS (`1DA0:5511`) to the OS to eliminate `SS→HS` races, adds conditional Port 2 SS protection (zero intervention on USB 2.0 receivers; Port 5 BT untouched);
  - **Upgraded `UTBMap.kext` to v1.2 (`Info.plist` SHA-256 `b934f863...4176`)**: Fixes `XHC1` `HS01`/`SS01` `UsbConnector` `9 → 3` to match DSDT `_UPC = 0x03`.

### `v1.2.9`
<!-- tb-efi: tag=v1.2.9 channel=discrete prerelease=false deprecated=false published=2027-01-01T09:12:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.9.zip efi_sha256=a021b940c62fe59d8cf9745baed81586630858c458b5dc1a8186c0f9fee3b6ee -->
- **更新时间 / Published**: `2027-01-01 09:12 +08:00`
- **下载 / Download**: [v1.2.9.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.9.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.9)
- **EFI Tree SHA-256**: `a021b940c62fe59d8cf9745baed81586630858c458b5dc1a8186c0f9fee3b6ee`

**中文更新日志**：
- **升级 `EFI/OC/Kexts/ThinkBookVPC.kext` 至 [`v1.6.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.0)（SHA-256 `3419f3bf...835b`，100% 洁净室实现，`config.plist` 零改动）— 原生双风扇硬件可控与四重内核安全看门狗**：
  - 仅通过 BIOS 官方 ACPI WMI 方法 `GZFD.WMAE`（固件自持 `EC0.LFCM` 锁，绝不直写 EC 端口），加载时只读解析 `_WDG`、`WQAB` 合法区间（实机 `21U0` 为 **`1500–5500 RPM`**）与 `WQA9` 读写位；完整保持 `ECSource = "acpi"` 严格只读契约，并修复早启动 `EC0` 竞态且为过温守卫增加 `WMAE` 温度只读双保险；
  - 内置四重硬件保护：强制 `2–15 s` `IOTimerEventSource` 租约看门狗超时自动写 `0` 交还 EC、客户端崩溃/`kill -9` 1 秒内瞬时归还 EC、`IOPM` 休眠/关机同步归还 EC、过温底线（`CPUT ≥ 95°C` / `GPUT ≥ 87°C`）自动写 `0` 交还 EC；
  - 实机冷启验收通过：`ECSource = "acpi"`、`1500–5500 RPM` 精准追踪（`2600 → 3200 → 3500 RPM`）、5 s 定时租约与 `kill -9` 看门狗均 100% 秒归还 EC。
- **同步配套发布 [`ThinkBook 16p G6 Toolbox v3.2.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.0)**（DMG SHA-256 `4411d482...25cb`）：
  - 新增**双风扇自定义温控曲线与一键全速窗口**（EC 自动 / 一键全速 / 自定义多点曲线 + 静音/均衡/狂暴预设 + `3.5°C` 防抖滞回 + `tbctl fan` CLI）；
  - 新增**纯用户态 RTX 5060 实时遥测**（基于 NVIDIA MIT `open-gpu-kernel-modules` `RM_USER_SHARED_DATA 0x00DE`，实时展示核心/显存温度、功耗/上限、频率、P-State、利用率与 VRAM，`tbctl gpu`）；
  - 完整保留内置 `OpenCanopy Theme Studio v1.0.1` 与 `v1.2.8` 全部双向热重启 USB/蓝牙双保险与 35.84 MB/s 隔空投送特性。

**English Changelog**:
- **Upgraded `EFI/OC/Kexts/ThinkBookVPC.kext` to [`v1.6.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.0) (SHA-256 `3419f3bf...835b`, 100% clean-room, zero `config.plist` changes) — Official WMI Dual-Fan Control & 4-Layer Kernel Watchdog**:
  - Uses only Lenovo BIOS official ACPI WMI `GZFD.WMAE` (firmware-managed `EC0.LFCM` lock, zero direct EC I/O port writes) with read-only `_WDG`/`WQAB` (`1500–5500 RPM` on `21U0`) and `WQA9` discovery; preserves strictly read-only `ECSource = "acpi"`, fixes the early-boot `EC0` race, and adds read-only `WMAE` temperature fallback for the overheat guard;
  - 4-layer fail-safe: mandatory `2–15 s` `IOTimerEventSource` lease watchdog auto-returns to EC (`0`) on timeout, `<1 s` `clientClose()` return on crash / `kill -9`, synchronous `IOPM` sleep/shutdown return, and overheat floor (`CPUT >= 95°C` / `GPUT >= 87°C`);
  - Hardware-verified on `21U0`: `ECSource = "acpi"`, exact `2600 → 3200 → 3500 RPM` tracking, 5 s lease expiry and `<1 s` `kill -9` handback all verified.
- **Bundled Companion [`ThinkBook 16p G6 Toolbox v3.2.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.0)** (DMG SHA-256 `4411d482...25cb`):
  - Adds **Custom Dual-Fan Curve & FullSpeed UI** (EC Auto / FullSpeed / multi-point custom curves, Quiet/Balanced/Aggressive presets, `3.5°C` hysteresis, `tbctl fan` CLI);
  - Adds **pure user-space RTX 5060 live telemetry** via MIT NVIDIA `RM_USER_SHARED_DATA (0x00DE)` (core/memory temps, power draw/limit, clocks, P-State, utilization, VRAM, `tbctl gpu`);
  - Preserves embedded `OpenCanopy Theme Studio v1.0.1` and all `v1.2.8` bidirectional warm-reboot USB/BT fixes & 35.84 MB/s AirDrop TX.

### `v1.2.8`
<!-- tb-efi: tag=v1.2.8 channel=discrete prerelease=false deprecated=false published=2026-12-28T21:35:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.8.zip efi_sha256=df0d1c4145a7500972e7f749b7044dfe959463802185df4dceb49bf68c42fe24 -->
- **更新时间 / Published**: `2026-12-28 21:35 +08:00`
- **下载 / Download**: [v1.2.8.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.8.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.8)
- **EFI Tree SHA-256**: `df0d1c4145a7500972e7f749b7044dfe959463802185df4dceb49bf68c42fe24`

**中文更新日志**：
- **新增 OpenCore 预引导驱动 `ParadePortReset.efi` v1.1（源码见 `Scripts/ParadePortReset/`，SHA-256 `885669a0...ea0f`）— 彻底根治双系统双向热重启外接 USB 掉盘（`SET_ADDRESS_FAILURE`）**：
  - 精确定位原因为 Parade 双半体 Hub（`1DA0:5511` SS / `1DA0:55A1` HS）共用下游外部 Port 1，Windows 走 SS、macOS 走 HS，热重启不断电跨速率硬切导致 U 盘卡死在 `Address Device` 超时；
  - `ParadePortReset.efi` 排在 `MtkBtReset.efi` 前运行，通过 `XHC1` (`1022:15B7`) 同步对 SS + HS 双半体的 Port 1 执行 300 ms 硬件级独立 VBUS 断电再上电（自动跳过从 `XHC1` U 盘启动 OpenCore，绝不触碰同 Hub Port 2 接收器与 Port 5 蓝牙，纯易失日志零闪存写入）；
  - 双向热重启（`macOS ↔ Windows`）实机验收：原故障口 `80210000` 从 `8/8/8` 寻址失败归零至 **`Connect=1, AddressFailure=0, EnumerationFailure=0`**，双系统均秒识别挂载，同 Hub 接收器与蓝牙全程 `1/0/0/0`。
- **蓝牙双向热重启防掉线双保险（`MtkBtReset.efi` v1.1 + `WTLWirelessBt` `05d61fc`）**：
  - **第一重保险 — 升级 `MtkBtReset.efi` 至 v1.1（源码见 `Scripts/MtkBtReset/`，SHA-256 `83739108...80d3`）**：针对 OpenCore `OcLoadDrivers` 先于 `OcConnectDrivers` 导致 BIOS 懒枚举漏检 `0489:E111`（`notfound usb_handles=3`）的问题，未命中时主动对 `XHC1` 调用 `gBS->ConnectController(..., Recursive=TRUE)` 强制递归枚举并重试，实机 100% 捕获 Windows 残留态并 0 ms 复位；
  - **第二重保险 — 升级 `WTLWirelessBt.kext`（[`Yangcheng811/WTLWireless@05d61fc`](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop)，SHA-256 `3913ae22...7586`）**：新增内核级脏 RAM 检测（发现 `PATCH_DONE` 或无 WMT 事件时立即先发 MT7925 CONNV3 软复位再全量重刷 3 个 section）+ 激活后强制 `HCI_Read_Local_Version_Information (0x1001)` 真实探活，彻底杜绝混合固件死锁后误报 `ready`，32 项新 UBSan 单测全绿，`WTLWireless` / `WTLWirelessNative` 保持与 `v1.2.7` 逐字节一致。
- 完整保留 `v1.2.7.1` 全部特性（冷启 16 s 双向隔空投送秒发现、35.84 MB/s AirDrop TX、`-mtkbtaltmac`、`SetApfsTrimTimeout = 0` 开机提速 22 s），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5.2`**。

**English Changelog**:
- **Added OpenCore Pre-Boot Driver `ParadePortReset.efi` v1.1 (`Scripts/ParadePortReset/`, SHA-256 `885669a0...ea0f`) — Eliminates Bidirectional Warm-Reboot USB `SET_ADDRESS_FAILURE`**:
  - Root-caused external USB drive lockups on Parade dual-half Hub (`1DA0:5511` SS / `1DA0:55A1` HS) shared Port 1 to SS ↔ HS speed switching without VBUS power-cycle across Windows ↔ macOS warm reboots;
  - Runs ahead of `MtkBtReset.efi`, performing a synchronized 300 ms per-port VBUS power-cycle on Port 1 across both SS and HS halves (auto-skips if booting OpenCore from `XHC1`, never touches Port 2 receiver or Port 5 BT, zero flash writes);
  - Bidirectional warm-reboot verified: Port 1 (`80210000`) drops from `8/8/8` address failures to **`Connect=1, AddressFailure=0, EnumerationFailure=0`** on both OSes with zero impact to receiver/BT.
- **Dual-Guard Warm-Reboot Bluetooth Hardening (`MtkBtReset.efi` v1.1 + `WTLWirelessBt` `05d61fc`)**:
  - **Guard 1 — `MtkBtReset.efi` v1.1 (`Scripts/MtkBtReset/`, SHA-256 `83739108...80d3`)**: Actively invokes `gBS->ConnectController(Xhc1, ..., Recursive=TRUE)` with bounded retries when BIOS lazy enumeration hides `0489:E111` at driver entry, catching Windows residual state with 0 ms reset;
  - **Guard 2 — `WTLWirelessBt.kext` ([`Yangcheng811/WTLWireless@05d61fc`](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop), SHA-256 `3913ae22...7586`)**: Adds kernel-level dirty-RAM CONNV3 pre-reset (cleanly reflashing all 3 sections if residual firmware is detected) plus mandatory post-`FUNC_CTRL` `HCI 0x1001` liveness verification (32 new UBSan tests passing; `WTLWireless` / `WTLWirelessNative` byte-identical to `v1.2.7`).
- Preserves all `v1.2.7.1` features (16 s cold-boot AirDrop discovery, 35.84 MB/s AirDrop TX, `-mtkbtaltmac`, `SetApfsTrimTimeout = 0`) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5.2`**.

### `v1.2.7.1`
<!-- tb-efi: tag=v1.2.7.1 channel=discrete prerelease=false deprecated=false published=2026-12-26T16:18:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.7.1.zip efi_sha256=d74cbd207d0f8150bcd96048c14c6fa41473035502f20505c6579c4a7a347372 -->
- **更新时间 / Published**: `2026-12-26 16:18 +08:00`
- **下载 / Download**: [v1.2.7.1.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.7.1.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.7.1)
- **EFI Tree SHA-256**: `d74cbd207d0f8150bcd96048c14c6fa41473035502f20505c6579c4a7a347372`

**中文更新日志**：
- **升级 `BTLEAdvFixup.kext` v0.9.13（[`Yangcheng811/ForbiddenItlwm@39c2597`](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv)）— 彻底根治「开机 15 分钟内 iPhone 隔空投送搜不到 Mac」与 RPA 轮换 `STATUS 712`**：
  - **根因彻底清除**：ThinkBook 16p 内置 AzureWave 集成摄像头（`13D3:54BF`，`bDeviceClass = 0xEF`）与 MediaTek 蓝牙共享 VID `0x13D3`，开机 0.83 秒摄像头 UVC 控制请求曾误匹配 `isMediaTekBluetooth()` 并冲空 `hciState` 中真实 RPA，导致广播地址与 `NearbyInfo AuthTag` 失配（需死等 15 分钟轮换才可见）。现新增 **`hasBluetoothInterfaceSignature()`** 严格校验 USB Bluetooth HCI 接口三元组 `E0 01 01`，彻底排除摄像头误匹配；
  - **BT Core Spec 规范扫描保护**：发送 `0x2005`（`LE_Set_Random_Address`）前后自动暂停/恢复活跃 LE 扫描，同步根除 15 分钟 RPA 轮换时的 `STATUS 712`；
  - **冷重启实机验收**（macOS 26.7.5 `25G450`）：开机 **16 秒**在「仅限联系人」下即收到 `NeedsCLink` 并一次精确命中 `selfAuthTag`（无需等待、无需手动切换访达），`BTLEAdvFallbackAddresses` 归零；开机 3 分钟内双向实测 **`1.62 GB`**（`714 MB RX + 907 MB TX`）零错零丢包，完整保住 `35.84 MB/s` AirDrop TX 与 `-mtkbtaltmac`。
- **启动提速 ~22 秒**：将 `config.plist` 中 `Kernel -> Quirks -> SetApfsTrimTimeout` 由 `-1` 调整为 **`0`**，跳过开机阶段 APFS `spaceman_scan_free_blocks` 固定阻塞进度条的 ~22.5 秒耗时（不影响系统运行期正常 TRIM，显著缩短无 `-v` 启动等待感）。
- 完整保留 `v1.2.7` 全部特性（AirDrop TX 45× 提速至 35.84 MB/s、`-mtkbtaltmac` 双系统蓝牙 MAC 隔离、`MtkBtReset.efi` 双向热重启根治、26.7.5+ 泛化 ABI 与 5 GHz WPA3 热点），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5.1`**（原生 `URLSession` 下载管线防断流卡死 + 实时进度条与取消按钮）。

**English Changelog**:
- **Updated `BTLEAdvFixup.kext` v0.9.13 ([`Yangcheng811/ForbiddenItlwm@39c2597`](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv)) — Eliminates Cold-Boot iPhone AirDrop Discovery Failures & 15-Min RPA Rotation `STATUS 712`**:
  - **Root Cause Fixed**: The built-in AzureWave webcam (`13D3:54BF`, `bDeviceClass = 0xEF`) shares VID `0x13D3` with MediaTek Bluetooth; UVC requests 0.83 s after boot previously false-matched `isMediaTekBluetooth()` and wiped real RPAs in `hciState`, breaking `NearbyInfo AuthTag` verification until the 15-minute RPA rotation. Added **`hasBluetoothInterfaceSignature()`** strictly verifying the USB Bluetooth HCI triplet `E0 01 01`;
  - **Spec-Compliant LE Scan Pause**: Pauses/resumes active LE scanning around `0x2005` (`LE_Set_Random_Address`) per BT Core Spec Vol 4 Part E §7.8.4, eliminating `STATUS 712` on 15-minute RPA rotation;
  - **Cold-Boot Verified** (macOS 26.7.5 `25G450`): iPhone matches `selfAuthTag` in **16 s** from cold boot under Contacts Only (`BTLEAdvFallbackAddresses = 0`, zero Finder toggling), with **`1.62 GB`** bidirectional AirDrop (`714 MB RX + 907 MB TX`) verified at zero errors/drops.
- **~22 s Faster Boot**: Changed `Kernel -> Quirks -> SetApfsTrimTimeout` from `-1` to **`0`**, removing the ~22.5 s boot-time APFS `spaceman_scan_free_blocks` progress-bar stall (runtime TRIM remains unaffected).
- Includes all `v1.2.7` features (45× 35.84 MB/s AirDrop TX, `-mtkbtaltmac`, `MtkBtReset.efi`, 26.7.5+ ABI, 5 GHz WPA3 hotspot) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5.1`** (native `URLSession` downloader with stall watchdog, live progress bar & cancel button).

### `v1.2.7`
<!-- tb-efi: tag=v1.2.7 channel=discrete prerelease=false deprecated=false published=2026-12-26T14:16:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.7.zip efi_sha256=cbe8c04e74ac2bae5e891ee630eea4b2b6f4c450b4d2b7392565881eb5e853a4 -->
- **更新时间 / Published**: `2026-12-26 14:16 +08:00`
- **下载 / Download**: [v1.2.7.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.7.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.7)
- **EFI Tree SHA-256**: `cbe8c04e74ac2bae5e891ee630eea4b2b6f4c450b4d2b7392565881eb5e853a4`

**中文更新日志**：
- **重大里程碑：升级 `WTLWireless.kext`（`tahoe-awdl-airdrop@97eeadb`）— Mac → iPhone 隔空投送（AirDrop TX）45× 提速，冲刺白苹果原生速度**：
  - **实机量化飞跃**：在 macOS 26.7.5 (`25G450`) 连接 ch 40 / 80 MHz Wi-Fi 异信道共存下，`Mac → iPhone` 持续发送吞吐从 **`~0.8 MB/s`（OFDM 36 Mbps / 20 MHz 1×1）飙升至 `35.84 MB/s`**（`sharingd` 原生遥测 `347.65 MB / 9.699 s`，**45× 提速**），**243,276 个 QUIC 包 `0 丢包 / 0 重传 / 0 乱序`**，`bw80 = 99.8%`、`MtkAwdlBa tx st=2 win=64`、`MtkW6TxLostFree = 0`、`roc 1677/1677 fail 0`；
  - **五大底层核心突破**：
    1. **VHT 80 MHz 2×2 MCS 9 LWTBL 解锁**：复用在线 `en0` 回落阶梯写入 `DW6/DW9/DW10..13` 并加防回退校验，真正跑满 80 MHz 2×2；
    2. **`MtkAwdlBurstDetector` 动态突发调度**：空闲发现路径 100% 保持原基线，大文件传输期切入 1500 ms 连续 ROC + 2 级 `tierCap (384→64→0)` + 零在途归位 `en0` + 大流量期关闭 `UNI_SNIFFER`；
    3. **离信道零丢包隔离**：`en0` 离信道 ROC 期间执行干净 `MTK_TX_STALL` + `TX_LOST_TICKS = 2500` + `txIsAwdl`/`awdlTxInFlight` 隔离追踪，彻底清零 `MtkW6TxLostFree`；
    4. **严格 FIFO 批量提交与队列扩容**：新增 `opAwdlTxDataBatch()`（128 包批量跨门 + 64 包批量 `drainRxData()` + 延迟 `txKick()`）并扩容 Skywalk 发送队列/缓冲；
    5. **修复 `DELBA` 永久锁死 TX BA Bug**：仅对建链 3 s 内快速拒绝计数，正常传输间隙的 `DELBA` 自动重置，确保后续大文件持续协商 64 帧 A-MPDU。
  - **全量零回归验证**：`iPhone → Mac` 连续 2/2 次现代 QUIC HTTP/3 自动接收通过（~1.4 s）、`-mtkbtaltmac`、`BTLEAdvFixup` 与 `en0` Wi-Fi 全部正常，**`config.plist` 零改动**。
- 完整保留 `v1.2.6.1` 全部特性（`-mtkbtaltmac` 双系统蓝牙 MAC 隔离、`MtkBtReset.efi` 双向热重启蓝牙根治、26.7.5+ Darwin 25 泛化 ABI、原生 WPA3-SAE 5 GHz 热点），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5`**。

**English Changelog**:
- **Major Milestone: Updated `WTLWireless.kext` (`tahoe-awdl-airdrop@97eeadb`) — 45× Mac → iPhone AirDrop TX Throughput Boost to Near-Native Speed**:
  - **Hardware Benchmark**: On macOS 26.7.5 (`25G450`) with off-channel `en0` Wi-Fi coexistence (ch 40 / 80 MHz), sustained `Mac → iPhone` AirDrop TX jumped from **`~0.8 MB/s` (OFDM 36 Mbps / 20 MHz 1×1) to `35.84 MB/s`** (`sharingd` telemetry: `347.65 MB / 9.699 s`, **45× speedup**), with **243,276 QUIC packets experiencing `0 lost / 0 retransmitted / 0 out-of-order`**, `bw80 = 99.8%`, `MtkAwdlBa tx st=2 win=64`, `MtkW6TxLostFree = 0`, and `roc 1677/1677 fail 0`;
  - **Five Core Driver Improvements**:
    1. **VHT 80 MHz 2×2 MCS 9 LWTBL Unlock**: Programs `DW6/DW9/DW10..13` using the active `en0` fallback ladder with anti-regression validation;
    2. **`MtkAwdlBurstDetector` Scheduler**: Keeps idle discovery untouched while switching active transfers to 1500 ms continuous ROC + 2-tier `tierCap (384→64→0)` + zero-in-flight `en0` return + disabling `UNI_SNIFFER` during bulk TX;
    3. **Clean Off-Channel Isolation**: Clean `MTK_TX_STALL` on `en0` during off-channel ROC + `TX_LOST_TICKS = 2500` + `txIsAwdl`/`awdlTxInFlight` accounting, eliminating `MtkW6TxLostFree`;
    4. **Strict FIFO Batching & Queue Scaling**: Added `opAwdlTxDataBatch()` (128-packet cross-gate TX batching + 64-packet `drainRxData()` + deferred `txKick()`) and expanded Skywalk queues/buffers;
    5. **Fixed Permanent TX BA Lockout on `DELBA`**: Counts only rapid rejections within 3 s of setup so normal inter-transfer `DELBA` resets cleanly and re-negotiates 64-frame A-MPDU.
  - **Zero Regressions**: Verified `iPhone → Mac` 2/2 modern QUIC HTTP/3 receives, `-mtkbtaltmac`, `BTLEAdvFixup`, and `en0` Wi-Fi; **no `config.plist` changes required**.
- Includes all `v1.2.6.1` features (`-mtkbtaltmac` dual-boot BT MAC isolation, `MtkBtReset.efi`, 26.7.5+ Darwin 25 ABI, native WPA3-SAE 5 GHz hotspot) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5`**.

### `v1.2.6.1`
<!-- tb-efi: tag=v1.2.6.1 channel=discrete prerelease=false deprecated=false published=2026-12-26T02:18:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.6.1.zip efi_sha256=c0562b974aa9312ff280a488446ea124d65d2fcac165dda772e7929cfbeb718b -->
- **更新时间 / Published**: `2026-12-26 02:18 +08:00`
- **下载 / Download**: [v1.2.6.1.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.6.1.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.6.1)
- **EFI Tree SHA-256**: `c0562b974aa9312ff280a488446ea124d65d2fcac165dda772e7929cfbeb718b`

**中文更新日志**：
- **升级 `WTLWireless.kext`（`tahoe-awdl-airdrop@08a7f78`）— 新增纯 RAM 独立蓝牙 MAC 偏移（`-mtkbtaltmac`），与 `MtkBtReset.efi` 联动彻底根治双系统 AirPods / 蓝牙密钥互踢**：
  - **问题根治**：登录 iCloud 的 AirPods 每次跨 macOS 重启连接时，Apple `cloudpaird` MagicPairing 会主动轮换经典蓝牙 `LinkKey`，导致双系统共用同一蓝牙 MAC 时 Windows 端必掉配对。现 `WTLWirelessBt` 在 `WMT FUNC_CTRL 1` 之后通过 MediaTek 标准纯内存命令 **Vendor HCI `0xFC1A`** 将 macOS 蓝牙 MAC 尾字节 `+1`（如 `...:50` → `...:51`，穿透 `bluetoothd` 的 `HCI_Reset`、**绝不写 eFuse/OTP**）；
  - **完美双系统闭环**：配合 `v1.2.6` 新增的 `MtkBtReset.efi`，重启进 Windows 时硬件自动复位恢复原厂 MAC `...:50`，进 macOS 时自动使用 `...:51`——AirPods 4 及所有蓝牙键鼠把 Windows 与 macOS 视为两台独立主机，**连续双向热重启双方均免重配秒连出声，永久互不干扰**；
  - **配置说明**：`config.plist` 默认启用 `-mtkbtaltmac`（另支持 `mtkbtaltmac=<1..255>` 指定偏移；无需双系统隔离时移除该参数或设 `mtkbtaltmac=0` 即可一键还原原厂 MAC）；首次升级后，macOS 下原有非 iCloud 蓝牙外设重配一次即可（AirPods 会通过 iCloud 自动直连）。
- 完整保留 `v1.2.6` 全部特性（`MtkBtReset.efi` 双向热重启蓝牙根治、AWDL 组播加固、26.7.5+ Darwin 25 泛化 ABI、原生 WPA3-SAE 5 GHz 热点、冷启动 AWDL/BLE 修复），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5`**。

**English Changelog**:
- **Updated `WTLWireless.kext` (`tahoe-awdl-airdrop@08a7f78`) — Pure-RAM Bluetooth `BD_ADDR` Offset (`-mtkbtaltmac`), Eliminating Dual-Boot AirPods & Bluetooth Pairing Collisions Alongside `MtkBtReset.efi`**:
  - **Root Cause Solved**: Across macOS reboots, Apple's `cloudpaird` MagicPairing rotates Classic Bluetooth `LinkKey`s for iCloud AirPods, breaking Windows pairing whenever both OSes share the same Bluetooth MAC. `WTLWirelessBt` now uses MediaTek's RAM-only **Vendor HCI `0xFC1A`** after `WMT FUNC_CTRL 1` to offset the macOS Bluetooth MAC LSB by `+1` (e.g., `...:50` → `...:51`, persisting through `bluetoothd`'s `HCI_Reset` with **zero eFuse/OTP writes**);
  - **Seamless Dual-Boot Loop**: Paired with `MtkBtReset.efi`, rebooting into Windows cleanly restores the factory hardware MAC (`...:50`), while macOS uses `...:51`—AirPods 4 and Bluetooth peripherals treat Windows and macOS as two independent hosts with **zero re-pairing across continuous bidirectional warm reboots**;
  - **Notes**: Enabled by default via `-mtkbtaltmac` in `boot-args` (also supports `mtkbtaltmac=<1..255>`; remove or set `mtkbtaltmac=0` to revert to stock MAC). On first upgrade, re-pair existing non-iCloud macOS Bluetooth peripherals once (iCloud AirPods connect automatically).
- Includes all `v1.2.6` features (`MtkBtReset.efi` warm-reboot BT fix, AWDL multicast hardening, 26.7.5+ Darwin 25 ABI, native WPA3-SAE 5 GHz hotspot) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5`**.

### `v1.2.6`
<!-- tb-efi: tag=v1.2.6 channel=discrete prerelease=false deprecated=false published=2026-12-26T01:45:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.6.zip efi_sha256=34d8e5ee5f75214bba14a88f371b0792342ea66db49bd77ddc89670431bd21f0 -->
- **更新时间 / Published**: `2026-12-26 01:45 +08:00`
- **下载 / Download**: [v1.2.6.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.6.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.6)
- **EFI Tree SHA-256**: `34d8e5ee5f75214bba14a88f371b0792342ea66db49bd77ddc89670431bd21f0`

**中文更新日志**：
- **重大底层突破：新增自研 OpenCore UEFI 预引导驱动 `MtkBtReset.efi`（28 KB，源码见 `Scripts/MtkBtReset/`），彻底根治 Windows ↔ macOS 双向热重启 MT7925 蓝牙掉驱动 / 死锁**：
  - **根因解决**：双系统热重启时主板不对 M.2 无线网卡断电，MT7925 (`0489:E111`) 蓝牙 RAM 残留上一系统的固件与运行态，导致 Windows → macOS 热重启触发混合固件 EP0 硬死锁（`WMT FUNC_CTRL 1` 超时）、macOS → Windows 热重启触发设备管理器 **Code 43 / Code 10** 黄色叹号，此前必须彻底关机冷启断电才能恢复；
  - **双向通杀机制**：在 OpenCore `EFI/OC/Drivers/` 阶段（无论启动 macOS 还是 Windows 前），通过 `EFI_USB_IO_PROTOCOL` 对 `0489:E111` 执行 Linux `btmtk.c` 同源 CONNV3 蓝牙子系统硬件软复位（`0x18011100` / `0x70028610` / `0x70002510`）+ `UsbPortReset()`，仅复位蓝牙子系统、零影响 PCIe Wi-Fi 7 (`14C3:7925`) 与同 Hub 外设；
  - **安全与零闪存磨损**：全程 500 ms 严格控制传输超时保护，诊断日志写入纯内存易失 UEFI 变量（`4D1FDA02-38C7-4A6A-9CC6-4BCCA8B30102:mtkbt-reset-log`，非 NV，完全兼容 `DisableVariableWrite = True`）；
  - **实机验证**：`macOS → 热重启 → Windows → 热重启 → macOS` 实测 UEFI 首轮 0 ms 捕获并清除 Windows 残留态，`WTLWirelessBt` 完整重载 `3/3` 段固件（`MtkBtSectionsSkipped = 0`, `0 dropped`），蓝牙与 Wi-Fi 7 全部秒就绪；*(若已开启 UEFI 安全启动，请同步自签新增的 `EFI/OC/Drivers/MtkBtReset.efi`)*。
- 完整保留 `v1.2.5.1` 全部特性（AWDL 组播发送加固、26.7.5+ Darwin 25 泛化 ABI、原生 WPA3-SAE 5 GHz 热点、冷启动 AWDL/BLE 修复），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5`**（内置跨平台 OpenCanopy Theme Studio 主题工坊）。

**English Changelog**:
- **Major Bootloader Breakthrough: Added OpenCore UEFI Pre-Boot Driver `MtkBtReset.efi` (28 KB, full source in `Scripts/MtkBtReset/`), Eliminating Bidirectional Windows ↔ macOS Warm-Reboot MT7925 Bluetooth Dropouts & Deadlocks**:
  - **Root Cause Fixed**: Warm reboots leave M.2 rail power on, so MT7925 (`0489:E111`) retains previous-OS Bluetooth firmware/state in RAM—causing Windows → macOS warm reboots to lock up EP0 on mixed firmware (`WMT FUNC_CTRL 1` timeout) and macOS → Windows warm reboots to fail with Device Manager **Code 43 / Code 10**, previously requiring a full power-off cold boot;
  - **Bidirectional Fix**: Loaded via `EFI/OC/Drivers/MtkBtReset.efi` before either macOS or Windows boots, performs a Linux `btmtk.c`-equivalent CONNV3 Bluetooth-only subsystem reset (`0x18011100` / `0x70028610` / `0x70002510`) + `UsbPortReset()`, restoring the controller to a clean ROM bootloader state without touching PCIe Wi-Fi 7 (`14C3:7925`) or sibling USB devices;
  - **Safe & Zero Flash Wear**: Protected by strict 500 ms USB transfer timeouts; writes diagnostics to a volatile RAM-only UEFI variable (`4D1FDA02-38C7-4A6A-9CC6-4BCCA8B30102:mtkbt-reset-log`, non-NV, fully compatible with `DisableVariableWrite = True`);
  - **Hardware-Verified**: Across full `macOS → warm reboot → Windows → warm reboot → macOS` cycles, UEFI cleared residual Windows state in 0 ms and `WTLWirelessBt` cleanly loaded `3/3` sections (`MtkBtSectionsSkipped = 0`, `0 dropped`); *(if using UEFI Secure Boot, sign the newly added `EFI/OC/Drivers/MtkBtReset.efi` as well)*.
- Includes all `v1.2.5.1` features (AWDL multicast hardening, future-proof Darwin 25 Wi-Fi ABI for 26.7.5+, native WPA3-SAE 5 GHz hotspot, cold-boot AWDL/BLE fixes) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5`** (with embedded OpenCanopy Theme Studio).

### `v1.2.5.1`
<!-- tb-efi: tag=v1.2.5.1 channel=discrete prerelease=false deprecated=false published=2026-12-25T09:38:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.5.1.zip efi_sha256=2aba75fcedb6407e96880529100fe676e4f88cc4710fc8f0b9ba20f40c236a5e -->
- **更新时间 / Published**: `2026-12-25 09:38 +08:00`
- **下载 / Download**: [v1.2.5.1.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.5.1.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.5.1)
- **EFI Tree SHA-256**: `2aba75fcedb6407e96880529100fe676e4f88cc4710fc8f0b9ba20f40c236a5e`

**中文更新日志**：
- **升级 `WTLWireless.kext`（`tahoe-awdl-airdrop@153e241`）— AWDL 隔空投送组播发送可靠性加固（`MtkAwdlMcast`）**：
  - 组播帧（如 `ff02::fb` mDNS 发现公告）不再走无保护直发快路径，新增 **`26 ms` ROC 尾段保护**，禁止无 MAC ACK 的组播帧落入 `+16 ms` post-EAW 尾部（iPhone 已切离 149 信道）或未锁定时序的 2.4 GHz 扫描槽，同时遇队头延后自动轮转、零单播阻塞；
  - 将单槽重试升级为 **4 槽 `+12 ms` 重试环**，统一覆盖 ROC 起点、ROC 中段与同信道 149（连接 5 GHz 热点时）peer EAW 对齐窗口，显著提升 iPhone 首次发现 Mac 隔空投送命中率；
  - 新增 `MtkAwdlMcast` IORegistry 遥测（`tx / retry / defer`），macOS 26.7.5 (`25G450`) 冷重启实测 `ackerr 0`、`drop 0`、双向隔空投送秒连成功。
- 完整保留 `v1.2.5` 全部特性（解除精确 XNU 白名单面向 26.7.5+、原生 WPA3-SAE 5 GHz 热点、冷启动 AWDL/BLE 修复），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5`**（新增 OpenCore 开机引导主题管理器与内置 GPL-3.0 橘雪莉主题、修复 `-v` 开关双根因与 EFI 挂载刷新/防消失）。

**English Changelog**:
- **Updated `WTLWireless.kext` (`tahoe-awdl-airdrop@153e241`) — AWDL Multicast TX Reliability Hardening (`MtkAwdlMcast`)**:
  - Routed multicast frames (e.g., `ff02::fb` mDNS discovery responses) out of the unguarded fast path with a **`26 ms` ROC tail-guard**, preventing no-ACK multicast frames from landing in the `+16 ms` post-EAW tail (after iPhone leaves ch 149) or unlocked 2.4 GHz scan slots while rotating deferred heads to avoid blocking unicast TX;
  - Upgraded the 1-slot retry to a **4-slot `+12 ms` retry ring** covering ROC entry, mid-ROC, and home-channel ch 149 peer EAW alignment (e.g., while on 5 GHz hotspot), markedly improving first-try iPhone AirDrop discovery;
  - Added `MtkAwdlMcast` IORegistry telemetry (`tx / retry / defer`); verified on macOS 26.7.5 (`25G450`) cold boot with `ackerr 0`, `drop 0`, and instant bidirectional AirDrop.
- Includes all `v1.2.5` features (future-proof Darwin 25 Wi-Fi ABI for 26.7.5+, native WPA3-SAE 5 GHz hotspot, cold-boot AWDL/BLE fixes) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5`** (adds OpenCore boot theme manager with bundled GPL-3.0 Tachibana Sherry theme, fixes `-v` toggle detection/NVRAM Delete, live EFI mount refresh & window focus).

### `v1.2.5`
<!-- tb-efi: tag=v1.2.5 channel=discrete prerelease=false deprecated=false published=2026-12-25T09:00:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.5.zip efi_sha256=c9551a5119845bde6781c9d9bc6f857c3322637b1a8211dac3b4da8bda99d18f -->
- **更新时间 / Published**: `2026-12-25 09:00 +08:00`
- **下载 / Download**: [v1.2.5.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.5.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.5)
- **EFI Tree SHA-256**: `c9551a5119845bde6781c9d9bc6f857c3322637b1a8211dac3b4da8bda99d18f`

**中文更新日志**：
- **升级 `WTLWireless.kext`（`tahoe-awdl-airdrop@6890f6b`）— 解除精确 XNU 构建号白名单，全面面向 macOS Tahoe 26.7.5 (`25G450`) 及全部后续 26.x 安全更新**：
  - 采用两级 ABI 校验：Pass 1 优先精确匹配已知 XNU 标签；Pass 2 对所有同代 **`Darwin Kernel Version 25.`** 系统实时校验全部 15 个 `IO80211Family`/`IOSkywalkFamily` 类大小（`OSMetaClass::getClassSize()`），全部一致即自动放行（标记为 `25G429+`），彻底告别每次 macOS 26.x 小更新导致原生 Wi-Fi 失效；
  - 若未来系统更新真的修改了任意类布局，实时类大小防线仍会安全拦截并优雅回退以太网模式，不会引发 Kernel Panic（另支持 `mtknativeabi=strict` 按需恢复严格模式，无需修改 `config.plist`）。
- **已实机验证完整运行 macOS Tahoe 26.7.5 (`25G450`)**：原生 Wi-Fi、5 GHz WPA3-SAE 个人热点、`awdl0` 双向隔空投送（`align 196, ackerr 0`）、`BTLEAdvFixup`（13/13 页补丁、`BTLEAdvIrkRefused = 0`）与 RTX 5060 全部正常。
- 完整保留 `v1.2.4` 全部特性，配套附带 **`ThinkBook 16p G6 Toolbox v3.1.3.1`**。

**English Changelog**:
- **Updated `WTLWireless.kext` (`tahoe-awdl-airdrop@6890f6b`) — Future-Proofed Darwin 25 ABI Check for macOS Tahoe 26.7.5 (`25G450`) & All Future 26.x Security Updates**:
  - Replaced strict exact-XNU allow-list rejection with a two-pass guard: Pass 1 checks exact known XNU tags; Pass 2 accepts any same-generation **`Darwin Kernel Version 25.`** kernel whose live `OSMetaClass::getClassSize()` matches all 15 `IO80211Family`/`IOSkywalkFamily` classes (marking `25G429+`), preventing native Wi-Fi breakage on future 26.x point/security updates;
  - If Apple ever alters any class size, the live check still declines safely to Ethernet mode with zero kernel-panic risk (optional `mtknativeabi=strict` restores strict XNU matching; no `config.plist` edits required).
- **Verified on macOS Tahoe 26.7.5 (`25G450`)**: native Wi-Fi, 5 GHz WPA3-SAE Instant Hotspot, `awdl0` AirDrop (`align 196, ackerr 0`), `BTLEAdvFixup` (13/13 patched pages, zero IRK refusals), and RTX 5060 all verified working.
- Includes all `v1.2.4` improvements and bundles **`ThinkBook 16p G6 Toolbox v3.1.3.1`**.

### `v1.2.4`
<!-- tb-efi: tag=v1.2.4 channel=discrete prerelease=false deprecated=false published=2026-12-24T23:10:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.4.zip efi_sha256=a1268f2b12852d81c9379fe445e24f1b7e3e18014ac872ea0d38323c034366a0 -->
- **更新时间 / Published**: `2026-12-24 23:10 +08:00`
- **下载 / Download**: [v1.2.4.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.4.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.4)
- **EFI Tree SHA-256**: `a1268f2b12852d81c9379fe445e24f1b7e3e18014ac872ea0d38323c034366a0`

**中文更新日志**：
- **重大里程碑：升级 `WTLWireless.kext`（`tahoe-awdl-airdrop@c2b4a4f`）— 原生 WPA3-SAE + PMF (802.11w)、iPhone 5 GHz 即时热点与冷启动扫描风暴根治**：
  - 实现原生 **WPA3-SAE**（Dragonfly NIST P-256 Group 19，同时支持 H2E 与 Hunting-and-Pecking）、**PMF (802.11w BIP-CMAC-128)**、`RSNXE` 对齐及 **Apple Device IE**，彻底打通 **iPhone 5 GHz 个人热点（无需再开启「最大兼容性」）**，实测 5 GHz ch 149 / 80 MHz VHT 2-stream 一次直连、双向 >10 万包零 ICV/MIC/replay 错误（默认 `mtkwpa3=1`，无需修改 `config.plist`）；
  - 新增 `mtk_core_ops_v6::scan_ex` 按 macOS 请求的 2.4/5 GHz 信道子集精准扫描（过滤纯 6 GHz、优化驻留与 settle 500→100 ms），**彻底根治开机冷启动 112 秒扫描风暴饿死 AWDL**（3 信道扫描 7.63 s → 0.52 s，开机 `awdl0` 从 118 s 仍 `peers:0` 缩短至 **5 s 即 `peers:1`**）；
  - 集成 `SCAN_SSID_LIST` 隐藏热点快扫、`CN` 地区 5 GHz UNII-3 主动扫描、过期/失效 BSSID 降权淘汰与内核 ABBA 死锁修复。
- **升级 `BTLEAdvFixup.kext` v0.9.13（`mt7925-btleadv@3eaf268`）— 冷启动零 `STATUS 712` 与秒级 iPhone 发现**：
  - 实现 MT7925 符合规范的 IRK 解析表扫描/广播暂停恢复与两阶段 LE Data Length 注入，并新增对后台 LE Initiating（`0x200D/0x2043`）的暂停与合成事件中和机制，**彻底根除冷启动 CloudPairing IRK 更新 `STATUS 712`（`BTLEAdvIrkRefused = 0`）**；
  - `config.plist` 默认安全启用 `-btleadvirklist`，实机多次冷重启验证登录后 **0.7 s** 发现 iPhone 热点、**2.2 s** 唤醒并直连 5 GHz WPA3-SAE 热点。
- **配套附带 `ThinkBook 16p G6 Toolbox v3.1.3.1`**：正式更名并新增独立「更新」设置标签页、App / OpenCore EFI 双通道「接收 Beta 版本更新」开关、RTX 5060 在线视频绿屏一键修复开关（`nvrm610.conf`）及 `tbctl efi-check` / `tbctl nvdec-fix`。

**English Changelog**:
- **Major Milestone: Updated `WTLWireless.kext` (`tahoe-awdl-airdrop@c2b4a4f`) — Native WPA3-SAE + PMF (802.11w), 5 GHz iPhone Instant Hotspot & Cold-Boot Scan Storm Fix**:
  - Implemented native **WPA3-SAE** (Dragonfly NIST P-256 Group 19, both H2E and Hunting-and-Pecking), **PMF (802.11w BIP-CMAC-128)**, `RSNXE` alignment, and **Apple Device IE**, unlocking **5 GHz iPhone Personal Hotspot with Maximize Compatibility OFF** (ch 149 / 80 MHz VHT 2-stream, >100k bidirectional packets with zero ICV/MIC/replay errors; enabled by default via `mtkwpa3=1`);
  - Added `mtk_core_ops_v6::scan_ex` honoring macOS's exact 2.4/5 GHz scan channel list (filtering 6 GHz-only scans and trimming dwell/settle from 500→100 ms), **eliminating the 112 s cold-boot scan storm that starved AWDL** (3-ch scan 7.63 s → 0.52 s; `awdl0` reaches `peers:1` in **5 s** vs. `peers:0` at 118 s);
  - Includes directed hidden-SSID hotspot scanning, `CN` 5 GHz UNII-3 active scanning, stale/dead BSSID eviction, and workloop ABBA deadlock fixes.
- **Updated `BTLEAdvFixup.kext` v0.9.13 (`mt7925-btleadv@3eaf268`) — Zero Cold-Boot `STATUS 712` & Sub-Second iPhone Discovery**:
  - Added spec-compliant scan/adv/LE-initiating (`0x200D/0x2043`) pause/resume around MT7925 IRK resolving-list updates plus synthetic connection-complete neutralization, **eliminating all cold-boot `STATUS 712` IRK rejections (`BTLEAdvIrkRefused = 0`)**;
  - `-btleadvirklist` is safely enabled by default in `config.plist`; verified across multiple cold reboots with iPhone hotspot discovery in **0.7 s** and 5 GHz WPA3-SAE connect in **2.2 s**.
- **Bundled with `ThinkBook 16p G6 Toolbox v3.1.3.1`**: rebranded UI, dedicated Settings Updates tab, opt-in App/EFI Beta update channels, one-click NullMoth RTX 5060 video green-screen fix (`nvrm610.conf`), and `tbctl efi-check` / `tbctl nvdec-fix`.

### `v1.2.4-beta2`
<!-- tb-efi: tag=v1.2.4-beta2 channel=discrete prerelease=true deprecated=false published=2026-12-24T21:40:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.4-beta2.zip efi_sha256=629fd94c46c6586c9ac8f889d0ae93f34002cbb508f6a097bded06b1dcfeb219 -->
- **更新时间 / Published**: `2026-12-24 21:40 +08:00` · **测试版 / Beta**
- **下载 / Download**: [v1.2.4-beta2.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.4-beta2.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.4-beta2)
- **EFI Tree SHA-256**: `629fd94c46c6586c9ac8f889d0ae93f34002cbb508f6a097bded06b1dcfeb219`

**中文更新日志**：
- 升级 **`WTLWireless.kext`（`tahoe-awdl-airdrop@a839056` — 原生 WPA3-SAE + PMF 802.11w 与 iPhone 5 GHz 即时热点）**：
  - 实现原生 **WPA3-SAE**（Dragonfly NIST P-256 Group 19，同时支持 H2E 与 Hunting-and-Pecking）、**PMF (802.11w BIP-CMAC-128)**、`RSNXE` 对齐及 **Apple Device IE**；
  - 彻底打通 **iPhone 5 GHz 个人热点（无需再开启「最大兼容性」）**：实机验证 5 GHz ch 149 / 80 MHz VHT 2-stream 一次直连，双向 >10 万包零 ICV/MIC/replay 错误，且与普通 5 GHz WPA2 及 `awdl0` 共存切换无回归；
  - 默认自动启用 WPA3-SAE + PMF（`mtkwpa3=1`，无需修改 `config.plist`；如需回退纯 WPA2 模式可在 `boot-args` 加入 `mtkwpa3=0`）。
- 完整包含 `v1.2.4-beta` 全部 `BTLEAdvFixup.kext` v0.9.13（`-btleadvirklist` `STATUS 712` 修复）及 `WTLWireless` 扫描/死锁修复。
- 配套附带 **`ThinkBook 16p G6 Toolbox v3.1.3.1`**（新增 App 与 OpenCore EFI 双通道「接收 Beta 版本更新」开关与 RTX 5060 在线视频绿屏一键修复开关）。

**English Changelog**:
- Updated **`WTLWireless.kext` (`tahoe-awdl-airdrop@a839056` — Native WPA3-SAE + PMF 802.11w & 5 GHz iPhone Instant Hotspot)**:
  - Implemented native **WPA3-SAE** (Dragonfly NIST P-256 Group 19, both H2E and Hunting-and-Pecking), **PMF (802.11w BIP-CMAC-128)**, `RSNXE` alignment, and **Apple Device IE**;
  - Unlocks **5 GHz iPhone Personal Hotspot with Maximize Compatibility OFF**: verified on ch 149 / 80 MHz VHT 2-stream with single-shot connect, >100k bidirectional packets with zero ICV/MIC/replay errors, and clean fallback/coexistence with 5 GHz WPA2 and `awdl0`;
  - Enabled by default (`mtkwpa3=1`, no `config.plist` edits needed; add `mtkwpa3=0` to `boot-args` to force WPA2-only).
- Includes all `v1.2.4-beta` `BTLEAdvFixup.kext` v0.9.13 (`-btleadvirklist` `STATUS 712` fix) and `WTLWireless` scan/deadlock fixes.
- Bundled with **`ThinkBook 16p G6 Toolbox v3.1.3.1`** (adds App & OpenCore EFI "Receive Beta Updates" toggles plus one-click RTX 5060 video green-screen fix).

### `v1.2.4-beta`
<!-- tb-efi: tag=v1.2.4-beta channel=discrete prerelease=true deprecated=false published=2026-12-23T01:08:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.4-beta.zip efi_sha256=61563a612584c14e7968462b5d3171c32b4c6981a6cd97a4d3ed4882525d6f6f -->
- **更新时间 / Published**: `2026-12-23 01:08 +08:00` · **测试版 / Beta**
- **下载 / Download**: [v1.2.4-beta.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.4-beta.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.4-beta)
- **EFI Tree SHA-256**: `61563a612584c14e7968462b5d3171c32b4c6981a6cd97a4d3ed4882525d6f6f`

**中文更新日志**：
- 升级 **`BTLEAdvFixup.kext` v0.9.13（MT7925 BLE 扫描防卡死 + `-btleadvirklist` 完整修复）**：为 MediaTek MT7925 实现符合蓝牙规范的 IRK 解析表扫描暂停/恢复与两阶段 LE Data Length 注入，彻底根除 `STATUS 712` BLE 扫描卡死问题；**`config.plist` 现已默认安全开启 `-btleadvirklist`**，持续稳定发现 iPhone 个人热点与接力设备。
- 升级 **`WTLWireless.kext` v0.15.5（即时热点 + 扫描 + 死锁修复）**：
  - 新增 `SCAN_SSID_LIST` 定向隐藏 SSID 与单信道快速扫描（一键蓝牙唤醒并秒扫 iPhone 即时热点）；
  - 为 `CN` 地区放开 5 GHz UNII-3（ch 149–165）主动扫描，修复隐藏 Beacon 覆盖已探明 SSID 的问题；
  - 修复 `SCAN_SSID_LIST` 误过滤周边可见 Wi-Fi 列表的问题，并新增过期/失效 BSSID 自动降权与 Auth/Assoc 超时即时淘汰（切换热点频段不再卡死在旧信道）；
  - 修复 `IONetworkController::_cmdGate` 与 `coreLoop` 间的 ABBA 死锁（防止 `configd` 挂起）；
  - **使用说明**：由于 `WTLWireless` 目前仅实现 WPA2-PSK（暂未支持 WPA3-SAE），连接 iPhone 个人热点时请在 iPhone 的「设置 → 个人热点」中保持**开启「最大兼容性」**。
- 配套附带 **`ThinkBook 16p G6 Toolbox v3.1.2`**（已同步替换 Release 附件 DMG，新增 RTX 5060 在线视频绿屏一键修复开关）。

**English Changelog**:
- Updated **`BTLEAdvFixup.kext` v0.9.13 (MT7925 BLE scan-freeze fix & safe `-btleadvirklist`)**: implemented spec-compliant LE scan pause/resume around IRK resolving-list commands and 2-stage LE Data Length injection for MediaTek MT7925, eliminating `STATUS 712` BLE scan freezes; **`-btleadvirklist` is now safely enabled by default in `config.plist`** for persistent Instant Hotspot and Continuity discovery.
- Updated **`WTLWireless.kext` v0.15.5 (Instant Hotspot, scan & deadlock fixes)**:
  - Added `SCAN_SSID_LIST` directed hidden-SSID and single-channel fast scanning for iPhone Instant Hotspot wakeup;
  - Enabled active scanning on 5 GHz UNII-3 (`ch 149–165`) for `CN` regulatory domain and preserved probed hidden SSIDs against subsequent hidden beacons;
  - Fixed general Wi-Fi scans being filtered by `SCAN_SSID_LIST`, added stale-BSS score penalty, and immediate dead-BSSID eviction on Auth/Assoc timeout (smooth band switching);
  - Fixed ABBA workloop deadlock between `IONetworkController::_cmdGate` and `coreLoop`;
  - **Note**: `WTLWireless` currently supports WPA2-PSK (WPA3-SAE is not yet implemented); keep **Maximize Compatibility ON** in iPhone Personal Hotspot settings.
- Bundled with **`ThinkBook 16p G6 Toolbox v3.1.2`** (updated Release DMG asset; adds one-click RTX 5060 video green-screen fix toggle).

### `v1.2.3`
<!-- tb-efi: tag=v1.2.3 channel=discrete prerelease=false deprecated=false published=2026-12-21T08:48:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.3.zip efi_sha256=81ce57d26755a5a855db774531d62a38fd4ab17f8998d806ddce68c6c99905fe -->
- **更新时间 / Published**: `2026-12-21 08:48 +08:00`
- **下载 / Download**: [v1.2.3.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.3.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.3)
- **EFI Tree SHA-256**: `81ce57d26755a5a855db774531d62a38fd4ab17f8998d806ddce68c6c99905fe`

**中文更新日志**：
- 升级 **`ThinkBookVPC.kext` v1.5.0**：同步上游只读 ACPI 传感器（`ECSource = "acpi"`，仅读取 `CPUT`/`GPUT`/`FANS`/`FA2S`）并新增 `VPCMailbox` 只读事件位图支持，配合 **`ThinkBook Toolbox v3.1.1`** 在 G6 ADR 上**开箱即用 `Fn + Q` 循环切换性能模式**。
- 更新 **`BTLEAdvFixup.kext` v0.9.13（`interruptPipes[16]` 修复版）**：支持同时追踪多条 USB 中断管道，防止次级 USB 客户端覆盖 `bluetoothd` 中断管道，提升接力、通用剪贴板与隔空投送稳定性。
- 配套附带 **`ThinkBook 16p G6 Toolbox v3.1.3.1`**（支持 `Fn + Q`、出厂 X-Rite 色彩校准、10 分钟温控曲线、性能模式随充电器切换、macOS 26 控制中心/快捷指令、RTX 5060 视频绿屏一键修复及 Beta 更新通道开关）。

**English Changelog**:
- Updated **`ThinkBookVPC.kext` v1.5.0**: strict read-only ACPI EC sensor fallback (`ECSource = "acpi"`, `CPUT`/`GPUT`/`FANS`/`FA2S` only) plus `VPCMailbox` event bit reading — enabling **out-of-the-box `Fn + Q` power mode cycling** on G6 ADR with **`ThinkBook Toolbox v3.1.1`**.
- Updated **`BTLEAdvFixup.kext` v0.9.13 (`interruptPipes[16]` fix)**: tracks multiple target USB interrupt pipes simultaneously so secondary USB clients cannot clobber `bluetoothd`, improving Handoff, Universal Clipboard, and AirDrop reliability.
- Bundled with **`ThinkBook 16p G6 Toolbox v3.1.3.1`** (out-of-the-box `Fn + Q`, factory X-Rite color calibration, 10-minute sensor charts, charger-aware power mode, macOS 26 Control Center / Shortcuts, one-click RTX 5060 video green-screen fix, and Beta update channel toggles).

### `v1.2.2`
<!-- tb-efi: tag=v1.2.2 channel=discrete prerelease=false deprecated=false published=2026-12-17T21:50:28+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.2.zip efi_sha256=917a684cc725eb6e8df26208b1a3e718904db828d7186a3b568fa5b72798869e -->
- **更新时间 / Published**: `2026-12-17 21:50 +08:00`
- **下载 / Download**: [v1.2.2.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.2.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.2)
- **EFI Tree SHA-256**: `917a684cc725eb6e8df26208b1a3e718904db828d7186a3b568fa5b72798869e`

**中文更新日志**：
- 集成 ThinkBook 16p 2025 G6 ADR 专用 **`ThinkBookVPC.kext` v1.3.0**，支持通过 AMD `EC0` ACPI 字段（`CPUT`/`GPUT`/`FANS`/`FA2S`）实时读取 CPU/GPU 温度与双风扇转速。
- 完整支持 **DYTC v5** 性能模式切换（电池节能 / 智能散热 / 极致性能）、80% 电池养护模式、快速充电、USB 睡眠常供电、Fn 锁定与 4 档键盘背光控制。
- 新增 **`SSDT-KBC0-MicMute.aml`**，映射 `\_SB.PCI0.LPC0.KBC0` 补全 F4 麦克风静音键及状态灯联动。
- 配套发布原生菜单栏工具 **`ThinkBook Toolbox v3.1.0`**，支持实时温度/风扇监控、杜比风格扬声器均衡、G6 ADR 专属驱动状态页、SHA-256 安全自动更新 EFI 及 `-v` 啰嗦模式开关。

**English Changelog**:
- Integrated **`ThinkBookVPC.kext` v1.3.0** ported for ThinkBook 16p 2025 G6 ADR, reading real-time CPU/GPU temperatures and dual-fan RPM via AMD `EC0` ACPI fields (`CPUT`/`GPUT`/`FANS`/`FA2S`).
- Full support for **DYTC v5** power modes (Battery Saving / Intelligent Cooling / Extreme Performance), 80% battery conservation mode, rapid charge, always-on USB, Fn lock, and 4-level keyboard backlight.
- Added **`SSDT-KBC0-MicMute.aml`** (`\_SB.PCI0.LPC0.KBC0`) for F4 microphone mute hotkey and LED synchronization.
- Bundled with **`ThinkBook Toolbox v3.1.0`** for native menu bar controls, telemetry, speaker DSP tuning, tailored G6 ADR Drivers dashboard, safe SHA-256 OpenCore EFI auto-updater, and `-v` verbose boot toggle.

### `v1.2.1`
<!-- tb-efi: tag=v1.2.1 channel=discrete prerelease=false deprecated=false published=2026-12-17T14:21:59+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.1.zip efi_sha256=6957a448123035c547198dca55afb0cd18b20a4c51a8d36183e7d9bdd6b7e31d -->
- **更新时间 / Published**: `2026-12-17 14:21 +08:00`
- **下载 / Download**: [v1.2.1.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.1.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.1)
- **EFI Tree SHA-256**: `6957a448123035c547198dca55afb0cd18b20a4c51a8d36183e7d9bdd6b7e31d`

**中文更新日志**：
- 升级 **`WTLWireless` v0.15.5**（`tahoe-awdl-airdrop`）：开启 AWDL 80 MHz VHT 频宽与 64 帧 A-MPDU 聚合，隔空投送大文件传输速度大幅提升，并修复长时间使用后的 `MtkStall` 断流问题。
- 升级 **`BTLEAdvFixup` v0.9.13**：修复冷启动蓝牙 BLE 广播初始化问题，提升隔空投送设备发现与接力稳定性。
- 升级 **`SimpleHDA` v1.0.3**，提升 macOS Tahoe 音频引擎稳定性与中文本地化表现。
- 同步全部核心 kext 至最新实机验证版本。

**English Changelog**:
- Updated **`WTLWireless` v0.15.5** (`tahoe-awdl-airdrop`): enabled 80 MHz VHT AWDL and 64-frame A-MPDU aggregation for high-speed AirDrop transfers, plus `MtkStall` stability fixes.
- Updated **`BTLEAdvFixup` v0.9.13**: fixed cold-boot BLE advertising initialization for more reliable AirDrop discovery and Continuity.
- Updated **`SimpleHDA` v1.0.3** for improved macOS Tahoe audio stability and localization.

### `v1.2.0`
<!-- tb-efi: tag=v1.2.0 channel=discrete prerelease=false deprecated=false published=2026-12-09T15:20:01+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.0.zip efi_sha256=07b00987b0fec6be5cf689f5b63f999e7c62d291c0cd71c8eb2865044d23a9e3 -->
- **更新时间 / Published**: `2026-12-09 15:20 +08:00`
- **下载 / Download**: [v1.2.0.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.0.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.0)
- **EFI Tree SHA-256**: `07b00987b0fec6be5cf689f5b63f999e7c62d291c0cd71c8eb2865044d23a9e3`

**中文更新日志**：
- 正式转正 **MediaTek MT7925 原生双向隔空投送（AWDL）**，支持 iPhone/iPad/Mac 双向互传。
- SMBIOS 切换至 **`MacBookPro16,1`**，解锁原生笔记本电池**低电量模式**与更贴合的电源管理策略。
- 通过 `RestrictEvents` + `revpatch=sbvmm,cpuname` 在「关于本机」中正确显示真实处理器名称 **`AMD Ryzen 9 8945HX`**。

**English Changelog**:
- Promoted native bidirectional **MediaTek MT7925 AirDrop (AWDL)** to stable.
- Switched SMBIOS to **`MacBookPro16,1`**, unlocking native macOS battery **Low Power Mode** and laptop power management.
- Enabled real CPU branding (**`AMD Ryzen 9 8945HX`**) in About This Mac via `RestrictEvents` (`revpatch=sbvmm,cpuname`).

### `v1.2.0-beta`
<!-- tb-efi: tag=v1.2.0-beta channel=discrete prerelease=true deprecated=false published=2026-12-03T01:10:36+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.0-beta.zip efi_sha256=c2a4779ff7af6e43ed1ec83ea44c3ca14258cc73c3e6628d80f6f342eb70839d -->
- **更新时间 / Published**: `2026-12-03 01:10 +08:00` · **测试版 / Beta**
- **下载 / Download**: [v1.2.0-beta.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.0-beta.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.0-beta)
- **EFI Tree SHA-256**: `c2a4779ff7af6e43ed1ec83ea44c3ca14258cc73c3e6628d80f6f342eb70839d`

**中文更新日志**：
- 首个 **MT7925 原生双向隔空投送（AWDL）** 公开测试版，集成 `WTLWireless` AWDL 实验性驱动与 `BTLEAdvFixup`。
- 包含 `v1.1.2` 的全部 AMD `XHC1` USB 3.0 与蓝牙稳定性修复。

**English Changelog**:
- First public beta featuring native bidirectional **MT7925 AirDrop (AWDL)** via experimental `WTLWireless` and `BTLEAdvFixup`.
- Includes all `v1.1.2` AMD `XHC1` USB 3.0 and Bluetooth stability fixes.

### `v1.1.2`
<!-- tb-efi: tag=v1.1.2 channel=discrete prerelease=false deprecated=false published=2026-12-03T00:59:18+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.2.zip efi_sha256=e13257c5ecd1ed3578aa8c3a63f371fb42de463fc401d14aece3237d8fd600d0 -->
- **更新时间 / Published**: `2026-12-03 00:59 +08:00`
- **下载 / Download**: [v1.1.2.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.2.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.1.2)
- **EFI Tree SHA-256**: `e13257c5ecd1ed3578aa8c3a63f371fb42de463fc401d14aece3237d8fd600d0`

**中文更新日志**：
- 修复 AMD **`XHC1`** 控制器下 USB 3.0 外置设备与内置蓝牙偶发掉线/重置问题。
- 完善 `UTBMap.kext` 端口定制并调整高速存储设备 UAS 策略，大幅提升 USB 外设与蓝牙长期运行稳定性。

**English Changelog**:
- Fixed intermittent USB 3.0 and internal Bluetooth disconnects/resets on the AMD **`XHC1`** controller.
- Refined `UTBMap.kext` USB port mapping and UAS handling for improved long-term USB and Bluetooth stability.

### `v1.1.1`
<!-- tb-efi: tag=v1.1.1 channel=discrete prerelease=false deprecated=false published=2026-11-28T13:32:41+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.1.zip efi_sha256=0c0e51de8c2648676f68c11ed82aa5650993b1e9f6f6f18230d3047fb02933b0 -->
- **更新时间 / Published**: `2026-11-28 13:32 +08:00`
- **下载 / Download**: [v1.1.1.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.1.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.1.1)
- **EFI Tree SHA-256**: `0c0e51de8c2648676f68c11ed82aa5650993b1e9f6f6f18230d3047fb02933b0`

**中文更新日志**：
- 升级 **`WTLWireless` 至 v0.15.5**，修复 macOS 26.7.4 (`25G422`) 环境下连接 iPhone 个人热点失败的问题。
- 恢复并完善离线恢复辅助脚本。

**English Changelog**:
- Upgraded **`WTLWireless` to v0.15.5**, fixing iPhone Personal Hotspot connectivity on macOS 26.7.4 (`25G422`).
- Restored helper recovery scripts.

### `v1.1.0`
<!-- tb-efi: tag=v1.1.0 channel=discrete prerelease=false deprecated=false published=2026-11-24T15:57:53+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.0.zip efi_sha256=2d33cd7003c8c3d182b8599f05bb20241a8eb441e9f2fb6d65d2fb54ea42f677 -->
- **更新时间 / Published**: `2026-11-24 15:57 +08:00`
- **下载 / Download**: [v1.1.0.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.0.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.1.0)
- **EFI Tree SHA-256**: `2d33cd7003c8c3d182b8599f05bb20241a8eb441e9f2fb6d65d2fb54ea42f677`

**中文更新日志**：
- 适配 **macOS 26.7.4 Tahoe** 原生 Wi-Fi 无线栈（`WTLWireless.Native`）。
- 新增 **`SSDT-FixShutdown.aml`** 修复关机后风扇不断电/重启问题，以及带 Darwin 系统判断的 **`SSDT-ALIBFix.aml`**（不影响 Windows 双系统）。

**English Changelog**:
- Added native Wi-Fi stack support (`WTLWireless.Native`) for **macOS 26.7.4 Tahoe**.
- Added **`SSDT-FixShutdown.aml`** to fix shutdown power-off hangs and Darwin-guarded **`SSDT-ALIBFix.aml`** (safe for Windows dual-boot).

### `v1.0.0`
<!-- tb-efi: tag=v1.0.0 channel=discrete prerelease=false deprecated=false published=2026-11-21T22:22:11+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.0.zip efi_sha256=e8076ae2c62784dc245fd9dd28beba5677cc0e0cda4f95322bc02abe32d2b0e6 -->
- **更新时间 / Published**: `2026-11-21 22:22 +08:00`
- **下载 / Download**: [v1.0.0.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.0.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.0)
- **EFI Tree SHA-256**: `e8076ae2c62784dc245fd9dd28beba5677cc0e0cda4f95322bc02abe32d2b0e6`

**中文更新日志**：
- **OpenCore 1.0.9** 首发稳定版（macOS 26.7.3 Tahoe）。
- 完整支持 AMD Ryzen 9 8945HX、RTX 5060 Laptop（NullMoth 独显直连）、Realtek ALC3287/ALC257 声卡（`layout-id 18` + `SimpleHDA`）、I2C 触控板、亮度调节与电池电量显示。

**English Changelog**:
- Initial **OpenCore 1.0.9** stable release for macOS 26.7.3 Tahoe.
- Full support for AMD Ryzen 9 8945HX, RTX 5060 Laptop (NullMoth Discrete-Direct), Realtek ALC3287/ALC257 audio (`layout-id 18` + `SimpleHDA`), I2C touchpad, brightness keys, and battery status.

---

## 核显双卡分支（`igpu-610m-rembrandtgfx` — Radeon 610M + RTX 5060 Hybrid）

### `v1.2.3-igpu`
<!-- tb-efi: tag=v1.2.3-igpu channel=hybrid prerelease=false deprecated=false published=2027-01-01T10:26:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/download/v1.2.3-igpu/ThinkBook-16p-2025-G6-ADR-610M-RembrandtGfx-v1.2.3-igpu-EFI.zip efi_sha256=26f93fd160cff5aca44e149af96fd493bc2b0a230291a7a6a943eeda3947be06 -->
- **更新时间 / Published**: `2027-01-01 10:26 +08:00` · **最新核显双卡正式版 / Latest Stable iGPU**
- **下载 / Download**: [GitHub Release (`v1.2.3-igpu`)](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.3-igpu) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.3-igpu)
- **EFI Tree SHA-256**: `26f93fd160cff5aca44e149af96fd493bc2b0a230291a7a6a943eeda3947be06`

**中文更新日志**：
- **同步主分支 `v1.2.11` 8945HX 控温降噪三大升级（实机验收降温近 `20°C`）**：
  - **升级 `EFI/OC/ACPI/SSDT-ALIBFix.aml` 至 Rev 3（`Scripts/SSDT-ALIBFix/`，SHA-256 `e2dbe42a...168a`）**：macOS 下精准放行 `Arg0 == 0x0C`（AMD DPTCi，BIOS 互斥锁 `\_SB.AM00`），瞬间复活原厂 `DYTC` 电池节能（`70°C / 45 W`）与自定义 CPU 温控/功耗墙，Windows 仍全放行保护 S0ix；
  - **升级 `ThinkBookVPC.kext` 至 [`v1.7.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.3.0)（SHA-256 `e573f4a8...1671`）+ 配套 [`ThinkBook 16p G6 Toolbox v3.3.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.3.0)**：新增 CPU 温度墙（`70–100°C`）与功耗墙（`SPL / sPPT / fPPT`）控制、`tbctl power-limit` CLI 与 8945HX 专属 6 点温和静音风扇曲线；
  - **开启 `Misc → Boot → HideAuxiliary = True`**：清爽居中展示主系统图标（不遮挡主题立绘），按 **空格键（Space）** 随时展开 **BIOS（Firmware Settings）/ Reset NVRAM / Recovery**。
- 完整保留 `v1.2.2-igpu` 全部特性（`RembrandtGfx v1.3.0`、Fire Range `1002:13c0`、`WS VRAM Fast-Path` + GTT v2.5、外科手术式 PAT `PA6=WB`、`SSDT-TPDD-Fix`、`ParadePortReset v1.2`、`MtkBtReset v1.1` 与 35.84 MB/s 隔空投送）。

**English Changelog**:
- **Synced 8945HX Thermal & Acoustics Upgrades from `main` `v1.2.11` (~20°C Verified Drop)**:
  - **Upgraded `EFI/OC/ACPI/SSDT-ALIBFix.aml` to Rev 3 (`Scripts/SSDT-ALIBFix/`, SHA-256 `e2dbe42a...168a`)**: passes through only `Arg0 == 0x0C` (AMD DPTCi) on Darwin to revive stock `DYTC` Battery Saving (`70°C / 45 W`) & custom CPU limits while preserving full Windows S0ix pass-through;
  - **Upgraded `ThinkBookVPC.kext` to [`v1.7.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.3.0) (SHA-256 `e573f4a8...1671`) + Bundled [`ThinkBook 16p G6 Toolbox v3.3.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.3.0)**: official BIOS `ALIB(0x0C)`/`WMAE` CPU temp (`70–100°C`) & power limits (`tbctl power-limit`) plus 8945HX 6-point quiet fan curve;
  - **Enabled `Misc → Boot → HideAuxiliary = True`**: keeps the OpenCore picker clean by default; press **Space** anytime to reveal **Firmware Settings (BIOS) / Reset NVRAM / Recovery**.
- Preserves all `v1.2.2-igpu` features (`RembrandtGfx v1.3.0`, Fire Range `1002:13c0`, `WS VRAM Fast-Path` + GTT v2.5, Surgical PAT `PA6=WB`, `SSDT-TPDD-Fix`, `ParadePortReset v1.2`, `MtkBtReset v1.1`, and 35.84 MB/s AirDrop TX).

### `v1.2.2-igpu`
<!-- tb-efi: tag=v1.2.2-igpu channel=hybrid prerelease=false deprecated=false published=2027-01-01T09:56:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.2-igpu.zip efi_sha256=75f83446134f412c03d0e358e194065f920b67ba9d902e57cca3965d2452342e -->
- **更新时间 / Published**: `2027-01-01 09:56 +08:00`
- **下载 / Download**: [v1.2.2-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.2-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.2-igpu)
- **EFI Tree SHA-256**: `75f83446134f412c03d0e358e194065f920b67ba9d902e57cca3965d2452342e`

**中文更新日志**：
- **同步主分支 `v1.2.10` 五项升级（实机联合验收通过）**：
  - **升级 `ThinkBookVPC.kext` 至 [`v1.6.1`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.1)（SHA-256 `daedc4f4...d921`）+ 配套 [`ThinkBook 16p G6 Toolbox v3.2.1`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.1)**：「一键全速」同步驱动 `5500 RPM`、8945HX 过温应急保护升级至 `100°C`/`87°C` 自动拉满降温（超时/崩溃/休眠仍写 `0` 交还 EC）；
  - **新增 OpenCore「进入 BIOS」启动项（`FirmwareSettingsEntry.efi`，SHA-256 `93cd9a01...61f9`）**：与现有 OpenCore 1.0.9 (`ebea824`) 同批次构建，主界面直显，双主题自带图标；
  - **新增 `SSDT-TPDD-Fix.aml`（`Scripts/SSDT-TPDD-Fix/`，SHA-256 `e89ec835...fa5d`）**：纯 Darwin 热重启触控板兜底（正常休眠，`\TPTY==0` 时自动复位 `I2CA` 拉活 `SYNA2BA6`）；
  - **升级 `ParadePortReset.efi` 至 v1.2（`Scripts/ParadePortReset/`，SHA-256 `461bfd16...d6c7`）**：`500 ms` 断电 + 仅复电 HS 根除 `SS→HS` 竞态 + 条件式 Port 2 SS 保护（Port 5 蓝牙禁碰）；
  - **升级 `UTBMap.kext` 至 v1.2（`Info.plist` SHA-256 `b934f863...4176`）**：修正 `XHC1` `HS01`/`SS01` 接口类型 `9 → 3`。
- 完整保留 `v1.2.1-igpu` 全部特性（`RembrandtGfx v1.3.0`、Fire Range `1002:13c0`、`WS VRAM Fast-Path` + GTT v2.5、外科手术式 PAT `PA6=WB`、`SSDT-ALIBFix` Rev 2、`MtkBtReset v1.1` 与 35.84 MB/s 隔空投送）。

**English Changelog**:
- **Synced All 5 Upgrades from `main` `v1.2.10` (Hardware-Verified)**:
  - **Upgraded `ThinkBookVPC.kext` to [`v1.6.1`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.1) (SHA-256 `daedc4f4...d921`) + Bundled [`ThinkBook 16p G6 Toolbox v3.2.1`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.1)**: true `5500 RPM` One-Click FullSpeed in Intelligent Cooling mode and 8945HX `100°C`/`87°C` boost-to-max overheat guard;
  - **Added OpenCore "UEFI Firmware Settings" Boot Entry (`FirmwareSettingsEntry.efi`, SHA-256 `93cd9a01...61f9`)**: same-build OpenCore 1.0.9 (`ebea824`) driver visible in the main picker with native icons in both themes;
  - **Added `SSDT-TPDD-Fix.aml` (`Scripts/SSDT-TPDD-Fix/`, SHA-256 `e89ec835...fa5d`)**: pure-Darwin warm-reboot I2C touchpad fallback when `\TPTY == 0`;
  - **Upgraded `ParadePortReset.efi` to v1.2 (`Scripts/ParadePortReset/`, SHA-256 `461bfd16...d6c7`)**: `500 ms` VBUS off-hold, HS-only re-power eliminating `SS→HS` races, conditional Port 2 SS protection (Port 5 BT untouched);
  - **Upgraded `UTBMap.kext` to v1.2 (`Info.plist` SHA-256 `b934f863...4176`)**: fixes `XHC1` `HS01`/`SS01` `UsbConnector` `9 → 3`.
- Preserves all `v1.2.1-igpu` features (`RembrandtGfx v1.3.0`, Fire Range `1002:13c0`, `WS VRAM Fast-Path` + GTT v2.5, Surgical PAT `PA6=WB`, `SSDT-ALIBFix` Rev 2, `MtkBtReset v1.1`, and 35.84 MB/s AirDrop TX).

### `v1.2.1-igpu`
<!-- tb-efi: tag=v1.2.1-igpu channel=hybrid prerelease=false deprecated=false published=2027-01-01T09:12:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.1-igpu.zip efi_sha256=5875f50c11ee925e674649b1e160e6c99b714269325d8317a8a570b860f03227 -->
- **更新时间 / Published**: `2027-01-01 09:12 +08:00`
- **下载 / Download**: [v1.2.1-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.1-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.1-igpu)
- **EFI Tree SHA-256**: `5875f50c11ee925e674649b1e160e6c99b714269325d8317a8a570b860f03227`

**中文更新日志**：
- **同步主分支 `v1.2.9`：升级 `EFI/OC/Kexts/ThinkBookVPC.kext` 至 [`v1.6.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.0)（SHA-256 `3419f3bf...835b`，100% 洁净室实现，`config.plist` 零改动）— 原生双风扇硬件可控与四重内核安全看门狗**：
  - 仅通过 BIOS 官方 ACPI WMI `GZFD.WMAE`（固件自持 `EC0.LFCM` 锁，绝不直写 EC 端口），启动只读解析 `_WDG` / `WQAB`（实机 `1500–5500 RPM`）与 `WQA9` 读写位；保持 `ECSource = "acpi"` 严格只读契约并修复早启动 `EC0` 竞态，为过温守卫增加 `WMAE` 温度只读双保险；
  - 内置四重硬件保护：`2–15 s` 内核租约看门狗超时自动归还 EC、`kill -9` 客户端断连 `<1 s` 瞬时归还 EC、`IOPM` 休眠/关机同步归还 EC、高温底线（`CPUT ≥ 95°C` / `GPUT ≥ 87°C`）自动写 `0` 交还 EC。
- **同步配套发布 [`ThinkBook 16p G6 Toolbox v3.2.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.0)**（DMG SHA-256 `4411d482...25cb`）：
  - 新增**双风扇自定义温控曲线与一键全速窗口**（静音/均衡/狂暴预设、`3.5°C` 防抖滞回、`tbctl fan` CLI）；
  - 新增**纯用户态 RTX 5060 实时遥测**（核心/显存温度、功耗/上限、频率、P-State、利用率与 VRAM，`tbctl gpu`）；
  - 完整保留 `v1.2.0-igpu` 全部特性（`RembrandtGfx v1.3.0`、Fire Range `1002:13c0`、`WS VRAM Fast-Path` + GTT v2.5、外科手术式 PAT `PA6=WB`、`SSDT-ALIBFix` Rev 2、`ParadePortReset v1.1`、`MtkBtReset v1.1` 与 35.84 MB/s AirDrop TX）。

**English Changelog**:
- **Synced from `main` `v1.2.9`: Upgraded `EFI/OC/Kexts/ThinkBookVPC.kext` to [`v1.6.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.0) (SHA-256 `3419f3bf...835b`, 100% clean-room, zero `config.plist` changes) — Official WMI Dual-Fan Control & 4-Layer Kernel Watchdog**:
  - Uses only Lenovo BIOS official ACPI WMI `GZFD.WMAE` with read-only `_WDG`/`WQAB` (`1500–5500 RPM` on `21U0`) and `WQA9` discovery; keeps `ECSource = "acpi"` strictly read-only, fixes the early-boot `EC0` race, and adds read-only `WMAE` temperature fallback for the overheat guard;
  - 4-layer fail-safe: `2–15 s` kernel lease watchdog timeout, `<1 s` `clientClose()` on crash/`kill -9`, synchronous `IOPM` sleep/shutdown handback, and overheat floor (`CPUT >= 95°C` / `GPUT >= 87°C`).
- **Bundled Companion [`ThinkBook 16p G6 Toolbox v3.2.0`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.2.0)** (DMG SHA-256 `4411d482...25cb`):
  - Adds **Custom Dual-Fan Curve & FullSpeed UI** (`tbctl fan`) and **pure user-space RTX 5060 live telemetry** (`tbctl gpu`);
  - Preserves all `v1.2.0-igpu` features (`RembrandtGfx v1.3.0`, Fire Range `1002:13c0`, `WS VRAM Fast-Path` + GTT v2.5, Surgical PAT `PA6=WB`, `SSDT-ALIBFix` Rev 2, `ParadePortReset v1.1`, `MtkBtReset v1.1`, and 35.84 MB/s AirDrop TX).

### `v1.2.0-igpu`
<!-- tb-efi: tag=v1.2.0-igpu channel=hybrid prerelease=false deprecated=false published=2027-01-01T07:22:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.0-igpu.zip efi_sha256=99a3088e892fbff59e21f4ed8b17875283594ee728ae1434f3457a60d4aa1aa9 -->
- **更新时间 / Published**: `2027-01-01 07:22 +08:00`
- **下载 / Download**: [v1.2.0-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.0-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.0-igpu)
- **EFI Tree SHA-256**: `99a3088e892fbff59e21f4ed8b17875283594ee728ae1434f3457a60d4aa1aa9`

**中文更新日志**：
- **升级 `RembrandtGfx.kext` 至 [`v1.3.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.3.0)（`raphael-610m-gfx@8bb3b05`，SHA-256 `5338a1e1...ae12`，合入 [@Game-5040](https://github.com/Game-5040) / [`gpumux-610m-macos`](https://github.com/Game-5040/gpumux-610m-macos) GPL-2.0 社区贡献）**：
  - **AMD Fire Range 610M（`1002:13c0`，锐龙 9000HX）支持**：与 `1002:164e` 共存零回归；
  - **`WindowServer` VRAM 快速通道叠加 GTT v2.5**（默认开启 `cap=180 MB` + `64 MB` 空闲显存安全底线，opt-out `-rmbnowsvram`）：优先将高频 `WindowServer` 合成热表面留在 VRAM，其余大表面继续走 GTT v2.5（保持 `pool_hits == cpu_zeroes == maps_pruned` 零串图），新增无锁 O(1) 原生显存遥测（`debug.rmb_vram_free_mb`、`debug.rmb_gtt_skip_ws_vram`）及可选 `rmbworkingset`；
  - **息屏真关背光 + DMUB 复位修复 + 可选 `-rmbkeepdsc` + SMU 400 MHz 睡眠降频 + 可选 `rmbqcshim=1`**：清 `BL_PWM_CNTL` + `PANEL_BLON` 保留 `VDD`（100% 兼容 `-rmbprobefloor` 0 格微亮），睡眠自动降频至 `400 MHz` 醒后恢复。
- **升级双卡 PAT 内核补丁为外科手术式 `PA6=WB`（macOS 15.0+ / 26.x）**：
  - 停用原 `Algrey / Zormeister 15.0+`（`PA6=0x07 UC-`），启用 `Surgical | _mtrr_update_action / _pat_init | Fix PAT PA6=WB (keep PA2/3/7 UC) | 15.0+`（`89c081e2ffff00ff81ca000001000f30` → `89c081e2ffff00ff81ca000006000f30`），在加速 610M VRAM/GART 访存的同时保留 `PA2/3/7=UC-/UC` 完整保护 RTX 5060 `NVRM` MMIO。
- 实机冷启终验（macOS 26.7.5 `25G450` / 610M + RTX 5060 NullMoth 3.4.1）：`pool_hits == cpu_zeroes == maps_pruned = 13,401`（差值 `0`）、`rmb_gtt_skip_ws_vram = 58`、`rmb_vram_free_mb = 801 MB`、`alloclarge_fails = 0`，触控板、Wi-Fi 7/蓝牙、240 Hz ProMotion 与 0 格微亮全正常；完整保留 `v1.1.0-igpu` 全部特性（`SSDT-ALIBFix` Rev 2、`ParadePortReset v1.1`、`MtkBtReset v1.1` 等）并配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5.2`**。

**English Changelog**:
- **Upgraded `RembrandtGfx.kext` to [`v1.3.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.3.0) (`raphael-610m-gfx@8bb3b05`, SHA-256 `5338a1e1...ae12`, integrating GPL-2.0 contributions from [@Game-5040](https://github.com/Game-5040) / [`gpumux-610m-macos`](https://github.com/Game-5040/gpumux-610m-macos))**:
  - **AMD Fire Range 610M (`1002:13c0`, Ryzen 9000HX) Support** alongside `1002:164e` with zero regression;
  - **`WindowServer` VRAM Fast-Path Layered Over GTT v2.5** (default ON `cap=180 MB` with `64 MB` free-VRAM safety floor, opt-out `-rmbnowsvram`): keeps hot `WindowServer` compositing surfaces in fast VRAM while routing remaining large surfaces through GTT v2.5 (`pool_hits == cpu_zeroes == maps_pruned`, zero icon corruption) with lock-free O(1) native VRAM telemetry (`debug.rmb_vram_free_mb`, `debug.rmb_gtt_skip_ws_vram`) and opt-in `rmbworkingset`;
  - **True Display-Off Backlight, DMUB Reset Race Fix, Opt-In `-rmbkeepdsc`, SMU 400 MHz Sleep Downclock & Opt-In `rmbqcshim=1`**: cleanly powers off eDP backlight (`BL_PWM_CNTL=0` + `PANEL_BLON=0`, keeping `VDD`) while staying 100% compatible with `-rmbprobefloor`, and drops `rmbmingfxclk` to `400 MHz` during sleep.
- **Upgraded PAT Kernel Patch to Surgical `PA6=WB` (macOS 15.0+ / 26.x, Dual-GPU Safe)**:
  - Disables `Algrey / Zormeister 15.0+` (`PA6=0x07 UC-`) and enables `Surgical | _mtrr_update_action / _pat_init | Fix PAT PA6=WB (keep PA2/3/7 UC) | 15.0+` (`89c081e2ffff00ff81ca000001000f30` → `89c081e2ffff00ff81ca000006000f30`), accelerating 610M VRAM/GART while keeping `PA2/3/7=UC-/UC` intact for RTX 5060 `NVRM` MMIO.
- Cold-boot verified on ThinkBook 16p 2025 (macOS 26.7.5 `25G450`, 610M + RTX 5060 NullMoth 3.4.1): `pool_hits == cpu_zeroes == maps_pruned = 13,401` (0 gap), `rmb_gtt_skip_ws_vram = 58`, `rmb_vram_free_mb = 801 MB`, `alloclarge_fails = 0`; preserves all `v1.1.0-igpu` features (`SSDT-ALIBFix` Rev 2, `ParadePortReset v1.1`, `MtkBtReset v1.1`) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5.2`**.

### `v1.1.0-igpu`
<!-- tb-efi: tag=v1.1.0-igpu channel=hybrid prerelease=false deprecated=false published=2027-01-01T02:56:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.0-igpu.zip efi_sha256=8965e2eb6e52b0b4384433967728e60b9ab9d9db9cf64151ec3d3d0e730e7581 -->
- **更新时间 / Published**: `2027-01-01 02:56 +08:00`
- **下载 / Download**: [v1.1.0-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.0-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.1.0-igpu)
- **EFI Tree SHA-256**: `8965e2eb6e52b0b4384433967728e60b9ab9d9db9cf64151ec3d3d0e730e7581`

**中文更新日志**：
- **重大修复：同步升级 `EFI/OC/ACPI/SSDT-ALIBFix.aml` 至 Rev 2（112 B，SHA-256 `e8236571...01fe`）— 修复从核显分支 OpenCore 启动 Windows 后自动息屏 / 现代待机（S0ix）无响应死机**：
  - 替换原核显分支残留的 52 B Rev 1（对 Windows 固定返回 `0`），改为仅 `If (_OSI ("Darwin"))` 返回 `Zero`、非 Darwin 系统完整转发 `\_SB.XLIB(Arg0, Arg1)`（与 `main` 分支字节码一致），已通过 macOS 启动与 Windows 长时间自动息屏唤醒双向验收。
- **里程碑转正：正式合入 `RembrandtGfx.kext` [`v1.2.1`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.1)（`raphael-610m-gfx@7707f18`，GTT 溢流 v2.5）并默认启用 `rmbgttoverflow=3`**：
  - 同步 CPU 清零 + 缓存刷出（`rmbgttcpuzero=1`）+ 清理孤儿 GPU VA 映射（`rmbgttprunemaps=2`）+ DisplayPipe 扫描保护，512 MB BIOS UMA 实测空闲 VRAM **`2.16 MB → 305.2 MB`**、**`alloclarge_fails = 0`**、`pool_hits == cpu_zeroes == maps_pruned`（差值 `0`）、`gartUsedBytes` 减半至 **`338.5 MB / 6.0 GB`**、0 次 `gpuRestart`、Dock & Apps 100% 零串图。
- 完整保留 `v1.0.9-igpu` 全部特性（`ParadePortReset v1.1` + `MtkBtReset v1.1` + `WTLWirelessBt 05d61fc`、`-rmbprobefloor`、`rmbmingfxclk=1600`、冷启 16 s 隔空投送、35.84 MB/s AirDrop TX、240 Hz + ProMotion 与 RTX 5060 共存），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5.2`**（修复浅色 OpenCore 主题白字看不清）。

**English Changelog**:
- **Critical Fix: Upgraded `EFI/OC/ACPI/SSDT-ALIBFix.aml` to Rev 2 (112 B, SHA-256 `e8236571...01fe`) — Fixes Windows Modern Standby (S0ix) Freeze After Automatic Screen-Off**:
  - Replaces legacy 52-byte Rev 1 (which returned `Zero` to Windows) with `_OSI("Darwin")` gating and `\_SB.XLIB(Arg0, Arg1)` pass-through for non-Darwin OSes (bytecode-identical to `main`); verified on both macOS boot and extended Windows automatic screen-off / wake.
- **Graduated to Stable: `RembrandtGfx.kext` [`v1.2.1`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.1) (`raphael-610m-gfx@7707f18`, GTT Overflow v2.5) with `rmbgttoverflow=3`**:
  - Pooled GTT overflow with synchronous CPU zero/flush (`rmbgttcpuzero=1`), native `IOAccelMemory::pruneOrphanedMappings()` (`rmbgttprunemaps=2`), and DisplayPipe scanout guard — boosting 512 MB UMA free VRAM from **`2.16 MB` to `305.2 MB`** with **`alloclarge_fails = 0`**, `pool_hits == cpu_zeroes == maps_pruned` (0 gap), `gartUsedBytes = 338.5 MB / 6.0 GB`, 0 `gpuRestart`, and 100% clean Dock & Apps icons.
- Preserves all `v1.0.9-igpu` features and bundles **`ThinkBook 16p G6 Toolbox v3.1.5.2`** (fixing white labels on light OpenCore themes).

### `v1.1.0-igpu-beta2`
<!-- tb-efi: tag=v1.1.0-igpu-beta2 channel=hybrid prerelease=true deprecated=false published=2026-12-30T14:52:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.0-igpu-beta2.zip efi_sha256=7c026c65327b5815264a517a3bcdf667e0666741e9c86ff567808577eb1ee649 -->
- **更新时间 / Published**: `2026-12-30 14:52 +08:00`
- **下载 / Download**: [v1.1.0-igpu-beta2.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.0-igpu-beta2.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.1.0-igpu-beta2)
- **EFI Tree SHA-256**: `7c026c65327b5815264a517a3bcdf667e0666741e9c86ff567808577eb1ee649`

**中文更新日志**：
- **升级 `RembrandtGfx.kext` 至 [`v1.2.1`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.1)（`raphael-610m-gfx@7707f18`，SHA-256 `e01539c8...0deb`，GTT 溢流 v2.5）— 彻底根治 `v1.1.0-igpu-beta` 下 Dock 图标偶发串图**：
  - **同步 CPU 清零 + 缓存刷出（`rmbgttcpuzero=1`）**：取代异步 `SDMA0_PAGE` `zeroVidMemory`，命中 `accel+0xb60` 池（`testAllEvent() == true`）返回前立即同步 `bzero` + `flushProcessorCacheForOut()` 并清 `needsZero`，彻底堵住 CPU 路径漏清零缺口与跨引擎竞态；
  - **清理孤儿 GPU VA 映射（`rmbgttprunemaps=2`）**：命中复用池时主动调用原生 `IOAccelMemory::pruneOrphanedMappings()`，保证每次复用拿到全新 `IOAccelMemoryMap` / GPU VA / AMD PTE，同时将 `gartUsedBytes` 压降超一半；
  - **512 MB BIOS UMA 实机冷启终验**：**`pool_hits == cpu_zeroes == maps_pruned`（`26,735 / 26,735`，差值 `0`）**、空闲 VRAM **`305.2 MB / 512 MB`**、**`alloclarge_fails = 0`**、`vramEvictionWaitTime = 0`、`Swap = 0.00M`、SysMem 复用率 **93%**、**`gartUsedBytes = 338.5 MB / 6.0 GB`**、**0 次 `gpuRestart`**，Dock 与 Apps 图标 100% 正常零串图。
- 配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5.2`**（内置 `OpenCanopy Theme Studio v1.0.1`，根治浅色 OpenCore 主题白字看不清 Bug）。

**English Changelog**:
- **Upgraded `RembrandtGfx.kext` to [`v1.2.1`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.1) (`raphael-610m-gfx@7707f18`, SHA-256 `e01539c8...0deb`, GTT Overflow v2.5) — Eliminates Residual Dock / App Icon Corruption**:
  - **Synchronous CPU Zero + Cache Flush (`rmbgttcpuzero=1`)**: Synchronously zeroes and flushes pooled `IOAccelSysMemory` immediately upon `accel+0xb60` hit (`testAllEvent() == true`), closing CPU-access zeroing leaks and async `SDMA0_PAGE` races;
  - **Orphaned GPU Mapping Pruning (`rmbgttprunemaps=2`)**: Calls native `IOAccelMemory::pruneOrphanedMappings()` on every pool hit for fresh `IOAccelMemoryMap` / GPU VA / AMD PTEs while halving `gartUsedBytes`;
  - **Cold-Boot Verified on 512 MB UMA**: **`pool_hits == cpu_zeroes == maps_pruned` (`26,735 / 26,735`, 0 gap)**, **`vramFreeBytes = 305.2 MB / 512 MB`**, **`alloclarge_fails = 0`**, `vramEvictionWaitTime = 0`, `Swap = 0.00M`, 93% SysMem reuse rate, **`gartUsedBytes = 338.5 MB / 6.0 GB`**, **0 `gpuRestart`**, and 100% clean Dock & Apps icons.
- Bundles **`ThinkBook 16p G6 Toolbox v3.1.5.2`** (with embedded `OpenCanopy Theme Studio v1.0.1`, fixing white labels on light OpenCore themes).

### `v1.1.0-igpu-beta`
<!-- tb-efi: tag=v1.1.0-igpu-beta channel=hybrid prerelease=true deprecated=false published=2026-12-29T22:05:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.0-igpu-beta.zip efi_sha256=f26a9fca213271534388c4d9f4466835d626e00493bd3bc5b5239b4ae00ea088 -->
- **更新时间 / Published**: `2026-12-29 22:05 +08:00`
- **下载 / Download**: [v1.1.0-igpu-beta.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.0-igpu-beta.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.1.0-igpu-beta)
- **EFI Tree SHA-256**: `f26a9fca213271534388c4d9f4466835d626e00493bd3bc5b5239b4ae00ea088`

**中文更新日志**：
- **重大里程碑：升级 `RembrandtGfx.kext` 至 [`v1.2.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.0)（`raphael-610m-gfx@41ddf07`，SHA-256 `08e9910c...191f`）并开启 `rmbgttoverflow=3` — 512 MB 小 UMA 驱动级池化 GTT 溢流彻底击穿显存墙**：
  - **O(1) 池化 GTT 溢流与扫描保护**：拦截 610M 专属 `IOAccelResource2::allocMemory`（零影响 RTX 5060），将非直扫 `0x40` 纹理与 App 窗口 `0xc0` `IOSurface` 路由至苹果原生 `orphanedReusableSysMemoryPool`（严格对齐 `0x363`/`0x33`、`wire=true` 与 `accel->0x380` 事件合并），并通过 `AMDHWDisplay::getDisplayPipeTransactionFlip` 保护扫描输出帧缓冲；
  - **硬件 DMA/UBM `wrapZeroVidMemory` 清零**：针对苹果原生 `zeroVidMemory` 跳过 `IOAccelSysMemory` 清零导致的复用脏页串图，挂钩并触发 AMD 硬件 `doFill` 清零（保护 `mem+0x140` 事件字段，保留 `debug.rmb_gtt_gpuzero=0` 实时开关）；
  - **512 MB BIOS UMA 实机冷启终验**：空闲 VRAM 从 **`2.16 MB` 暴增至 `305.2 MB`**（释放 60%）、**`debug.rmb_alloclarge_fails = 0`**（此前 10 万～104 万+）、`vramEvictionWaitTime = 0`、`Swap = 0`、路由 73,873 资源（110.9 GB）且 SysMem 复用率 **95%**，Apps/Dock 零串图秒出、多开窗口动画顺滑流畅、零 `gpuRestart` / WATCHDOG。
- 完整保留 `v1.0.9-igpu` 全部特性（`ParadePortReset v1.1` + `MtkBtReset v1.1` + `WTLWirelessBt 05d61fc` 双向热重启双保险、`-rmbprobefloor`、`rmbmingfxclk=1600`、冷启 16 s 隔空投送、35.84 MB/s AirDrop TX、240 Hz + ProMotion 与 RTX 5060 共存），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5.1`**。

**English Changelog**:
- **Major Milestone: Upgraded `RembrandtGfx.kext` to [`v1.2.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.0) (`raphael-610m-gfx@41ddf07`, SHA-256 `08e9910c...191f`) with `rmbgttoverflow=3` — Breaks Through the 512 MB BIOS UMA Wall**:
  - **O(1) Pooled GTT Overflow & DisplayPipe Guard**: Hooks `IOAccelResource2::allocMemory` strictly for 610M (zero impact on RTX 5060) to route eligible `0x40` textures and non-scanout `0xc0` App `IOSurface`s into Apple's native `orphanedReusableSysMemoryPool` (aligned with native `0x363`/`0x33`, `wire=true`, `accel->0x380` event merging), while guarding active scanout framebuffers via `AMDHWDisplay::getDisplayPipeTransactionFlip`;
  - **Hardware DMA/UBM `wrapZeroVidMemory` Clear**: Fixes stale icon textures by invoking AMD hardware `doFill` zeroing on pooled `IOAccelSysMemory` (preserving `mem+0x140` event fields; live toggle `debug.rmb_gtt_gpuzero=0`);
  - **Cold-Boot Verified on 512 MB UMA**: Free VRAM jumps from **`2.16 MB` to `305.2 MB`** (60% free), **`debug.rmb_alloclarge_fails = 0`** (down from 100k–1M+), `vramEvictionWaitTime = 0`, `Swap = 0`, 95% SysMem reuse rate across 73,873 routed resources (110.9 GB), zero Apps/Dock icon corruption, smooth multi-window animations, zero `gpuRestart` / WATCHDOG.
- Preserves all `v1.0.9-igpu` features (`ParadePortReset v1.1` + `MtkBtReset v1.1` + `WTLWirelessBt 05d61fc`, `-rmbprobefloor`, `rmbmingfxclk=1600`, 16 s cold-boot AirDrop, 35.84 MB/s AirDrop TX, 240 Hz + ProMotion & RTX 5060 coexistence) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5.1`**.

### `v1.0.9-igpu`
<!-- tb-efi: tag=v1.0.9-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-28T21:35:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.9-igpu.zip efi_sha256=0c70378df34de8b92ed7d466b57d31e1756f57bdfd7dcfb3381b3f169a300b95 -->
- **更新时间 / Published**: `2026-12-28 21:35 +08:00`
- **下载 / Download**: [v1.0.9-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.9-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.9-igpu)
- **EFI Tree SHA-256**: `0c70378df34de8b92ed7d466b57d31e1756f57bdfd7dcfb3381b3f169a300b95`

**中文更新日志**：
- **同步主分支 `v1.2.8` 双系统双向热重启 USB 与蓝牙双保险根治三件套**：
  - **新增 `ParadePortReset.efi` v1.1（`Scripts/ParadePortReset/`，SHA-256 `885669a0...ea0f`）**：排在 `MtkBtReset.efi` 前运行，通过 `XHC1` 对 Parade 双半体 Hub（`1DA0:5511` SS + `1DA0:55A1` HS）外部 Port 1 执行同步 300 ms 独立 VBUS 断电重启（自动跳过从 `XHC1` U 盘启动，绝不触碰接收器与蓝牙），双向热重启彻底消除外接 U 盘 `SET_ADDRESS_FAILURE`（`AddressFailure = 0`）；
  - **升级 `MtkBtReset.efi` 至 v1.1（`Scripts/MtkBtReset/`，SHA-256 `83739108...80d3`）**：未命中 `0489:E111` 时主动 `ConnectController(XHC1, Recursive=TRUE)` 强制枚举并重试，彻底消除懒枚举漏复位；
  - **升级 `WTLWirelessBt.kext`（[`Yangcheng811/WTLWireless@05d61fc`](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop)，SHA-256 `3913ae22...7586`）**：新增内核级脏 RAM CONNV3 软复位自愈与激活后强制 `HCI 0x1001` 真实探活，彻底杜绝混合固件死锁。
- 完整保留 `v1.0.8-igpu` 全部特性（`RembrandtGfx v1.1.0` 纯 EFI 核显最低亮度修复 `-rmbprobefloor` + SMU `rmbmingfxclk=1600`、冷启 16 s 隔空投送、35.84 MB/s AirDrop TX、`-mtkbtaltmac`、`SetApfsTrimTimeout = 0`、240 Hz + ProMotion 与 RTX 5060 共存），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5.2`**。

**English Changelog**:
- **Synced Bidirectional Warm-Reboot USB & Bluetooth Dual-Guard Fixes from `v1.2.8`**:
  - **Added `ParadePortReset.efi` v1.1 (`Scripts/ParadePortReset/`, SHA-256 `885669a0...ea0f`)**: Performs synchronized 300 ms per-port VBUS power-cycling on Parade dual-half Hub (`1DA0:5511` SS + `1DA0:55A1` HS) Port 1 ahead of `MtkBtReset.efi` (auto-skips if booting OpenCore from `XHC1`, never disturbs shared receiver/BT), eliminating bidirectional warm-reboot `SET_ADDRESS_FAILURE` (`AddressFailure = 0`);
  - **Upgraded `MtkBtReset.efi` to v1.1 (`Scripts/MtkBtReset/`, SHA-256 `83739108...80d3`)**: Actively invokes `ConnectController(XHC1, Recursive=TRUE)` with retries when BIOS lazy enumeration hides `0489:E111`;
  - **Upgraded `WTLWirelessBt.kext` ([`Yangcheng811/WTLWireless@05d61fc`](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop), SHA-256 `3913ae22...7586`)**: Adds kernel-level dirty-RAM CONNV3 self-healing and mandatory post-`FUNC_CTRL` `HCI 0x1001` liveness verification.
- Preserves all `v1.0.8-igpu` features (`RembrandtGfx v1.1.0` `-rmbprobefloor` pure-EFI min-brightness fix + `rmbmingfxclk=1600`, 16 s cold-boot AirDrop, 35.84 MB/s AirDrop TX, `-mtkbtaltmac`, `SetApfsTrimTimeout = 0`, 240 Hz + ProMotion & RTX 5060 coexistence) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5.2`**.

### `v1.0.8-igpu`
<!-- tb-efi: tag=v1.0.8-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-27T23:58:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.8-igpu.zip efi_sha256=a5562084a469feeb3150bd801e1bcc62c6dcf0c14d06058562be297dff5ab25d -->
- **更新时间 / Published**: `2026-12-27 23:58 +08:00`
- **下载 / Download**: [v1.0.8-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.8-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.8-igpu)
- **EFI Tree SHA-256**: `a5562084a469feeb3150bd801e1bcc62c6dcf0c14d06058562be297dff5ab25d`

**中文更新日志**：
- **升级 `RembrandtGfx.kext` 至 [`v1.1.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.1.0)（`raphael-610m-gfx@ec34d7e`）— 纯 EFI 根治核显最低亮度黑屏 + SMU 锁底频流畅度优化**：
  - **纯 EFI 修复最低亮度黑屏（`-rmbprobefloor`，CSOT `0e77:1659` 专属）**：查明 0 格「黑屏但背光未熄」根因为 `CoreDisplay` 写 `brightness-probe = 0` → `linear-brightness-probe = 6590` → 归一化 `0` → `SetLinearBrightness(0)` 压黑像素。现仅在面板 `0e77:1659` 且活动视频流开启、非关屏/非断电时将 `brightness-probe 0 -> 1`（`7405` / `0.013826`），冷启动实机验收 **0 格微亮不黑屏、滑块无闪黑/回跳、零用户态常驻依赖**，不屏蔽任何 `BL_OFF` / DPMS / 睡眠断电指令；
  - **SMU 13.0.5 `GFXCLK` 底频优化（`rmbmingfxclk=1600`）**：新增 `PPSMC_MSG_SetSoftMinGfxclk` / `GetGfxclkFrequency` 控制接口与开机参数 `rmbmingfxclk=1600`，消除 610M 空载 `600 MHz` 爬频延迟，轻中度桌面交互流畅度明显提升（可通过 `sysctl debug.rmb_gfxclk` / `debug.rmb_min_gfxclk` 实时查看与调节）；
  - **小 UMA 显存诊断与默认关闭的实验性 GTT 溢流钩子**：暴露 `debug.rmb_alloclow_*` / `debug.rmb_alloclarge_*` 计数并预置默认关闭（`debug.rmb_gttoverflow=0`）的 `IOAccelResource2::allocMemory` 实验性研究钩子（零副作用）。
- 完整保留 `v1.0.7.1-igpu` 全部特性（冷启 16 s iPhone 隔空投送秒发现、35.84 MB/s AirDrop TX、`-mtkbtaltmac`、`MtkBtReset.efi`、`SetApfsTrimTimeout = 0`、240 Hz + ProMotion、关于本机双卡显示与 RTX 5060 共存），配套附带 **`ThinkBook 16p G6 Toolbox v3.1.5.1`**（原生 `URLSession` 下载管线防断流卡死 + 实时进度条与取消按钮）。

**English Changelog**:
- **Updated `RembrandtGfx.kext` to [`v1.1.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.1.0) (`raphael-610m-gfx@ec34d7e`) — Pure-EFI Minimum Brightness Fix & SMU `GFXCLK` Floor**:
  - **Pure-EFI Minimum Brightness Blackout Fix (`-rmbprobefloor`, CSOT `0e77:1659`)**: Root-caused 0-step blackout (backlight lit, pixels dimmed to black) to `CoreDisplay` writing `brightness-probe = 0` → `linear-brightness-probe = 6590` → normalized `0` → `SetLinearBrightness(0)`. Clamps `brightness-probe 0 -> 1` (`7405` / linear `0.013826`) strictly for panel `0e77:1659` only while the video stream is active and no power-off is pending — cold-boot verified dimly visible at 0 with zero slider flicker, zero user-space daemons, and zero interference with display sleep/DPMS/shutdown;
  - **SMU 13.0.5 `GFXCLK` Floor (`rmbmingfxclk=1600`)**: Adds `PPSMC_MSG_SetSoftMinGfxclk` / `GetGfxclkFrequency` and sets `rmbmingfxclk=1600` at boot to eliminate 610M's `600 MHz` idle ramp-up lag, noticeably improving desktop responsiveness (`sysctl debug.rmb_gfxclk` / `debug.rmb_min_gfxclk`);
  - **Small-UMA Telemetry & Opt-In GTT Overflow Hook**: Adds `debug.rmb_alloclow_*` / `debug.rmb_alloclarge_*` telemetry and an off-by-default (`debug.rmb_gttoverflow=0`) `IOAccelResource2::allocMemory` research hook with zero side effects.
- Preserves all `v1.0.7.1-igpu` features (16 s cold-boot AirDrop discovery, 35.84 MB/s AirDrop TX, `-mtkbtaltmac`, `MtkBtReset.efi`, `SetApfsTrimTimeout = 0`, 240 Hz + ProMotion, dual-GPU About This Mac & RTX 5060 coexistence) and bundles **`ThinkBook 16p G6 Toolbox v3.1.5.1`**.

### `v1.0.7.1-igpu`
<!-- tb-efi: tag=v1.0.7.1-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-26T16:18:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.7.1-igpu.zip efi_sha256=fa156394a0e009a465db0580deda24926ed064bdf68ccae9d883c2ec569704b6 -->
- **更新时间 / Published**: `2026-12-26 16:18 +08:00`
- **下载 / Download**: [v1.0.7.1-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.7.1-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.7.1-igpu)
- **EFI Tree SHA-256**: `fa156394a0e009a465db0580deda24926ed064bdf68ccae9d883c2ec569704b6`

**中文更新日志**：
- **同步主分支 `v1.2.7.1` 升级 `BTLEAdvFixup.kext` v0.9.13（[`ForbiddenItlwm@39c2597`](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv)）与 `SetApfsTrimTimeout = 0`**：
  - 新增 `hasBluetoothInterfaceSignature()` 严格校验 USB Bluetooth HCI 三元组 `E0 01 01`，彻底排除内置 AzureWave 摄像头（`13D3:54BF`）误匹配清空蓝牙 RPA，**冷重启开机 16 秒即在「仅限联系人」下被 iPhone 隔空投送秒发现**（`BTLEAdvFallbackAddresses` 归零），并在 `0x2005` 前后暂停/恢复 LE 扫描消除 15 分钟轮换 `STATUS 712`；
  - 将 `Kernel -> Quirks -> SetApfsTrimTimeout` 由 `-1` 设为 **`0`**，每次开机立省 ~22.5 秒 APFS TRIM 阻塞耗时（不影响运行期正常 TRIM）。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）+ NullMoth v3.4.1（RTX 5060）双显卡共存、`v1.2.7` AirDrop TX 35.84 MB/s 45× 提速、`-mtkbtaltmac`、`MtkBtReset.efi`、`ThinkBookVPC` v1.5.0（`Fn + Q`）与 **`ThinkBook 16p G6 Toolbox v3.1.5.1`**（原生 `URLSession` 下载管线防断流卡死 + 实时进度条与取消按钮）。

**English Changelog**:
- **Synced `BTLEAdvFixup.kext` v0.9.13 ([`ForbiddenItlwm@39c2597`](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv)) & `SetApfsTrimTimeout = 0` from `v1.2.7.1`**:
  - Added `hasBluetoothInterfaceSignature()` (`E0 01 01` USB BT HCI triplet check) preventing built-in AzureWave webcam (`13D3:54BF`) false-matching from wiping Bluetooth RPAs—enabling **16 s cold-boot iPhone AirDrop discovery under Contacts Only** (`BTLEAdvFallbackAddresses = 0`)—plus spec-compliant LE scan pause/resume around `0x2005`;
  - Set `Kernel -> Quirks -> SetApfsTrimTimeout = 0` to eliminate the ~22.5 s boot-time APFS TRIM stall without affecting runtime TRIM.
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M 240 Hz / ProMotion) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence, `v1.2.7` 35.84 MB/s AirDrop TX, `-mtkbtaltmac`, `MtkBtReset.efi`, `ThinkBookVPC` v1.5.0 (`Fn + Q`), and bundled **`ThinkBook 16p G6 Toolbox v3.1.5.1`** (native `URLSession` downloader with stall watchdog, live progress bar & cancel button).

### `v1.0.7-igpu`
<!-- tb-efi: tag=v1.0.7-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-26T14:16:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.7-igpu.zip efi_sha256=7850403f44201f0d7d6aa792b898abc1d6064a8d8835f5f6db38c0f96156e604 -->
- **更新时间 / Published**: `2026-12-26 14:16 +08:00`
- **下载 / Download**: [v1.0.7-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.7-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.7-igpu)
- **EFI Tree SHA-256**: `7850403f44201f0d7d6aa792b898abc1d6064a8d8835f5f6db38c0f96156e604`

**中文更新日志**：
- **同步主分支 `v1.2.7` 升级 `WTLWireless.kext`（`tahoe-awdl-airdrop@97eeadb`）— Mac → iPhone 隔空投送（AirDrop TX）45× 提速**：解锁 VHT 80 MHz 2×2 MCS 9 LWTBL + `MtkAwdlBurstDetector`（1500 ms 连续突发 ROC + 2 级 `tierCap` + 零在途归位 `en0`）+ `en0` 离信道干净 `MTK_TX_STALL` 清零 `MtkW6TxLostFree` + 128 包严格 FIFO 批量提交与 `DELBA` 防锁死修复；实测异信道共存下 `Mac → iPhone` 从 **`~0.8 MB/s` 跃升至 `35.84 MB/s`（243,276 QUIC 包 0 丢包/0 重传，`bw80 = 99.8%`）**，`config.plist` 零改动。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）+ NullMoth v3.4.1（RTX 5060）双显卡共存、`-mtkbtaltmac` 双系统蓝牙 MAC 隔离、`MtkBtReset.efi` 双向热重启蓝牙根治、26.7.5+ Darwin 25 泛化 ABI、原生 WPA3-SAE 5 GHz 热点、`ThinkBookVPC` v1.5.0（`Fn + Q`）与 **`ThinkBook 16p G6 Toolbox v3.1.5`**。

**English Changelog**:
- **Synced `WTLWireless.kext` (`tahoe-awdl-airdrop@97eeadb`) from `v1.2.7` — 45× Mac → iPhone AirDrop TX Speedup**: unlocks VHT 80 MHz 2×2 MCS 9 LWTBL + `MtkAwdlBurstDetector` (1500 ms continuous burst ROC + 2-tier `tierCap` + zero-in-flight `en0` return) + clean `en0` off-channel `MTK_TX_STALL` eliminating `MtkW6TxLostFree` + 128-packet strict FIFO batching & `DELBA` lockout fix; verified jumping from **`~0.8 MB/s` to `35.84 MB/s` sustained** (`0 lost / 0 retransmitted` across 243,276 QUIC packets, `bw80 = 99.8%`), no `config.plist` changes required.
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M 240 Hz / ProMotion) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence, `-mtkbtaltmac` dual-boot BT MAC isolation, `MtkBtReset.efi`, 26.7.5+ Darwin 25 Wi-Fi ABI, native WPA3-SAE 5 GHz hotspot, `ThinkBookVPC` v1.5.0 (`Fn + Q`), and bundled **`ThinkBook 16p G6 Toolbox v3.1.5`**.

### `v1.0.6.1-igpu`
<!-- tb-efi: tag=v1.0.6.1-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-26T02:18:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.6.1-igpu.zip efi_sha256=b74dd4b4785e7fc23d32ed0942fdeb45bc00e8fdf30c819f1d3318c9f42941dc -->
- **更新时间 / Published**: `2026-12-26 02:18 +08:00`
- **下载 / Download**: [v1.0.6.1-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.6.1-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.6.1-igpu)
- **EFI Tree SHA-256**: `b74dd4b4785e7fc23d32ed0942fdeb45bc00e8fdf30c819f1d3318c9f42941dc`

**中文更新日志**：
- **同步主分支 `v1.2.6.1` 升级 `WTLWireless.kext`（`tahoe-awdl-airdrop@08a7f78`）并默认启用 `-mtkbtaltmac`**：通过 MediaTek 纯内存 Vendor HCI `0xFC1A` 将 macOS 蓝牙 MAC 尾字节 `+1`（不写 eFuse），配合 `MtkBtReset.efi` 在重启进 Windows 时自动恢复原厂 MAC，**彻底实现 Windows ↔ macOS 双系统蓝牙 MAC 隔离，根治 AirPods iCloud MagicPairing 跨重启密钥互踢与普通蓝牙外设双系统免重配**（无需隔离可随时移除 `-mtkbtaltmac` 或设 `mtkbtaltmac=0`；首次升级后非 iCloud macOS 蓝牙外设重配一次即可）。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）+ NullMoth v3.4.1（RTX 5060）双显卡共存、`MtkBtReset.efi` 双向热重启蓝牙根治、`v1.2.5.1` AWDL 组播加固、面向 26.7.5+ 的 Darwin 25 泛化 ABI、原生 WPA3-SAE 5 GHz 热点、`ThinkBookVPC` v1.5.0（`Fn + Q`）与 **`ThinkBook 16p G6 Toolbox v3.1.5`**。

**English Changelog**:
- **Synced `WTLWireless.kext` (`tahoe-awdl-airdrop@08a7f78`) & `-mtkbtaltmac` from `v1.2.6.1`**: uses MediaTek's RAM-only Vendor HCI `0xFC1A` (zero eFuse writes) to offset the macOS Bluetooth MAC LSB by `+1`, pairing with `MtkBtReset.efi` (which restores factory MAC on Windows reboot) for **permanent dual-boot Bluetooth MAC isolation—eliminating AirPods iCloud MagicPairing collisions and dual-boot peripheral re-pairing** (opt out anytime by removing `-mtkbtaltmac` or setting `mtkbtaltmac=0`; re-pair existing non-iCloud macOS peripherals once).
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M 240 Hz / ProMotion) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence, `MtkBtReset.efi`, AWDL multicast hardening, future-proof Darwin 25 Wi-Fi ABI for 26.7.5+, native WPA3-SAE 5 GHz hotspot, `ThinkBookVPC` v1.5.0 (`Fn + Q`), and bundled **`ThinkBook 16p G6 Toolbox v3.1.5`**.

### `v1.0.6-igpu`
<!-- tb-efi: tag=v1.0.6-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-26T01:45:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.6-igpu.zip efi_sha256=26ac029cd1f34147611662d2dd043ac353c6f1879c4ca494778f519aa74664c6 -->
- **更新时间 / Published**: `2026-12-26 01:45 +08:00`
- **下载 / Download**: [v1.0.6-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.6-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.6-igpu)
- **EFI Tree SHA-256**: `26ac029cd1f34147611662d2dd043ac353c6f1879c4ca494778f519aa74664c6`

**中文更新日志**：
- **同步主分支 `v1.2.6` 新增自研 OpenCore UEFI 预引导驱动 `MtkBtReset.efi`（28 KB，源码见 `Scripts/MtkBtReset/`）**：在每次经 OpenCore 启动 macOS 或 Windows 前，对 MediaTek MT7925 (`0489:E111`) 执行 CONNV3 蓝牙子系统硬件软复位 + `UsbPortReset()`，**彻底根治 Windows ↔ macOS 双向热重启蓝牙掉驱动 / Windows Code 43 黄色叹号 / macOS EP0 死锁**（无需冷关机，纯易失内存日志零闪存写入，零影响 Wi-Fi 7 与同 Hub USB 外设；若启用 UEFI 安全启动请一并自签 `MtkBtReset.efi`）。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）+ NullMoth v3.4.1（RTX 5060）双显卡共存、`v1.2.5.1` AWDL 组播发送加固、面向 26.7.5+ 的 Darwin 25 泛化 ABI 校验、原生 WPA3-SAE 5 GHz 热点、冷启动 AWDL/BLE 修复、`ThinkBookVPC` v1.5.0（`Fn + Q`）与 **`ThinkBook 16p G6 Toolbox v3.1.5`**。

**English Changelog**:
- **Synced OpenCore UEFI Pre-Boot Driver `MtkBtReset.efi` (28 KB, full source in `Scripts/MtkBtReset/`) from `v1.2.6`**: performs a CONNV3 Bluetooth-only hardware subsystem reset + `UsbPortReset()` on MediaTek MT7925 (`0489:E111`) before either macOS or Windows boots, **eliminating bidirectional Windows ↔ macOS warm-reboot Bluetooth dropouts, Windows Code 43/10 errors, and macOS EP0 deadlocks** (no cold power-off needed, volatile RAM-only diagnostics with zero flash wear, zero Wi-Fi 7 / USB regression; sign `MtkBtReset.efi` too if using UEFI Secure Boot).
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M 240 Hz / ProMotion) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence, `v1.2.5.1` AWDL multicast hardening, future-proof Darwin 25 Wi-Fi ABI for 26.7.5+, native WPA3-SAE 5 GHz hotspot & cold-boot fixes, `ThinkBookVPC` v1.5.0 (`Fn + Q`), and bundled **`ThinkBook 16p G6 Toolbox v3.1.5`**.

### `v1.0.5.1-igpu`
<!-- tb-efi: tag=v1.0.5.1-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-25T09:38:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.5.1-igpu.zip efi_sha256=5bbf248f0debad4b6fec45e49d6e5c6ed0189ef743391c989fe15f1318dbb61e -->
- **更新时间 / Published**: `2026-12-25 09:38 +08:00`
- **下载 / Download**: [v1.0.5.1-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.5.1-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.5.1-igpu)
- **EFI Tree SHA-256**: `5bbf248f0debad4b6fec45e49d6e5c6ed0189ef743391c989fe15f1318dbb61e`

**中文更新日志**：
- **同步主分支 `v1.2.5.1` 升级 `WTLWireless.kext`（`tahoe-awdl-airdrop@153e241`）**：新增 `26 ms` ROC 尾段保护与 4 槽 `+12 ms` 组播重试环（`MtkAwdlMcast`），防止无 ACK 的 mDNS 组播公告（`ff02::fb`）在 post-EAW 尾部丢失，显著提升 iPhone 首次隔空投送发现命中率（无需修改 `config.plist`）。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）+ NullMoth v3.4.1（RTX 5060）双显卡共存、`v1.2.5` 面向 26.7.5+ 的 Darwin 25 泛化 ABI 校验、原生 WPA3-SAE 5 GHz 热点、冷启动 AWDL/BLE 修复、`ThinkBookVPC` v1.5.0（`Fn + Q`）与 **`ThinkBook 16p G6 Toolbox v3.1.5`**。

**English Changelog**:
- **Synced `WTLWireless.kext` (`tahoe-awdl-airdrop@153e241`) from `v1.2.5.1`**: adds `26 ms` ROC tail-guard and 4-slot `+12 ms` multicast retry ring (`MtkAwdlMcast`), preventing no-ACK mDNS discovery frames (`ff02::fb`) from dropping in the post-EAW tail for reliable first-try iPhone AirDrop discovery (no `config.plist` edits needed).
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M 240 Hz / ProMotion) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence, future-proof Darwin 25 Wi-Fi ABI for 26.7.5+, native WPA3-SAE 5 GHz hotspot & cold-boot fixes, `ThinkBookVPC` v1.5.0 (`Fn + Q`), and bundled **`ThinkBook 16p G6 Toolbox v3.1.5`**.

### `v1.0.5-igpu`
<!-- tb-efi: tag=v1.0.5-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-25T09:00:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.5-igpu.zip efi_sha256=864c1520f060abfc277eed2cd8b278b4bf8ca31d8c571ce872e7500f2d5d0724 -->
- **更新时间 / Published**: `2026-12-25 09:00 +08:00`
- **下载 / Download**: [v1.0.5-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.5-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.5-igpu)
- **EFI Tree SHA-256**: `864c1520f060abfc277eed2cd8b278b4bf8ca31d8c571ce872e7500f2d5d0724`

**中文更新日志**：
- **同步主分支 `v1.2.5` 升级 `WTLWireless.kext`（`tahoe-awdl-airdrop@6890f6b`）**：解除精确 XNU 构建号白名单，改为同代 `Darwin Kernel Version 25.` + 实时 15 类 `OSMetaClass::getClassSize()` 安全校验，全面兼容 **macOS Tahoe 26.7.5 (`25G450`)** 及全部后续 26.x 安全更新（无需修改 `config.plist`；类布局若变更仍安全回退以太网模式）。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）+ NullMoth v3.4.1（RTX 5060）双显卡共存、`WTLWireless` 原生 WPA3-SAE 5 GHz 热点与冷启动扫描优化、`BTLEAdvFixup` v0.9.13（`3eaf268`）、`ThinkBookVPC` v1.5.0（`Fn + Q`）与 **`ThinkBook 16p G6 Toolbox v3.1.3.1`**。

**English Changelog**:
- **Synced `WTLWireless.kext` (`tahoe-awdl-airdrop@6890f6b`) from `v1.2.5`**: replaces strict exact-XNU build allow-listing with same-generation `Darwin Kernel Version 25.` + live 15-class `OSMetaClass::getClassSize()` verification, verified on **macOS Tahoe 26.7.5 (`25G450`)** and future-proofed for all subsequent 26.x security updates (no `config.plist` changes required).
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M 240 Hz / ProMotion) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence, native WPA3-SAE 5 GHz hotspot & cold-boot fixes, `BTLEAdvFixup` v0.9.13 (`3eaf268`), `ThinkBookVPC` v1.5.0 (`Fn + Q`), and bundled **`ThinkBook 16p G6 Toolbox v3.1.3.1`**.

### `v1.0.4-igpu`
<!-- tb-efi: tag=v1.0.4-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-24T23:10:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.4-igpu.zip efi_sha256=034542c2b2c06db58326f6354bd0162733b74687351117c0e7d5a78be52c06d6 -->
- **更新时间 / Published**: `2026-12-24 23:10 +08:00`
- **下载 / Download**: [v1.0.4-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.4-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.4-igpu)
- **EFI Tree SHA-256**: `034542c2b2c06db58326f6354bd0162733b74687351117c0e7d5a78be52c06d6`

**中文更新日志**：
- **同步主分支 `v1.2.4` 全部 MT7925 无线与蓝牙里程碑升级**：
  - 升级 **`WTLWireless.kext`（`tahoe-awdl-airdrop@c2b4a4f`）**：原生 **WPA3-SAE (H2E + H&P) + PMF (802.11w BIP-CMAC-128)** 与 **Apple Device IE**，彻底打通 **iPhone 5 GHz 个人热点（免开「最大兼容性」，ch 149 / 80 MHz VHT 2-stream 一次直连）**；新增按需信道扫描 `scan_ex` 根治冷启动 112 秒扫描风暴（开机 5 s 即 `awdl0 peers:1`），并集成内核 ABBA 死锁与失效 BSSID 淘汰修复；
  - 升级 **`BTLEAdvFixup.kext` v0.9.13（`mt7925-btleadv@3eaf268`）**：新增 LE Initiating（`0x200D/0x2043`）暂停恢复与 IRK 规范扫描控制，彻底根除冷启动 `STATUS 712`，默认安全启用 `-btleadvirklist`，冷重启登录后 0.7 s 发现 iPhone 热点。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）+ NullMoth v3.4.1（RTX 5060）双显卡共存、`ThinkBookVPC.kext` v1.5.0（`Fn + Q`）与 **`ThinkBook 16p G6 Toolbox v3.1.3.1`**。

**English Changelog**:
- **Synced all MT7925 Wi-Fi & Bluetooth milestones from `v1.2.4`**:
  - Updated **`WTLWireless.kext` (`tahoe-awdl-airdrop@c2b4a4f`)**: native **WPA3-SAE (H2E + H&P) + PMF (802.11w BIP-CMAC-128)** and **Apple Device IE**, unlocking **5 GHz iPhone Personal Hotspot with Maximize Compatibility OFF**; added `scan_ex` channel-list scanning eliminating cold-boot AWDL starvation (`peers:1` in 5 s), plus workloop ABBA deadlock and stale BSSID eviction fixes;
  - Updated **`BTLEAdvFixup.kext` v0.9.13 (`mt7925-btleadv@3eaf268`)**: spec-compliant scan/adv/LE-initiating (`0x200D/0x2043`) pause/resume around MT7925 IRK updates, eliminating cold-boot `STATUS 712` with `-btleadvirklist` safely enabled by default (0.7 s hotspot discovery on cold boot).
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M 240 Hz / ProMotion) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence, `ThinkBookVPC.kext` v1.5.0 (`Fn + Q`), and bundled **`ThinkBook 16p G6 Toolbox v3.1.3.1`**.

### `v1.0.4-igpu-beta2`
<!-- tb-efi: tag=v1.0.4-igpu-beta2 channel=hybrid prerelease=true deprecated=false published=2026-12-24T21:40:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.4-igpu-beta2.zip efi_sha256=d8a1403310d896f6b412b41f95d66f4e5a7e7badb0d917b7e98936aa11425f01 -->
- **更新时间 / Published**: `2026-12-24 21:40 +08:00` · **测试版 / Beta**
- **下载 / Download**: [v1.0.4-igpu-beta2.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.4-igpu-beta2.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.4-igpu-beta2)
- **EFI Tree SHA-256**: `d8a1403310d896f6b412b41f95d66f4e5a7e7badb0d917b7e98936aa11425f01`

**中文更新日志**：
- 同步主分支 `v1.2.4-beta2` 升级 **`WTLWireless.kext`（`tahoe-awdl-airdrop@a839056`）**：实现原生 **WPA3-SAE (H2E + H&P) + PMF (802.11w BIP-CMAC-128)** 与 **Apple Device IE**，彻底打通 **iPhone 5 GHz 个人热点（无需再开启「最大兼容性」，ch 149 / 80 MHz VHT 2-stream 一次直连）**，默认启用（`mtkwpa3=1`，无需修改 `config.plist`）。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）+ NullMoth v3.4.1（RTX 5060）双显卡共存、`BTLEAdvFixup.kext` v0.9.13（`-btleadvirklist` 修复）与 **`ThinkBook 16p G6 Toolbox v3.1.3.1`**。

**English Changelog**:
- Synced **`WTLWireless.kext` (`tahoe-awdl-airdrop@a839056`)** from `v1.2.4-beta2`: native **WPA3-SAE (H2E + H&P) + PMF (802.11w BIP-CMAC-128)** and **Apple Device IE**, unlocking **5 GHz iPhone Personal Hotspot with Maximize Compatibility OFF** (ch 149 / 80 MHz VHT 2-stream; enabled by default via `mtkwpa3=1`, no `config.plist` changes required).
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence, `BTLEAdvFixup.kext` v0.9.13 (`-btleadvirklist` fix), and bundled **`ThinkBook 16p G6 Toolbox v3.1.3.1`**.

### `v1.0.4-igpu-beta`
<!-- tb-efi: tag=v1.0.4-igpu-beta channel=hybrid prerelease=true deprecated=false published=2026-12-23T01:08:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.4-igpu-beta.zip efi_sha256=1a19b444d889fc85669961e9c3c64526beb82b7a742e433b627b3647322533ba -->
- **更新时间 / Published**: `2026-12-23 01:08 +08:00` · **测试版 / Beta**
- **下载 / Download**: [v1.0.4-igpu-beta.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.4-igpu-beta.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.4-igpu-beta)
- **EFI Tree SHA-256**: `1a19b444d889fc85669961e9c3c64526beb82b7a742e433b627b3647322533ba`

**中文更新日志**：
- 同步主分支 `v1.2.4-beta` 全部 MT7925 无线与蓝牙修复：
  - **`BTLEAdvFixup.kext` v0.9.13**：修复 MT7925 开启 `-btleadvirklist` 后的 `STATUS 712` BLE 扫描卡死并在 `config.plist` 默认启用 `-btleadvirklist`，持续稳定发现 iPhone 个人热点与接力设备；
  - **`WTLWireless.kext` v0.15.5**：新增 iPhone 即时热点定向扫描与单信道快扫、`CN` 地区 5 GHz UNII-3 主动扫描、周边网络列表过滤修复、失效 BSSID 自动淘汰及内核 ABBA 死锁修复（iPhone 个人热点需开启「最大兼容性」）。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）与 NullMoth v3.4.1（RTX 5060）双显卡共存，配套附带 **`ThinkBook 16p G6 Toolbox v3.1.3.1`**。

**English Changelog**:
- Synced all MT7925 Wi-Fi & Bluetooth fixes from `v1.2.4-beta`:
  - **`BTLEAdvFixup.kext` v0.9.13**: fixes MT7925 `STATUS 712` BLE scan freezes with spec-compliant IRK scan pause/resume and enables `-btleadvirklist` by default in `config.plist`;
  - **`WTLWireless.kext` v0.15.5**: adds Instant Hotspot directed SSID & single-channel scanning, `CN` 5 GHz UNII-3 active scan, general scan filter fix, stale/dead BSSID eviction, and workloop ABBA deadlock fix (keep iPhone Personal Hotspot **Maximize Compatibility ON**).
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence; bundled with **`ThinkBook 16p G6 Toolbox v3.1.3.1`**.

### `v1.0.3-igpu`
<!-- tb-efi: tag=v1.0.3-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-21T08:48:00+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.3-igpu.zip efi_sha256=c30ea0ce6929c596e22c58eb28ebed5bf98d15841595c76c69ea60fd7b4b65c4 -->
- **更新时间 / Published**: `2026-12-21 08:48 +08:00`
- **下载 / Download**: [v1.0.3-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.3-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.3-igpu)
- **EFI Tree SHA-256**: `c30ea0ce6929c596e22c58eb28ebed5bf98d15841595c76c69ea60fd7b4b65c4`

**中文更新日志**：
- 同步主分支升级 **`ThinkBookVPC.kext` v1.5.0**（只读 ACPI 传感器 + `VPCMailbox`，配合 **`ThinkBook Toolbox v3.1.1`** 开箱启用 **`Fn + Q`** 性能模式切换）。
- 同步 **`BTLEAdvFixup.kext` v0.9.13（`interruptPipes[16]` 修复版）**，提升接力、通用剪贴板与隔空投送稳定性。
- 完整保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）与 NullMoth v3.4.1（RTX 5060）双显卡共存，配套附带 **`ThinkBook 16p G6 Toolbox v3.1.3.1`**。

**English Changelog**:
- Synced **`ThinkBookVPC.kext` v1.5.0** (`ECSource = "acpi"` + `VPCMailbox`, enabling out-of-the-box **`Fn + Q`** power mode cycling with **`ThinkBook Toolbox v3.1.1`**).
- Synced **`BTLEAdvFixup.kext` v0.9.13 (`interruptPipes[16]` fix)** for improved Handoff, Universal Clipboard, and AirDrop stability.
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence; bundled with **`ThinkBook 16p G6 Toolbox v3.1.3.1`**.

### `v1.0.2-igpu`
<!-- tb-efi: tag=v1.0.2-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-17T21:50:28+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.2-igpu.zip efi_sha256=fa1a578cb39b59758ea57035291627dbe9a8ee44c8c3b950659ce28be3024b19 -->
- **更新时间 / Published**: `2026-12-17 21:50 +08:00`
- **下载 / Download**: [v1.0.2-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.2-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.2-igpu)
- **EFI Tree SHA-256**: `fa1a578cb39b59758ea57035291627dbe9a8ee44c8c3b950659ce28be3024b19`

**中文更新日志**：
- 同步集成 **`ThinkBookVPC.kext` v1.3.0**（AMD `EC0` 温度/双风扇 + DYTC v5 性能模式 + 80% 电池养护/快充/USB 常供电/Fn 锁/背光控制）与 **`SSDT-KBC0-MicMute.aml`**。
- 保留 `RembrandtGfx` v1.0.0（Radeon 610M 240Hz/ProMotion）与 NullMoth v3.4.1（RTX 5060）完整双显卡共存。
- 配套发布 **`ThinkBook Toolbox v3.1.0`**。

**English Changelog**:
- Synced **`ThinkBookVPC.kext` v1.3.0** (AMD `EC0` temperatures/fans, DYTC v5 power modes, 80% conservation, rapid charge, always-on USB, Fn lock, keyboard backlight) and **`SSDT-KBC0-MicMute.aml`**.
- Preserves full **`RembrandtGfx` v1.0.0** (Radeon 610M 240Hz/ProMotion) + **NullMoth v3.4.1** (RTX 5060) dual-GPU coexistence.

### `v1.0.1-igpu`
<!-- tb-efi: tag=v1.0.1-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-17T14:22:50+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.1-igpu.zip efi_sha256=8f9d9b3b01638455cd9d177ae40e7e916574b0f517ba780e4dce3b24823ce3ab -->
- **更新时间 / Published**: `2026-12-17 14:22 +08:00`
- **下载 / Download**: [v1.0.1-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.1-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.1-igpu)
- **EFI Tree SHA-256**: `8f9d9b3b01638455cd9d177ae40e7e916574b0f517ba780e4dce3b24823ce3ab`

**中文更新日志**：
- 同步主分支 **`WTLWireless` v0.15.5** 80 MHz VHT + 64 帧 A-MPDU 高速隔空投送与 `MtkStall` 稳定性修复。
- 同步 **`BTLEAdvFixup` v0.9.13** 冷启动 BLE 广播修复与 **`SimpleHDA` v1.0.3**。

**English Changelog**:
- Synced **`WTLWireless` v0.15.5** 80 MHz VHT AWDL & `MtkStall` stability fixes from `main`.
- Synced **`BTLEAdvFixup` v0.9.13** cold-boot BLE fix and **`SimpleHDA` v1.0.3**.

### `v1.0.0-igpu`
<!-- tb-efi: tag=v1.0.0-igpu channel=hybrid prerelease=false deprecated=false published=2026-12-15T23:47:04+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.0-igpu.zip efi_sha256=2252a32b5f1e8f715a1006a915c3f1b6976cd1c254c454384dc165aa30f4e020 -->
- **更新时间 / Published**: `2026-12-15 23:47 +08:00`
- **下载 / Download**: [v1.0.0-igpu.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.0-igpu.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.0-igpu)
- **EFI Tree SHA-256**: `2252a32b5f1e8f715a1006a915c3f1b6976cd1c254c454384dc165aa30f4e020`

**中文更新日志**：
- **Radeon 610M + RTX 5060 混合双显卡首个正式稳定版**。
- 彻底修复 `MacBookPro16,1` 下 `displaypolicyd` GMUX 导致的开机亮背光黑屏与打开系统设置卡死问题。
- 修复 2-CU 核显 `GE_PC_ALLOC` 死锁并实现 `alloclow` 显存回退机制，「关于本机」原生显示双显卡。

**English Changelog**:
- First **stable Radeon 610M + RTX 5060 Hybrid Dual-GPU** release.
- Fixed `displaypolicyd` GMUX black-screen and System Settings hang under `MacBookPro16,1`.
- Fixed 2-CU `GE_PC_ALLOC` hangs with `alloclow` VRAM fallback and native dual-GPU display in About This Mac.

### `v0.3.1-alpha`
<!-- tb-efi: tag=v0.3.1-alpha channel=hybrid prerelease=true deprecated=true published=2026-12-09T15:26:07+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.3.1-alpha.zip efi_sha256=7a6fc0d6c71cb2018bea652dac7af82cdab03c34624490f4358de6bef149730e -->
- **更新时间 / Published**: `2026-12-09 15:26 +08:00` · **⚠️ 已废弃 / Deprecated Alpha**
- **下载 / Download**: [v0.3.1-alpha.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.3.1-alpha.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.3.1-alpha)
- **EFI Tree SHA-256**: `7a6fc0d6c71cb2018bea652dac7af82cdab03c34624490f4358de6bef149730e`

**中文更新日志**：
- **⚠️ 已废弃 / 严重 Bug**：切换 `MacBookPro16,1` 后触发 `displaypolicyd` GMUX 冲突，会导致开机亮背光黑屏与打开系统设置卡死，**请勿使用**，请直接升级 `v1.0.0-igpu` 或更新版本。

**English Changelog**:
- **⚠️ Deprecated / Severe Bug**: Switching to `MacBookPro16,1` triggered a `displaypolicyd` GMUX conflict causing backlight-on black screen and System Settings hangs. Do not use — upgrade to `v1.0.0-igpu` or newer.

### `v0.3.0-alpha`
<!-- tb-efi: tag=v0.3.0-alpha channel=hybrid prerelease=true deprecated=false published=2026-12-03T01:09:08+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.3.0-alpha.zip efi_sha256=c6dec0252e7dd98c67d195179ec52c694e08e310f26147a37f3f193b73141d86 -->
- **更新时间 / Published**: `2026-12-03 01:09 +08:00` · **测试版 / Alpha**
- **下载 / Download**: [v0.3.0-alpha.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.3.0-alpha.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.3.0-alpha)
- **EFI Tree SHA-256**: `c6dec0252e7dd98c67d195179ec52c694e08e310f26147a37f3f193b73141d86`

**中文更新日志**：
- 核显分支集成 **MT7925 原生双向隔空投送（Beta）**，与 610M 240Hz/ProMotion 共存。

**English Changelog**:
- Integrated native bidirectional **MT7925 AirDrop (Beta)** into the Radeon 610M 240Hz/ProMotion hybrid branch.

### `v0.2.3-alpha`
<!-- tb-efi: tag=v0.2.3-alpha channel=hybrid prerelease=true deprecated=false published=2026-12-03T00:58:20+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.3-alpha.zip efi_sha256=85b8dc156622502f226c1d103c2eaa693b86279c7ca842246cf7c9127a72899d -->
- **更新时间 / Published**: `2026-12-03 00:58 +08:00` · **测试版 / Alpha**
- **下载 / Download**: [v0.2.3-alpha.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.3-alpha.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.2.3-alpha)
- **EFI Tree SHA-256**: `85b8dc156622502f226c1d103c2eaa693b86279c7ca842246cf7c9127a72899d`

**中文更新日志**：
- 同步主分支 `v1.1.2` 的 AMD **`XHC1`** USB 3.0 与蓝牙防掉线修复。

**English Changelog**:
- Synced AMD **`XHC1`** USB 3.0 and Bluetooth stability fixes from `v1.1.2`.

### `v0.2.2-alpha`
<!-- tb-efi: tag=v0.2.2-alpha channel=hybrid prerelease=true deprecated=false published=2026-12-01T16:51:23+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.2-alpha.zip efi_sha256=10140ad5df456db3d746da0a55d902e5abd95736deb7b7474103c66243be358e -->
- **更新时间 / Published**: `2026-12-01 16:51 +08:00` · **测试版 / Alpha**
- **下载 / Download**: [v0.2.2-alpha.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.2-alpha.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.2.2-alpha)
- **EFI Tree SHA-256**: `10140ad5df456db3d746da0a55d902e5abd95736deb7b7474103c66243be358e`

**中文更新日志**：
- 在 `RembrandtGfx` 中实现内屏 **eDP DSC 240 Hz + ProMotion（60–240 Hz 自适应刷新率 VRR）**。

**English Changelog**:
- Unlocked internal eDP **DSC 240 Hz + ProMotion (60–240 Hz VRR)** in `RembrandtGfx`.

### `v0.2.1-alpha`
<!-- tb-efi: tag=v0.2.1-alpha channel=hybrid prerelease=true deprecated=false published=2026-11-28T13:34:12+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.1-alpha.zip efi_sha256=f29982d88c28bc9904874268d8bc0fa4dc1bcfdd390392f250a31463c26e3dda -->
- **更新时间 / Published**: `2026-11-28 13:34 +08:00` · **测试版 / Alpha**
- **下载 / Download**: [v0.2.1-alpha.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.1-alpha.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.2.1-alpha)
- **EFI Tree SHA-256**: `f29982d88c28bc9904874268d8bc0fa4dc1bcfdd390392f250a31463c26e3dda`

**中文更新日志**：
- 同步 `WTLWireless` v0.15.5 iPhone 个人热点修复，并为内屏添加 120 Hz eDP EDID 覆盖。

**English Changelog**:
- Synced `WTLWireless` v0.15.5 iPhone hotspot fix and added 120 Hz eDP EDID override.

### `v0.2.0-alpha`
<!-- tb-efi: tag=v0.2.0-alpha channel=hybrid prerelease=true deprecated=false published=2026-11-27T12:30:57+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.0-alpha.zip efi_sha256=5bd231b0588504c8a8afa9302a6f86510198d59569cd6fac3c8637aa7016b666 -->
- **更新时间 / Published**: `2026-11-27 12:30 +08:00` · **测试版 / Alpha**
- **下载 / Download**: [v0.2.0-alpha.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.0-alpha.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.2.0-alpha)
- **EFI Tree SHA-256**: `5bd231b0588504c8a8afa9302a6f86510198d59569cd6fac3c8637aa7016b666`

**中文更新日志**：
- 修复 `RembrandtGfx` 中的 `collect_stb` 死锁，并实现与 NullMoth 3.1（RTX 5060）双显卡稳定共存。

**English Changelog**:
- Fixed `collect_stb` deadlock in `RembrandtGfx` and achieved stable dual-GPU coexistence with NullMoth 3.1 (RTX 5060).

### `v0.1.0-alpha`
<!-- tb-efi: tag=v0.1.0-alpha channel=hybrid prerelease=true deprecated=false published=2026-11-25T23:35:25+08:00 zip=https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.1.0-alpha.zip efi_sha256=660e4ce092664b64f35748f76c48a1f07a2a4a59dd33308fbf4246bce9e7f255 -->
- **更新时间 / Published**: `2026-11-25 23:35 +08:00` · **测试版 / Alpha**
- **下载 / Download**: [v0.1.0-alpha.zip](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.1.0-alpha.zip) · [浏览代码 / Browse Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.1.0-alpha)
- **EFI Tree SHA-256**: `660e4ce092664b64f35748f76c48a1f07a2a4a59dd33308fbf4246bce9e7f255`

**中文更新日志**：
- Radeon 610M 核显（`RembrandtGfx`）与双显卡架构首发实验版。

**English Changelog**:
- Initial experimental release for Radeon 610M iGPU (`RembrandtGfx`) and hybrid dual-GPU architecture.

---

## 核显驱动源码仓库（[`Yangcheng811/raphael-610m-gfx`](https://github.com/Yangcheng811/raphael-610m-gfx)）

### 正式版（Stable）
- **[`v1.0.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.0.0)** *(2026-12-15 · 最新正式版 / Latest)* — 完整源码 + 预编译 `RembrandtGfx-v1.0.0.kext.zip`

### 早期测试版（Alpha）
- ~~[`v0.1.0-alpha`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v0.1.0-alpha)~~ *(2026-11-26)* — **⚠️ 已废弃 / 严重 Bug**：存在 `collect_stb` 死锁、`MacBookPro16,1` 黑屏、2-CU 卡死等问题，请直接升级 [`v1.0.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.0.0)
