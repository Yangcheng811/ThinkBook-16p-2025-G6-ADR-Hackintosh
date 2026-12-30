# Lenovo ThinkBook 16p 2025 (G6 ADR) Hackintosh EFI — macOS 26 Tahoe

<p align="center">
  <a href="README.md">English</a> | <b>简体中文</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/%E5%8D%8F%E4%BD%9C%E5%BC%80%E5%8F%91-Google%20Antigravity%20(%E5%8F%8D%E9%87%8D%E5%8A%9B)-4285F4?logo=googlegemini&logoColor=white" alt="由 Google Antigravity（反重力）协作开发" />
</p>

适用于 **联想 ThinkBook 16p 2025（G6 ADR / 型号 `21U0`）** 的 **OpenCore 1.0.9** 黑苹果 EFI 与完整安装指南，基于 **NullMoth `1401` + `nvidia-macos-driver` v3.4.1** 驱动 **RTX 5060 Laptop GPU**（Metal 3 硬件加速），实测运行 **macOS 26.7.3 – 26.7.5 (Tahoe)**。

> **免责声明与安全提示**
> 1. 本仓库中的 `PlatformInfo > Generic`（序列号 / MLB / UUID / ROM）已脱敏为占位符，**使用前必须自行生成三码**（机型 `MacBookPro16,1`）；**切勿直接使用全零 `SystemUUID`（`00000000-...`）启动，否则 macOS 26 会卡在开机阶段**。
> 2. **AMD 平台严禁关闭 `Booter > Quirks > DisableVariableWrite = True`**（当开启 `DevirtualiseMmio` 或 `SetupVirtualMap` 时，macOS 直接写固件 NVRAM 可能导致部分 AMD 主板无法 POST）。

> [!IMPORTANT]
> **强烈推荐安装本机专属配套工具：[`ThinkBook 16p G6 Toolbox v3.1.5.2`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2)**（[查看完整图文使用教程](https://github.com/Yangcheng811/thinkbook-toolbox/blob/thinkbook-16p-2025-g6-adr/README.md)）
>
> 本 EFI 已内置所需的 `ThinkBookVPC.kext` 与 `SSDT-KBC0-MicMute.aml`，**进入 macOS 后直接下载 `ThinkBookToolbox-3.1.5.2.dmg` 拖入“应用程序”即可使用**：
> - **性能与散热控制**：切换电池节能 / 智能散热 / 极致性能（`DYTC v5`，搭配 `ThinkBookVPC 1.5.0` 开箱支持 `Fn + Q`）、实时查看 CPU/GPU 温度、双风扇转速与 10 分钟历史曲线、一键导入联想**出厂 X-Rite 色彩校准**、80% 电池养护充电、快充、USB 常供电、Fn 锁定、4 档键盘背光及杜比扬声器调校；
> - **G6 ADR 专属「驱动」、开机主题与 EFI 自动更新中心**：实时诊断全部硬件驱动状态，内置 **OpenCore 开机引导主题管理器**（附带默认 `GoldenGate` + 2560×1600 HiDPI GPL-3.0 [**橘雪莉主题**](https://github.com/Yangcheng811/Tachibana-Sherry-OpenCore-Theme) + 自定义主题导入向导，升级 EFI 自动保留主题）、**RTX 5060 在线视频绿屏一键修复开关**（自动安全管理 NullMoth `nvrm610.conf`）、**App / OpenCore EFI 双通道「接收 Beta 版本更新」开关**、**在线一键更新 / 回退全部历史版本 EFI**（含独显/核显分支切换、严格 SHA-256 校验、自动全量备份与 **SMBIOS 三码自动保留**），以及 **一键切换 `-v` 啰嗦模式启动**。

---

## 分支与发布版本（如何选择分支？）

> [!TIP]
> **AMD Radeon 610M 核显 + RTX 5060 双显卡分支：正式版 [`v1.0.9-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.9-igpu) · Beta 预发布 [`v1.1.0-igpu-beta2`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.1.0-igpu-beta2)**（驱动源码 [`raphael-610m-gfx v1.2.1`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.1)）
>
> 如需在 **BIOS 混合模式** 下使用 **AMD Radeon 610M + RTX 5060 双显卡协同**，请切换至 **[`igpu-610m-rembrandtgfx`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/igpu-610m-rembrandtgfx)** 分支下载正式版 [`v1.0.9-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.9-igpu)，或在 Toolbox 开启「接收 Beta 版本更新」尝鲜 [`v1.1.0-igpu-beta2`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.1.0-igpu-beta2)（512 MB UMA 池化 GTT 溢流 v2）。
> *（注：旧测试版 `v0.3.1-alpha` 与驱动源码 `v0.1.0-alpha` 存在 `MacBookPro16,1` 开机黑屏、系统设置卡死等严重 Bug，请勿再使用。）*

| 对比维度 | **`main`** *（默认 · 独显直连主力版）* | **[`igpu-610m-rembrandtgfx`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/igpu-610m-rembrandtgfx)** *（核显双卡分支）* |
|---|---|---|
| **最新版本** | [`v1.2.8`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.8) *（双向热重启 USB 掉盘与蓝牙漏复位双保险根治 + 35.84 MB/s 隔空投送）* | 正式版 [`v1.0.9-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.9-igpu) *（双向热重启双保险 + 纯 EFI 最低亮度修复）* · Beta [`v1.1.0-igpu-beta2`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.1.0-igpu-beta2) *（GTT 溢流 v2 击穿 512 MB UMA 显存墙）* |
| **BIOS 显卡模式** | **独显直连（Discrete Graphics）** | **混合模式（Hybrid Graphics）** |
| **桌面与系统动画** | **RTX 5060（8 GB 显存）全程原生接管 `WindowServer` 与全部动画** | AMD 610M（2 CU / UMA 共享显存）驱动内屏合成；App Metal 计算与视频解码可分流至 RTX 5060 |
| **多窗口与高刷体验** | **极佳**（240 Hz + 多开几十个窗口 + 动态壁纸全程丝滑） | 轻中度办公流畅；**16 GB 内存 + 1 GB UMA 下多开重度窗口或动态壁纸时 2-CU 动画会掉帧**（建议 120 Hz + 静态壁纸） |
| **Windows 大型 3A 游戏内存** | **完整 16 GB 可用**（核显关闭，0 内存占用） | BIOS 划走 1–2 GB UMA（16 GB 机型建议保持 **1 GB** 以留出 15 GB 给 Windows；32 GB 机型可放心设 **2 GB**） |
| **续航与双系统切换** | 独显常驻功耗略高；若 Windows 用混合模式需切 BIOS | **低功耗续航更好**，且 **Windows / macOS 共用混合模式免切 BIOS** |
| **关于本机显示** | `NVIDIA GeForce RTX 5060 Laptop GPU 8 GB` | **原生双行同时显示 `AMD Radeon 610M 1 GB` + `NVIDIA GeForce RTX 5060 Laptop GPU 8 GB`** |

**一句话选型建议：**
- **选 `main`（绝大多数用户日常主力首选）**：想要 **RTX 5060 全程接管 240 Hz 丝滑桌面动画**、习惯多开应用或动态壁纸，或 **16 GB 内存且在 Windows 玩大型 3A 游戏**（保住完整 16 GB 内存）。
- **选 `igpu-610m-rembrandtgfx`（核显双卡正式版）**：看重**轻办公低功耗续航**、不想在 Windows / macOS 间频繁切换 BIOS 显卡模式、希望体验 **610M + RTX 5060 原生双卡显示与协同**，或**已升级 32 GB 内存**。

- **`igpu-610m-rembrandtgfx`（`v1.0.0-igpu`）已完整修复并验证**：
  - 修复 `MacBookPro16,1` `displaypolicyd` GMUX 亮背光黑屏、2-CU `GE_PC_ALLOC`（Metal + OpenGL）打开「系统设置」卡死 / `?` 图标、`collect_stb` 40 秒看门狗死锁与 DarkWake ~21 秒黑屏；
  - 新增零磁盘修改的 **「关于本机」双显卡原生显示**、真实 `AMD Radeon 610M` 名称、`alloclow / allocboth` 小显存回退机制、原生 **240 Hz + ProMotion（60–240 Hz VRR）** eDP DSC、**MT7925 原生双向隔空投送** 与 **`MacBookPro16,1` 低电量模式**；
  - **驱动源码已开源**：[`Yangcheng811/raphael-610m-gfx`](https://github.com/Yangcheng811/raphael-610m-gfx)（[`v1.2.1`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.1)）。
- **历史版本归档**：Releases 页面仅展示各分支最新正式版，如需浏览或下载全部历史版本请访问 **[版本列表（VERSIONS.md）](VERSIONS.md)**。

---

## 实机截图

<table>
  <tr>
    <th width="50%">macOS 26.7.4 Tahoe 桌面（Liquid Glass &amp; 原生 Wi-Fi 7）</th>
    <th width="50%">关于本机（<code>MacBookPro16,1</code> · Ryzen 9 8945HX + RTX 5060 8 GB）</th>
  </tr>
  <tr>
    <td width="50%"><img src="assets/macos-desktop.jpg" alt="macOS 26.7.4 Tahoe 桌面" width="100%"></td>
    <td width="50%"><img src="assets/about-this-mac-mbp161.jpg" alt="关于本机 - MacBookPro16,1 RTX 5060" width="100%"></td>
  </tr>
</table>

<details>
<summary>Windows 11 硬件信息核验（ThinkBook 16p G6 ADR / Ryzen 9 8945HX / RTX 5060）</summary>

![Windows 11 硬件信息](assets/windows-hardware-info.jpg)

</details>

---

## 硬件配置与驱动状态

| 硬件 | 规格 | 状态 | 驱动 / 说明 |
|---|---|---|---|
| **机型 / 主板** | Lenovo ThinkBook 16p 2025 (G6 ADR, `21U0`, `LNVNB161216`) | 正常 | BIOS `R7CN28WW`（需切换独显直连） |
| **处理器** | AMD Ryzen 9 8945HX (Dragon Range / Zen 4, 16C/32T) | 正常 | AMD Vanilla Patches + `ForgedInvariant.kext` v1.5.0 |
| **独立显卡** | NVIDIA GeForce RTX 5060 Laptop GPU (`10DE:2D59`, 8 GB) | 正常 | **Metal 3 硬件加速**（通过 NullMoth v3.4.1 驱动） |
| **核显** | AMD Radeon 610M (`1002:164E`) | 已屏蔽（`main`） | `main` 分支通过 `DeviceProperties` 注入 `disable-gpu` 屏蔽；核显双卡正式版请见 [`igpu-610m-rembrandtgfx`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/igpu-610m-rembrandtgfx) 分支（[`v1.0.0-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.0.0-igpu)） |
| **内置屏幕** | CSOT `MNG007DA6-2` (2560×1600, eDP, 独显直连) | 正常 | 亮度和 `F5`/`F6` 快捷键可用（见下方已知限制） |
| **无线网卡** | MediaTek Wi-Fi 7 MT7925 (`14C3:7925`, `17AA:E0FF`) | 正常 | `WTLWireless.kext` v0.15.5 + `WTLWirelessNative.kext`（**26.7.5+ 原生 Wi-Fi、5 GHz WPA3-SAE 个人热点及 80 MHz VHT 2×2 双向隔空投送，Mac → iPhone 实测 35.84 MB/s**，[AWDL 源码](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop)） |
| **蓝牙** | MediaTek Bluetooth (`0489:E111`) | 正常 | `MtkBtReset.efi` v1.1（OpenCore 预引导 `ConnectController` 强制枚举 + CONNV3 复位，源码见 `Scripts/MtkBtReset/`）+ `WTLWirelessBt` v0.15.5（新增内核级脏 RAM CONNV3 自愈 + `HCI 0x1001` 探活 + `-mtkbtaltmac` 纯 RAM 独立 MAC 隔离，双保险根治双向热重启掉蓝牙与 AirPods 密钥互踢）+ `BlueToolFixup` v2.7.2 + `LegionBtFix` v0.3.0 + `BTLEAdvFixup` v0.9.13（[MT7925 BLE 广播与冷启修复](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv)，GPL-3.0） |
| **USB 端口与热重启** | AMD `XHC0/1/2` + Parade `1DA0:5511/55A1` Hub | 正常 | 定制 `UTBMap.kext` + 禁用 `XHC1` UAS 内核补丁 + **`ParadePortReset.efi` v1.1**（预引导双半体精准单口 VBUS 断电重启 Port 1，彻底根治双向热重启外接 U 盘 `SET_ADDRESS_FAILURE`，零影响同 Hub 接收器与蓝牙，源码见 `Scripts/ParadePortReset/`） |
| **声卡** | Realtek ALC3287 / ALC257 (`10EC:0257`, `17AA:3E22`, AMD `1022:15E3`) | 正常 | **`SimpleHDA` v1.0.3 + `AppleALC` v1.9.9**（`layout-id = 18` + `nmxaudio=2`），内置双扬声器 & 3.5mm 耳机自动切换均正常 |
| **HDMI/DP 音频** | NVIDIA High Definition Audio (`10DE:22EB`) | 正常 | `NMXAudio.kext`（`nmxaudio=2` 仅接管 NVIDIA HDMI/DP） |
| **触控板** | I2C HID Touchpad (`SYNA2BA6`) | 正常 | `VoodooI2C` + `VoodooI2CHID` + `-vi2c-force-polling`（已剔除 `VoodooGPIOAMD` 防卡死） |
| **键盘 & 快捷键** | PS/2 键盘 (`KBC8042`) + `F5`/`F6` 亮度键 + 4 档背光 / `F4` 静音键 | 正常 | `VoodooPS2Controller` v2.3.8（`ps2kbdonly=1 ps2rst=0`）+ `BrightnessKeys` v1.0.4 + `ThinkBookVPC` v1.3.0 + `SSDT-KBC0-MicMute.aml` |
| **NVMe 固态** | UMIS 1 TB NVMe (`1CC4:6C14`) | 正常 | `NVMeFix.kext` v1.1.4 |
| **电池与联想控制中心** | ACPI Battery + `VPC0` / `WMIU` / `EC0` | 正常 | `VirtualSMC` + `SMCBatteryManager` + **`ThinkBookVPC.kext`**（配合 [**ThinkBook 16p G6 Toolbox `v3.1.5.2`**](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2) · [完整使用教程](https://github.com/Yangcheng811/thinkbook-toolbox/blob/thinkbook-16p-2025-g6-adr/README.md)，支持性能模式、CPU/GPU 温度与双风扇转速、80% 养护充电、杜比扬声器调校、G6 ADR 专属驱动状态页、RTX 5060 视频绿屏一键修复、Beta 更新通道、SHA-256 安全自动更新 EFI 及 `-v` 啰嗦模式开关） |
| **引导与安全启动** | OpenCore 1.0.9 + UEFI Secure Boot | 正常 | 图形化界面 `OpenCanopy`（`Acidanthera\GoldenGate`），**已实测支持开启 UEFI 安全启动**（自签名 `.efi` + 保留联想原厂密钥） |

### 已知限制
- **背光低亮度回绕**：NullMoth v3.0 在这块 eDP 面板（`DPCD 0x701=0x9b 0x702=0xa7`）上存在已知 Bug（[nvidia-macos-driver #556](https://github.com/nullmoth/nvidia-macos-driver/issues/556)），硬件亮度在 **25%–100%** 区间正常，低于 ~20% 时会发生寄存器位宽回绕跳回最亮。如需 0%–100% 全量程平滑调光，可在 `boot-args` 中加入 `nvfbedpbl=0` 并在 macOS 内使用开源的 **MonitorControl**（或 **BetterDisplay**）接管 `F5`/`F6`。
- **RTX 5060 在线视频播放绿屏 / 间歇黑屏（NullMoth v3.4.1 / Blackwell NVDEC）**：在 Chrome 等浏览器播放部分在线视频（如 B 站 1080P 60 帧）时，Blackwell（`NVCFB0`）默认 `libnvdec_h264.dylib` 可能触发全屏深绿画面（上游已知问题 [nvidia-macos-driver #472](https://github.com/nullmoth/nvidia-macos-driver/issues/472) / [#519](https://github.com/nullmoth/nvidia-macos-driver/issues/519)），若仅开启 `NVMTL_NVENCVT=1` 则可能因 Blackwell NVDEC 超时重连出现间歇黑屏。**实机已验证修复方案**（无需改动 EFI，完整保留 Metal 渲染、240 Hz 显示与 NVENC 硬件编码，Ryzen 9 8945HX 16C/32T 软解 1080p60/4K 流畅）：
  ```bash
  sudo sed -i '' '/^NVMTL_NVENCVT=/d;/^NVMTL_NO_NVDEC/d' /Library/GPUBundles/nvmtl/nvrm610.conf
  printf 'NVMTL_NO_NVDEC=1\nNVMTL_NO_NVDEC_HEVC=1\n' | sudo tee -a /Library/GPUBundles/nvmtl/nvrm610.conf
  killall VTDecoderXPCService 2>/dev/null || true
  ```
  执行后按 `Cmd+Q` 完全重启浏览器即可生效；也可直接在 **[`ThinkBook 16p G6 Toolbox v3.1.2+`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.2) → 驱动** 页面一键检测并切换。*（提示：后续升级 NullMoth 驱动时安装脚本可能会覆盖 `/Library/GPUBundles/nvmtl/nvrm610.conf`，升级后请重新确认这两行是否保留。）*
- **隔空投送（AirDrop）/ 即时热点 / 随航（Sidecar）**：**已完整集成 MT7925 + macOS 26.7.3 – 26.7.5 (`25G450`) 原生双向隔空投送（Mac ↔ iPhone）**（80 MHz VHT + 64 帧 A-MPDU Block Ack）与 **iPhone 即时热点**（`v1.2.5` / `v1.0.5-igpu` 已解除严格 XNU 构建号白名单并保留实时类大小校验以全面适配后续 26.x 安全更新，同时具备原生 **WPA3-SAE + PMF 802.11w** 5 GHz 热点免开「最大兼容性」及冷启动扫描/BLE 完整修复）。升级 macOS 系统前建议先从 `boot-args` 临时移除 `-btleadv -btleadvnodupfilter -btleadvlocalkeys -btleadvirklist`。随航暂未支持，超大文件互传仍可配合开源的 **LocalSend**。
- **睡眠唤醒**：本机 BIOS 仅支持 Windows 现代待机（**S0ix**），不支持 macOS 所需的传统 **ACPI S3** 系统级睡眠。经 `pmset sleepnow` 与 `pmset -g log` 实测核查，macOS 无法进入真正的系统级睡眠（日志无 `Entering Sleep` 记录，仅触发息屏 / `DarkWake to FullWake from Invalid`，风扇保持转动），同时上游 `WTLWireless` 目前也尚未实现 S3 唤醒恢复。仅息屏 / DarkWake 唤醒后 Wi-Fi 与蓝牙均保持正常可用；建议在 macOS 系统设置中关闭自动休眠，日常仅使用“关闭显示器（息屏）”。

---

## 本 EFI 的关键踩坑修复总结

如果你在为同款或相近平台（AMD Ryzen 9 8945HX / Dragon Range + RTX 5060/5070 Laptop）折腾黑苹果，以下是本 EFI 已经集成好的关键修复：

1. **解决 `pci (build ...)` 卡死**（AMD 8945HX + RTX 5060 经典卡点）：
   - 启用内核补丁 `CaseySJ | IOPCIIsHotplugPort | Fix PCI bus enumeration on AM5 | 13.0+`；
   - `Kernel > Block` 屏蔽 `com.apple.iokit.IONDRVSupport`；
   - 加入 `ForgedInvariant.kext` v1.5.0（Zen 4 TSC 同步）；
   - 关闭 `WhateverGreen.kext`，设置 `ProcessorType = 3841`、`CustomSMBIOSGuid = True`（`main` 分支采用 `MacBookPro16,1` 机型）；
   - 开启 `DisableRtcChecksum = True`、`LapicKernelPanic = True`、`DevirtualiseMmio = True` + 全量 4G 以下 `MmioWhitelist`（含 `0xFF000000`）+ `DisableVariableWrite = True` + `ResizeAppleGpuBars = 0`（安装期）。
2. **解决联想 AMD 笔记本 `VoodooGPIOAMD` 启动卡死**：
   - 保留 `VoodooGPIO.kext` 以满足 `VoodooI2C` 符号依赖，但从其 `Contents/Info.plist` 中移除了 `VoodooGPIOAMD` personality，并配合 `-vi2c-force-polling` 驱动 `SYNA2BA6` 触控板。
3. **解决 macOS 26 Tahoe 声卡外放无声**：
   - macOS 26 移除了原版 `AppleHDA.kext`；NullMoth 自带的 `NMXAudio.kext` 在本机上仅 3.5mm 耳机出声、内置扬声器无声（缺联想 ALC257/ALC3287 外放 EAPD/COEF 唤醒）。
   - 使用 **`SimpleHDA.kext` v1.0.3** 通过 OpenCore 动态恢复原版 AppleHDA（不破坏系统卷快照），按严格顺序 `Lilu → AppleALC → SimpleHDA` 加载，配合 `DeviceProperties` 注入 `layout-id = <12000000>`（即 `18`）并在 `boot-args` 加 **`nmxaudio=2`**（让 `NMXAudio` 仅服务 NVIDIA HDMI/DP，互不冲突），内置扬声器与耳机自动切换完美工作。
4. **解决联想 Insyde BIOS 下 OpenCore 偶尔识别不了键盘**：
   - 在 `boot-args` 加入 **`ps2kbdonly=1 ps2rst=0`**，防止 macOS 热重启时 `VoodooPS2Controller` 探测不存在的 PS/2 鼠标口或硬复位 8042 控制器导致联想 EC 锁死；
   - `UEFI > Input` 设置 `TimerResolution = 0`（不强改 Insyde 10ms 原生定时器）、`KeyFiltering = True`、`TakeoffDelay = 500000`；
   - 在 Windows 中关闭快速启动（`HiberbootEnabled = 0`）。
5. **解决 macOS 关机变重启 / 不断电，并适配 macOS 26.7.4 原生 Wi-Fi**：
   - 新增定制 **`SSDT-FixShutdown.aml`** 与 DSDT `_PTS -> ZPTS`（`5F50545301` → `5A50545301`，`Count = 1`），仅在 `_OSI("Darwin") && Arg0 == 0x05`（macOS S5 关机）时动态遍历 `\_SB.PCI0.GP17.XHC0`、`\_SB.PCI0.GP17.XHC1`、`\_SB.PCI0.GP19.XHC2` 的 PCI Capability List（Cap ID `0x01`），清零 `PME_En` 并清除 `PME_Status`，彻底解决关机变重启/不断电；
   - 为 **`SSDT-ALIBFix.aml`** 补齐 `_OSI("Darwin")` 保护，避免在非 macOS 系统下吞掉 AMD 原厂 `\_SB.ALIB` 调用；
   - 升级 **`WTLWireless.kext` 至 v0.15.5**（含 `HDR_TRANS` 广播 DHCP 修复与 5.9 GHz 功率表），补齐 **macOS 26.7.4 (`25G422`)** 原生 ABI，并修复 Tahoe 下未启用 `0x37`/`0x31` 就绪事件与 `getHW_ADDR (0x167)` 导致 **iPhone 个人热点及关闭私有无线局域网地址的 Wi-Fi 报 `0xe00002c2` 无法连接** 的问题（已提交上游 [Issue #14](https://github.com/watchthelight-labs/WTLWireless/issues/14) / [PR #15](https://github.com/watchthelight-labs/WTLWireless/pull/15)），同时补全 `Scripts/WTLWireless-Recovery/` 恢复模式联网脚本；
   - **双系统提示**：如需在 Windows 11 中正常使用休眠/快速启动，建议在 BIOS 中将 **`Windows Boot Manager`** 放第一启动项，进 macOS 时开机按 **`F12`** 选 `OpenCore`，避免 OpenCore 的全局 DSDT IRQ 补丁影响 Windows 电源管理。
6. **解决 AMD `XHC1` USB 3.0 写入掉盘及连带蓝牙掉线（`v1.1.2`）**：
   - 用 ThinkBook 16p G6 ADR 定制 **`UTBMap.kext`** 替换 `UTBDefault.kext`，精准映射 `XHC0 (15b6)`、`XHC1 (15b7)`、`XHC2 (15b8)` 并屏蔽异常的内置 `XHC1` 4 号口（`0x1da0:5511`）；
   - 在 `Kernel > Patch` 中新增 **`IOUSBMassStorageInterfaceNub::CheckForAndEnableUAS`**（`com.apple.iokit.IOUSBMassStorageDriver`）内核补丁，禁用 AMD `XHC1` 上的 USB 3.0 UAS Streams 并强制走 BOT（Bulk-Only Transport）模式，彻底消除 U 盘/移动硬盘高负载写入断连及连带共享控制器上的 MT7925 蓝牙掉线。
7. **启用 MediaTek MT7925 原生高速双向 AWDL / 隔空投送**：
   - 升级 `WTLWireless.kext`，集成原生 `IO80211AWDLProtocol`（`awdl0`）、对齐对端 16 槽 EAW 信道表的 MT7925 离信道 ROC 引擎、**80 MHz VHT + 64 帧 RX/TX Block Ack**，并修复离信道 AWDL 帧误触发 `MtkStall` 重载及重载后 AWDL 状态残留问题（[`Yangcheng811/WTLWireless@tahoe-awdl-airdrop`](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop)）；
   - 在 `LegionBtFix.kext` 之后加入 `BTLEAdvFixup.kext` v0.9.13（基于上游 `v0.7.0-beta.4`，[`Yangcheng811/ForbiddenItlwm@mt7925-btleadv`](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv)，GPL-3.0）并在 `boot-args` 启用 `-btleadv -btleadvnodupfilter -btleadvlocalkeys`，支持冷启动自动生成 Random Static Address（解决开机首次隔空投送 `STATUS 718` 搜不到设备，无需手动开关蓝牙）；
   - **隔空投送唤醒提示**：macOS 原生省电机制下，当附近 iPhone 息屏或退出分享页发送 BLE `GOODBYE` 后，`sharingd` 会自动停止 AirDrop Bonjour 服务。如偶发 iPhone 显示「未找到用户」或 Mac → iPhone 停在「正在等待」（`DNS Error: Refused`），无需重启，只需在 Mac 上打开 **访达 → 隔空投送**，将底部「允许这些人发现我」切一次 **「关闭 → 所有人」**（同时 iPhone 设为 **「所有人（10 分钟）」**）即可立刻唤醒 `sharingd` 并刷新 BLE 广播会话。
8. **解锁原生电池「低电量模式」与「关于本机」真实 CPU 名称**：
   - 将 `PlatformInfo > Generic > SystemProductName` 切换为 macOS 26 Tahoe 原生支持的 16 英寸笔记本机型 **`MacBookPro16,1`**，解锁 **系统设置 → 电池** 中的原生 **低电量模式** 选项；
   - 将 `boot-args` 中的 `revpatch=sbvmm` 更新为 **`revpatch=sbvmm,cpuname`**，避免覆盖 NVRAM 中的 `cpuname` 补丁，使 `RestrictEvents.kext` 在 **关于本机** 中正确显示 **`AMD Ryzen 9 8945HX`**。
9. **集成 macOS 版联想控制中心（ThinkBook 16p G6 Toolbox 适配）**：
   - 内置适配 AMD `EC0` 只读 ACPI 传感器回退（`CPUT`/`GPUT`/`FANS`/`FA2S`）的 **`ThinkBookVPC.kext`** 及适配 `\_SB.PCI0.LPC0.KBC0` 路径的 **`SSDT-KBC0-MicMute.aml`**；
   - 配合独立发布的 [**ThinkBook 16p G6 Toolbox `v3.1.5.2`**](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2)（基于 [`pandariayu/thinkbook-toolbox`](https://github.com/pandariayu/thinkbook-toolbox)，已向上游提交 [PR #1](https://github.com/pandariayu/thinkbook-toolbox/pull/1)；详见[完整使用教程](https://github.com/Yangcheng811/thinkbook-toolbox/blob/thinkbook-16p-2025-g6-adr/README.md)），可直接在菜单栏切换电池节能 / 智能散热 / 极致性能（`DYTC v5`）、查看 CPU/GPU 温度与双风扇转速、开关 80% 电池养护充电 / 快充 / USB 常供电 / Fn 锁 / 4 档键盘背光、启用 CoreAudio Tap 杜比扬声器调校，并内置 G6 ADR 专属驱动状态诊断、RTX 5060 视频绿屏一键修复、App/EFI Beta 更新通道、支持在线/本地 SHA-256 严格校验与三码自动保留的 OpenCore EFI 自动更新器、全部历史版本更新日志窗口以及一键 `-v` 啰嗦模式启动开关。

---

## 完整安装教程

### 一、BIOS 与硬件前置设置
开机按 `F2` 进入联想 BIOS：
1. **显卡模式（必须）**：在联想百应 / Legion Zone 或 BIOS 中切换为 **独显直连（Discrete Graphics）**，确保内置屏幕直连 RTX 5060。
2. **Secure Boot（安全启动）**：安装期间先设为 **Disabled（关闭）**，装完后可按第 6 节重新开启。
3. **Fast Boot（快速启动）**：建议设为 **Disabled（关闭）**。
4. 在 Windows 下建议关闭“快速启动”（避免双系统下 EC 键盘状态残留及 NTFS 挂载风险）：
   ```cmd
   reg add "HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\Power" /v HiberbootEnabled /t REG_DWORD /d 0 /f
   ```

---

### 二、制作 macOS 26 Tahoe 安装 U 盘
1. 准备一个 ≥ 16 GB 的 U 盘（会清空数据，提前备份）。
2. 从 [nullmoth/1401 Releases](https://github.com/nullmoth/1401/releases) 下载最新版 `1401` Windows 工具，构建 **macOS 26 Tahoe** 恢复镜像 U 盘（工具会自动写入 `com.apple.recovery.boot` 和 `NullMoth/` 离线显卡驱动包 + NVIDIA 固件）。
3. **替换 EFI**：删除 U 盘里的 `EFI` 文件夹，将本仓库的 `EFI` 文件夹复制到 U 盘根目录。
4. **生成你自己的 SMBIOS 三码**：
   - 使用 [GenSMBIOS](https://github.com/corpnewt/GenSMBIOS) 选择机型 **`MacBookPro16,1`**，生成新的 `SystemSerialNumber`、`MLB`、`SystemUUID`。
   - 用 ProperTree / OCAT 打开 `EFI/OC/config.plist`，填入 `PlatformInfo > Generic` 替换占位符，保存。
5. **复制辅助脚本到 U 盘**（确保均为 Unix `LF` 换行符，本仓库 `Scripts/` 中已转好）：
   - 将 `Scripts/WTLWireless-Recovery/` 文件夹复制到 U 盘根目录并重命名为 `WTLWireless/`（用于恢复模式联网）；
   - 将 `Scripts/finish-setup.sh` 覆盖到 U 盘 `NullMoth/finish-setup.sh`（避免 Windows `CRLF` 换行符导致恢复模式终端 `set` 报错）。

---

### 三、从 U 盘启动并安装 macOS 26.7.3
1. 重启按 `F12` 选择 U 盘启动，进入 OpenCore 图形菜单，选择 **`1401`**（Recovery 恢复环境）。
2. **恢复模式下连接 Wi-Fi**：
   - 恢复环境使用通用以太网模式联网，顶部菜单栏打开 **实用工具 → 终端**，执行：
     ```bash
     diskutil mount 1401
     bash /Volumes/1401/WTLWireless/recovery-wifi.sh
     ```
     *(若 `diskutil mount 1401` 提示找不到，先执行 `diskutil list` 查看卷标为 `1401` 的分区号如 `disk2s1`，再运行 `diskutil mount disk2s1`。)*
3. 打开 **磁盘工具**，将提前分好给 macOS 的分区抹掉为 **APFS** 格式（例如命名 `MacOS`），关闭磁盘工具。
4. 选择 **重新安装 macOS Tahoe**，目标盘选刚才抹好的 `MacOS` 分区，开始在线下载并安装。
5. 安装过程会**自动重启 3～4 次**：
   - 因为 AMD 开启了 `DisableVariableWrite = True`，每次重启后请在 OpenCore 菜单中**手动选择 `macOS Installer`**；
   - 最后一次重启后，`macOS Installer` 会变成 **`MacOS`**（同时出现 `Recovery 26.7.3`），首次进入 `MacOS` 走完收尾进度条后会再正常重启一次。

---

### 四、跳过黑屏白指针首次向导（macOS 26 已知问题）
未安装 RTX 5060 显卡驱动前，macOS 26 无法绘制首次设置向导界面，会出现**黑屏 + 只有白色鼠标指针**（1401 Issue #86）。此时系统已装好，按以下 1 分钟步骤跳过向导直达桌面：
1. 重启进入 OpenCore，选择 **`Recovery 26.7.3`**。
2. 顶部菜单栏打开 **实用工具 → 终端**，挂载 U 盘并运行脚本：
   ```bash
   diskutil mount 1401
   sh /Volumes/1401/NullMoth/finish-setup.sh
   ```
   *(如果报 `: invalid option`，说明脚本带了 Windows 回车符，先执行 `tr -d '\r' < /Volumes/1401/NullMoth/finish-setup.sh > /tmp/fs.sh && sh /tmp/fs.sh`。)*
3. 按提示输入小写英文用户名、全名（直接回车）、密码（输两次）。脚本会自动创建管理员账号、写入 `.AppleSetupDone` 并临时开启自动登录。
4. 输入 `reboot` 重启，在 OpenCore 里选 **`MacOS`**，即可直接进入 macOS 26.7.3 桌面（首次进桌面无显卡加速会较卡，耐心等待几十秒）。

---

### 五、安装 RTX 5060 Metal 3 驱动
1. 进入桌面后，打开 `1401` U 盘中的 `NullMoth/` 文件夹，解压并运行 **`1401-Mac-3.0.zip`**（若系统拦截打不开，在终端执行 `xattr -cr ~/Downloads/1401.app`）。
2. 按 `1401.app` 引导安装驱动（它会自动使用同目录里的离线驱动包 `nullmoth-nvidia-3.0.tar.gz` 与 NVIDIA 固件包，并自动向 OpenCore 添加安全回退工具项）。
3. 装完重启进入 `MacOS`，即可体验 **RTX 5060 Metal 3 完整硬件加速** + **原生 Wi-Fi 7 菜单栏图标** + **外放/耳机声卡** + **触控板**！
4. 登录界面恢复正常显示后，记得在 **系统设置 → 用户与群组** 中关闭第 4 步开启的“自动登录”。

---

### 六、装后优化（强烈推荐）
1. **安装本机配套控制中心 [`ThinkBook 16p G6 Toolbox v3.1.5.2`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2)（强烈推荐）**：
   - 本 EFI 已内置所需的 `ThinkBookVPC.kext` 与 `SSDT-KBC0-MicMute.aml`，**无需额外配置 EFI**，直接下载本仓库 Release 附带或独立发布的 **`ThinkBookToolbox-3.1.5.2.dmg`**，将 `ThinkBookToolbox.app` 拖入「应用程序」即可使用（首次打开若被拦截，右键 → 打开，或终端执行 `xattr -dr com.apple.quarantine "/Applications/ThinkBookToolbox.app"`）。
   - 支持性能模式切换、CPU/GPU 温度与双风扇转速监控、80% 电池养护模式、杜比扬声器调校、全套驱动健康诊断、RTX 5060 视频绿屏一键修复，以及**带 SHA-256 校验与三码自动保留的一键 OpenCore EFI 自动更新**（详见[完整图文使用教程](https://github.com/Yangcheng811/thinkbook-toolbox/blob/thinkbook-16p-2025-g6-adr/README.md)）。
2. **解决 Windows / macOS 双系统时间差 8 小时**：
   - 在 Windows 下右键**以管理员身份运行**本仓库的 `Scripts/Fix-Windows-UTC-Time.bat`（写入 `RealTimeIsUniversal = 1` 并立即联网同步）。
3. **拔掉 U 盘直接双系统启动**：
   - 将本 EFI 的 `EFI/OC` 目录复制到内置硬盘 ESP 分区的 `\EFI\OC`（**不要覆盖 `\EFI\Microsoft`**），通过 `bcdedit` 或主板 BIOS 新增指向 `\EFI\OC\OpenCore.efi` 的 UEFI 启动项并置顶即可。
4. **可选：关闭或切换开机跑码 `-v`（纯净苹果 Logo 启动）**：
   - **推荐方式**：直接在 **ThinkBook 16p G6 Toolbox → 驱动（或 设置 → 通用）** 中一键开关 **「以 `-v` 啰嗦模式启动」**（自动备份并安全校验 `config.plist`，重启生效）。
   - **手动方式**：从 `NVRAM > Add > 7C436110-AB2A-4BBB-A880-FE41995C9F82 > boot-args` 中去掉 `-v` 并将 `Misc > Debug > Target` 设为 `3`。以后排障在 OpenCore 选 macOS 时按住 `Win + V`（`Cmd + V`）也可临时单次跑码。
5. **可选：重新开启 UEFI 安全启动（已实测通过）**：
   - 在 `config.plist` 中开启 `UEFI > Quirks > DisableSecurityPolicy = True`（`Misc > Security > SecureBootModel` 仍保持 `Disabled` 以兼容 NullMoth 驱动）；
   - 自签一张 RSA-2048 SHA-256 代码签名证书，对 `EFI/OC/` 下全部 8 个 `.efi`（`OpenCore.efi`、`HfsPlus.efi`、`OpenCanopy.efi`、`OpenRuntime.efi`、`ResetNvramEntry.efi`、`ParadePortReset.efi`、`MtkBtReset.efi`、`NullMothSafe.efi`）签名；
   - 在 BIOS 中进入 **Setup Mode**（清空密钥），在 Windows 下用 PowerShell 将联想原厂 `dbxDefault`、`dbDefault` + 自签证书追加写入 `db`，再写回原厂 `KEKDefault` 和 `PKDefault`，重启进 BIOS 打开 Secure Boot 即可双系统完美共存安全启动。

---

## 贡献者与致谢（Contributors & Credits）

### 项目贡献者
- **[@Yangcheng811](https://github.com/Yangcheng811)** — 项目发起人、ThinkBook 16p 2025（G6 ADR / `21U0`）实机调试与维护
- **Google Antigravity（Gemini 反重力）** — 深度协作完成 EFI 适配、ACPI/DSDT 补丁分析、驱动排障、发布流程与中英双语文档
- **OpenAI Codex** — 深度协作完成 `CoreDisplay` / `AppleBacklight` / `NVRMFB` 二进制逆向分析与核显最低亮度黑屏纯 EFI 修复补丁（`-rmbprobefloor`）

### 开源致谢与许可

本配置站在众多开源黑苹果项目之上，特此致谢（相关组件原始许可证位于 `LICENSES/` 目录）：

- [Acidanthera / OpenCorePkg](https://github.com/acidanthera/OpenCorePkg) & `Lilu`, `VirtualSMC`, `AppleALC`, `RestrictEvents`, `BlueToolFixup`, `NVMeFix`, `VoodooPS2`, `BrightnessKeys`
- [NullMoth / 1401](https://github.com/nullmoth/1401) & [nvidia-macos-driver](https://github.com/nullmoth/nvidia-macos-driver)（RTX 5060 Metal 3 驱动与 1401 构建工具）
- [watchthelight-labs / WTLWireless](https://github.com/watchthelight-labs/WTLWireless) & [WTLLegionBtFix](https://github.com/watchthelight-labs/WTLLegionBtFix)（MediaTek MT7925 Wi-Fi 7 原生菜单与蓝牙驱动）
- [retropineaple / ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm)（`BTLEAdvFixup` GPL-3.0 与 Tahoe AWDL 协议参考）
- [laobamac / SimpleHDA](https://github.com/laobamac/SimpleHDA)（macOS 26 Tahoe 原版 AppleHDA 动态恢复）
- [AMD-OSX / AMD_Vanilla](https://github.com/AMD-OSX/AMD_Vanilla) & [ChefKissInc / ForgedInvariant](https://github.com/ChefKissInc/ForgedInvariant)
- [VoodooI2C / VoodooI2C](https://github.com/VoodooI2C/VoodooI2C) & [USBToolBox / kext](https://github.com/USBToolBox/kext)
- [dortania / OpenCore-Install-Guide](https://dortania.github.io/OpenCore-Install-Guide/)
