# 版本列表 / Version History

本页归档 **ThinkBook 16p 2025 (G6 ADR) Hackintosh** 全部历史版本。GitHub [Releases 页面](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases) 仅保留各分支**最新正式版**以保持整洁，所有历史版本均完整保留为 Git Tag，可随时浏览或一键下载。

> All historical versions are preserved as Git tags and listed below by branch/track. Only the latest stable release per branch is kept on the main [Releases page](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases).

---

## 独显直连分支（`main` — RTX 5060 Discrete Direct）

### 正式版（Stable）
- **[`v1.2.2`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.2)** *(2026-12-17 · 最新正式版 / Latest)* — 集成 ThinkBook 16p G6 ADR 专用 `ThinkBookVPC.kext`（AMD `EC0` 温度/双风扇 + 性能模式 + 80% 养护充电）与 `SSDT-KBC0-MicMute.aml`（F4 麦克风静音键），配合 `ThinkBook Toolbox v2.0.0-g6-adr`（[下载 Release](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.2)）
- [`v1.2.1`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.1) *(2026-12-17)* — `WTLWireless` 80 MHz VHT + 64 帧 A-MPDU 高速隔空投送与 `MtkStall` 稳定性修复、`BTLEAdvFixup` v0.9.13 冷启动 BLE 广播修复、`SimpleHDA` v1.0.3（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.1) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.1.zip)）
- [`v1.2.0`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.0) *(2026-12-09)* — 原生 MT7925 双向隔空投送、`MacBookPro16,1` 电池低电量模式、真实 CPU 名称（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.0) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.0.zip)）
- [`v1.1.2`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.1.2) *(2026-12-03)* — AMD `XHC1` USB 3.0 与蓝牙防掉线修复（`UTBMap.kext` + UAS 禁用）（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.1.2) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.2.zip)）
- [`v1.1.1`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.1.1) *(2026-11-28)* — `WTLWireless` v0.15.5 与 macOS 26.7.4 iPhone 个人热点修复（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.1.1) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.1.zip)）
- [`v1.1.0`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.1.0) *(2026-11-24)* — 适配 macOS 26.7.4 与 `SSDT-FixShutdown` 关机不断电修复（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.1.0) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.1.0.zip)）
- [`v1.0.0`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.0) *(2026-11-21)* — OpenCore 1.0.9 首发稳定版（macOS 26.7.3 Tahoe）（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.0) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.0.zip)）

### 测试版（Beta）
- [`v1.2.0-beta`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.2.0-beta) *(2026-12-03)* — MT7925 原生双向隔空投送测试版（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.0-beta) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.2.0-beta.zip)）

---

## 核显双卡分支（`igpu-610m-rembrandtgfx` — Radeon 610M + RTX 5060 Hybrid）

### 正式版（Stable）
- **[`v1.0.2-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.2-igpu)** *(2026-12-17 · 最新正式版 / Latest iGPU)* — 同步集成 `ThinkBookVPC.kext`（AMD `EC0` 温度/双风扇 + 性能模式 + 80% 养护）与 `SSDT-KBC0-MicMute.aml`（[下载 Release](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.2-igpu)）
- [`v1.0.1-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.1-igpu) *(2026-12-17)* — 同步 `WTLWireless` 80 MHz VHT AWDL 与 `MtkStall` 稳定性修复、`BTLEAdvFixup` v0.9.13 冷启动 BLE 广播修复、`SimpleHDA` v1.0.3（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.1-igpu) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.1-igpu.zip)）
- [`v1.0.0-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v1.0.0-igpu) *(2026-12-15)* — `displaypolicyd` GMUX 绕过修复黑屏、2-CU `GE_PC_ALLOC` 修复、`alloclow` 显存回退、关于本机原生双显卡显示（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.0-igpu) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v1.0.0-igpu.zip)）

### 早期测试版（Alpha / 历史归档）
- ~~[`v0.3.1-alpha`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.3.1-alpha)~~ *(2026-12-09)* — **⚠️ 已废弃 / 严重 Bug**：`MacBookPro16,1` 开机亮背光黑屏、打开系统设置卡死，请直接升级 [`v1.0.0-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.0-igpu)（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v0.3.1-alpha) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.3.1-alpha.zip)）
- [`v0.3.0-alpha`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.3.0-alpha) *(2026-12-03)* — 核显分支集成 MT7925 原生双向隔空投送 Beta（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v0.3.0-alpha) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.3.0-alpha.zip)）
- [`v0.2.3-alpha`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.2.3-alpha) *(2026-12-03)* — AMD `XHC1` USB 3.0 与蓝牙防掉线修复（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v0.2.3-alpha) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.3-alpha.zip)）
- [`v0.2.2-alpha`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.2.2-alpha) *(2026-12-01)* — 解锁内屏 eDP DSC 240 Hz + ProMotion (60–240 Hz VRR)（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v0.2.2-alpha) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.2-alpha.zip)）
- [`v0.2.1-alpha`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.2.1-alpha) *(2026-11-28)* — `WTLWireless` v0.15.5 热点修复与 120 Hz EDID 覆盖（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v0.2.1-alpha) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.1-alpha.zip)）
- [`v0.2.0-alpha`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.2.0-alpha) *(2026-11-27)* — `collect_stb` 死锁修复与 NullMoth 3.1 双显卡共存（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v0.2.0-alpha) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.2.0-alpha.zip)）
- [`v0.1.0-alpha`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/v0.1.0-alpha) *(2026-11-25)* — 610M 核显与双显卡首发测试版（[Tag](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v0.1.0-alpha) · [下载 ZIP](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/archive/refs/tags/v0.1.0-alpha.zip)）

---

## 核显驱动源码仓库（[`Yangcheng811/raphael-610m-gfx`](https://github.com/Yangcheng811/raphael-610m-gfx)）

### 正式版（Stable）
- **[`v1.0.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.0.0)** *(2026-12-15 · 最新正式版 / Latest)* — 完整源码 + 预编译 `RembrandtGfx-v1.0.0.kext.zip`

### 早期测试版（Alpha）
- ~~[`v0.1.0-alpha`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v0.1.0-alpha)~~ *(2026-11-26)* — **⚠️ 已废弃 / 严重 Bug**：存在 `collect_stb` 死锁、`MacBookPro16,1` 黑屏、2-CU 卡死等问题，请直接升级 [`v1.0.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.0.0)
