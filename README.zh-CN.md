# Lenovo ThinkBook 16p 2025 (G6 ADR) Hackintosh EFI — AMD Radeon 610M 核显双卡正式版 (`RembrandtGfx`, `v1.2.0-igpu`)

<p align="center">
  <a href="README.md">English</a> | <b>简体中文</b>
</p>

> [!CAUTION]
> **旧测试版 `v0.3.1-alpha`（及驱动源码 `v0.1.0-alpha`）存在严重 Bug，请直接升级至 `v1.2.0-igpu`！**
> `v0.3.1-alpha` 在切换至 `MacBookPro16,1` 后缺少 `displaypolicyd` GMUX 绕过补丁会导致**开机亮背光黑屏**，且缺少 2-CU `GE_PC_ALLOC` OpenGL/Metal 补丁与 `alloclow` 显存回退机制会导致打开「系统设置」等界面时桌面卡死与图标显示 `?`。以上问题均已在 `v1.0.0-igpu` 起（`RembrandtGfx v1.0.0`）彻底修复。

> **分支说明（`igpu-610m-rembrandtgfx` — 核显 + RTX 5060 双显卡正式版 `v1.2.0-igpu`）**
> - 本分支发布 **ThinkBook 16p 2025 G6 ADR (Ryzen 9 8945HX)** 在 **BIOS 混合模式（Hybrid Graphics）** 下的 **AMD Radeon 610M (`1002:164e` / Fire Range `1002:13c0`) 核显 + NVIDIA RTX 5060 双显卡 OpenCore 1.0.9 正式版 EFI**，最新正式版 [`v1.2.0-igpu`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.0-igpu) 基于开源移植的 **`RembrandtGfx.kext` `v1.3.0`**（[源码仓库 `Yangcheng811/raphael-610m-gfx`](https://github.com/Yangcheng811/raphael-610m-gfx)）与 **外科手术式 PAT `PA6=WB`**，与 **NullMoth 3.1 / 3.4.1** 协同运行。
> - 如需 **RTX 5060 独显直连（全程接管 240 Hz 桌面动画与全部渲染）**，请切换到 [`main`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/main) 分支（最新正式版 [`v1.2.8`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/releases/tag/v1.2.8)）。
> - **隐私脱敏**：`EFI/OC/config.plist` 中 `PlatformInfo > Generic` 已脱敏为占位符，**使用前请自行生成 `MacBookPro16,1` 三码**（**切勿直接使用全零 `SystemUUID` 启动，否则 macOS 26 会卡在开机阶段**）。
> - **历史版本入口**：GitHub Releases 仅保留各分支最新正式版，全部历史版本请见 **[版本列表（VERSIONS.md）](VERSIONS.md)**。

---

## 如何选择分支？（`main` 独显直连 vs `igpu-610m-rembrandtgfx` 核显双卡）

> **核心技术背景**：macOS 的桌面与系统动画（`WindowServer`，负责调度中心、程序坞、最小化、Liquid Glass 毛玻璃）**强制运行在物理直连内屏的那张显卡上**，无法在混合模式下由无屏显的独显软件接管。因此两条分支定位完全不同，请按自身场景选择：

| 对比维度 | [`main`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/main)（`v1.2.8` · **独显直连主力版**） | **`igpu-610m-rembrandtgfx`**（`v1.2.0-igpu` · **核显双卡正式版**） |
|---|---|---|
| **BIOS 显卡模式** | **独显直连（Discrete Graphics）** | **混合模式（Hybrid Graphics）** |
| **桌面 / 动画接管** | **RTX 5060（8 GB 显存）全程原生接管** | AMD 610M（2 CU / UMA 共享显存）驱动内屏合成；App Metal 计算与视频解码可分流至 RTX 5060 |
| **多窗口流畅度** | **极佳**（240 Hz + 多开几十个窗口 + 动态壁纸全程丝滑） | 轻中度办公流畅；**16 GB 内存 + 1 GB UMA 下多开重度窗口或动态壁纸时 2-CU 动画会掉帧**（建议 120 Hz + 静态壁纸） |
| **Windows 大型 3A 游戏内存** | **完整 16 GB 可用**（核显关闭不占内存） | BIOS 划走 1 GB / 2 GB UMA（16 GB 机型建议只设 **1 GB** 以保住 Windows 15 GB 内存；32 GB 机型可放心设 **2 GB**） |
| **续航与发热** | 独显常驻，待机功耗较高、续航较短 | **支持核显低功耗驱动 + `MacBookPro16,1` 低电量模式**，轻办公续航更好 |
| **切换双系统便利性** | 若 Windows 想用混合模式需进 BIOS 切换 | **无需来回切 BIOS**，Windows 与 macOS 共用混合模式 |
| **关于本机显示** | `NVIDIA GeForce RTX 5060 Laptop GPU 8 GB` | **原生双行同时显示 `AMD Radeon 610M 1 GB` + `NVIDIA GeForce RTX 5060 Laptop GPU 8 GB`** |

**选型建议：**
- **选 `main`（独显直连，绝大多数用户的日常主力推荐）**：追求 **240 Hz 全程满血丝滑动画**、经常同时打开大量应用 / 使用动态壁纸、**16 GB 内存且需要在 Windows 畅玩大型 3A 游戏**（需要满血 16 GB 内存）。
- **选 `igpu-610m-rembrandtgfx`（核显双卡正式版）**：看重**轻办公低功耗续航**、不想在 Windows/macOS 之间频繁切 BIOS 显卡模式、希望体验 **610M + RTX 5060 原生双卡协同**，或**已升级 32 GB 内存**（可将 BIOS UMA 调至 2 GB 兼顾流畅度与 Windows 内存）。

> [!NOTE]
> **路线图预告 — 未来几周内将合并双分支**：在未来几周内，本项目计划将 `igpu-610m-rembrandtgfx`（核显双卡）与 `main`（独显直连）**合并为单一通用 EFI 分支**，实现一套 EFI 同时无感兼容 BIOS「独显直连」与「混合显卡」两种模式；已安装 **ThinkBook 16p G6 Toolbox** 的用户届时可直接平滑迁移升级。

---

## 实机截图（macOS 26.7.4 Tahoe — 混合 / 双显卡模式）

<table>
  <tr>
    <th width="50%">关于本机（<code>MacBookPro16,1</code> · Ryzen 9 8945HX + 610M &amp; RTX 5060 双显卡原生显示）</th>
    <th width="50%">系统信息（AMD 610M Metal 3 + NVIDIA RTX 5060 协同识别）</th>
  </tr>
  <tr>
    <td width="50%"><img src="assets/igpu-about-this-mac-dualgpu.jpg" alt="关于本机 - AMD Radeon 610M + NVIDIA RTX 5060 双显卡" width="100%"></td>
    <td width="50%"><img src="assets/igpu-system-info.jpg" alt="系统信息 - 双显卡识别" width="100%"></td>
  </tr>
</table>

---

## `v1.2.0-igpu`（最新正式版）更新内容

基于 [`raphael-610m-gfx` `v1.3.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.3.0)（合入社区开发者 **[@Game-5040](https://github.com/Game-5040)** / [`gpumux-610m-macos`](https://github.com/Game-5040/gpumux-610m-macos) 的 GPL-2.0 贡献）与**双卡安全的外科手术式 PAT `PA6=WB` 内核补丁**：

1. **升级 `RembrandtGfx.kext` 至 `v1.3.0` — Fire Range `1002:13c0` 支持、`WindowServer` VRAM 快速通道、真息屏关背光与 SMU 睡眠降频**
   - **AMD Fire Range 610M（`1002:13c0`，锐龙 9000HX）原生支持**：同步识别并伪装 `1002:13c0`，对现有 Raphael `1002:164e` 零回归；
   - **`WindowServer` VRAM 快速通道叠加 GTT v2.5**（默认开启 `cap=180 MB` + `64 MB` 空闲显存安全底线，可用 `-rmbnowsvram` 关闭）：将高频 `WindowServer` 合成热表面留在原生高速 VRAM 中，其余大表面继续走 GTT v2.5（保持 `pool_hits == cpu_zeroes == maps_pruned` 100% 零串图），并新增无锁 O(1) 原生显存遥测（`debug.rmb_vram_free_mb`、`debug.rmb_gtt_skip_ws_vram`）；
   - **息屏真关背光、DMUB 复位竞态修复、可选 `-rmbkeepdsc` 与 SMU 400 MHz 睡眠降频**：息屏时真正关闭 eDP 背光（清 `BL_PWM_CNTL` + `PANEL_BLON` 保留 `VDD`）且与 `-rmbprobefloor`（CSOT `0e77:1659` 0 格微亮不黑屏）100% 兼容；睡眠期自动将 `rmbmingfxclk` 降至 `400 MHz` 醒后恢复；同步提供纯 opt-in `-rmbkeepdsc` 与 `rmbqcshim=1`。
2. **双卡外科手术式 PAT `PA6=WB` 内核补丁（macOS 15.0+ / 26.x）**
   - 停用原 `Algrey / Zormeister` 15.0+ 补丁（原补丁将 `PA6` 设为 `0x07 UC-` 拖慢核显 VRAM/GART），启用仅将 `PA6` 设为 `0x06 WB`、保留 `PA2/PA3/PA7=UC-/UC` 的精确补丁（`89c081e2ffff00ff81ca000001000f30` → `89c081e2ffff00ff81ca000006000f30`），既提速 610M 访存，又完整保护 RTX 5060 `NVRM` MMIO（`caching=1 UC`）。
   - ThinkBook 16p 2025（macOS 26.7.5 `25G450`，610M + RTX 5060 NullMoth 3.4.1）冷启验收：`pool_hits == cpu_zeroes == maps_pruned = 13,401`（零误差）、`rmb_gtt_skip_ws_vram = 58`、`rmb_vram_free_mb = 801 MB`、`alloclarge_fails = 0`，240 Hz ProMotion、0 格微亮、I2C 触控板与 Wi-Fi 7 / 蓝牙全部正常。

---

## `v1.1.0-igpu` 核心更新内容

基于 [`raphael-610m-gfx` `v1.2.1`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.2.1)（GTT 溢流 v2.5）与 **`SSDT-ALIBFix.aml` Rev 2**，**击穿 BIOS 512 MB UMA 显存墙且 100% 零串图，同时修复经 OpenCore 启动 Windows 息屏现代待机无响应问题**：

1. **驱动级池化 GTT 溢流 v2.5（`rmbgttoverflow=3` + `rmbgttcpuzero=1` + `rmbgttprunemaps=2`）— 512 MB 小 UMA 空闲显存 `305.2 MB` 且 100% 零串图**
   - 拦截 610M 专属 `IOAccelResource2::allocMemory`（零影响 RTX 5060），将非直扫 `0x40` 纹理与 App 窗口 `0xc0` `IOSurface` 路由至苹果原生 O(1) 复用池 `orphanedReusableSysMemoryPool`，并通过 `AMDHWDisplay::getDisplayPipeTransactionFlip` 保护活动扫描输出帧缓冲；
   - 将异步 `SDMA0_PAGE` 清零升级为命中池后立即执行**同步 CPU `bzero` + `flushProcessorCacheForOut()`** 并调用原生 **`IOAccelMemory::pruneOrphanedMappings()`** 清理旧孤儿 GPU VA 映射，杜绝漏清零与 PTE 错用，同时将 `gartUsedBytes` 压降超一半（`338.5 MB / 6.0 GB`）；
   - 512 MB BIOS UMA 实机冷启实测：**`pool_hits == cpu_zeroes == maps_pruned`（`26,735 / 26,735`，差值 `0`）**、**`vramFreeBytes = 305.2 MB / 512 MB`**、**`alloclarge_fails = 0`**、`vramEvictionWaitTime = 0`、`Swap = 0`、SysMem 复用率 **93%**，Dock 与 Apps 图标 100% 正常零串图、零 `gpuRestart` / WATCHDOG。
2. **修复经 OpenCore 启动 Windows 息屏现代待机（S0ix）无响应（`SSDT-ALIBFix.aml` Rev 2，112 B）**
   - 补齐 `If (_OSI ("Darwin"))` 隔离判断，macOS 维持返回 `Zero`，Windows 等非 Darwin 系统完整转发 `\_SB.XLIB(Arg0, Arg1)`（与 `main` 分支字节码一致），双向实机验收 macOS 启动与 Windows 长时间自动息屏唤醒均正常。

---

## `v1.0.8-igpu` – `v1.0.9-igpu` 核心更新内容

基于 [`raphael-610m-gfx` `v1.1.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.1.0)，带来两项核显体验重大改进：

1. **纯 EFI 彻底修复核显内屏最低亮度黑屏（`-rmbprobefloor`，CSOT `MNG007DA6-2` / `0e77:1659` 专属）**
   - 精确定位核显 0 格「黑屏但背光未熄」实为 `CoreDisplay` 写 `brightness-probe = 0` → `linear-brightness-probe = 6590` → 归一化 `0` → `SetLinearBrightness(0)` 压黑画面；
   - `RembrandtGfx.kext v1.1.0` 在启用 `-rmbprobefloor` 后，仅针对面板 `0e77:1659` 且仅在活动视频流开启、非关屏/非断电状态下将 `brightness-probe 0 -> 1`（`7405` / 线性 `0.013826`），实现 **0 格微亮不黑屏、滑块无闪黑/回跳、零用户态常驻进程**，不干扰任何息屏/睡眠/关机断电逻辑。
2. **SMU 13.0.5 `GFXCLK` 锁底频优化（`rmbmingfxclk=1600`）与小 UMA 遥测**
   - 新增 `PPSMC_MSG_SetSoftMinGfxclk` / `GetGfxclkFrequency` 控制接口，默认开机设置 `rmbmingfxclk=1600` 消除 610M 空载 `600 MHz` 爬频延迟，轻中度桌面交互流畅度明显提升（支持运行时 `sysctl debug.rmb_gfxclk` / `debug.rmb_min_gfxclk` 动态查看与调节）；
   - 同时内置小 UMA 显存分配计数遥测（`debug.rmb_alloclow_*` / `debug.rmb_alloclarge_*`）与默认关闭的实验性 GTT 溢流研究开关（`debug.rmb_gttoverflow=0`）。

---

## `v1.0.0-igpu`（基础正式版）核心特性

基于 [`raphael-610m-gfx` `v1.0.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.0.0)，彻底修复 `v0.3.1-alpha` 中的严重问题并完善体验：

1. **彻底修复 `MacBookPro16,1` 开机亮背光黑屏（`displaypolicyd` GMUX 绕过）**
   - 在 `RembrandtGfx.kext`（`umdpatch.cpp`）新增运行时页面补丁，绕过 `/usr/libexec/displaypolicyd` 对 `MacBookPro16,1` 的 GMUX 板号匹配，彻底解决 `v0.3.1-alpha` 亮背光黑屏死等 `AppleMuxControl` 的严重 Bug，同时完整保留原生 **电池低电量模式** 与 **240 Hz ProMotion**（可用 `-rmbnodpdpatch` 关闭）。
2. **彻底修复 2-CU 桌面无响应与图标显示 `?`（`GE_PC_ALLOC` Metal + OpenGL 双补丁）**
   - 同时为 `AMDRadeonX6000MTLDriver` 与 `AMDRadeonX6000GLDriver` 打上 `GE_PC_ALLOC 0x3ff -> 0x7e` 补丁，解决 610M 2-CU 参数缓存过订阅导致的「打开系统设置卡死、图标显示 `?`、GPU VM Fault 循环」问题（可用 `-rmbnopcalloc7e` 关闭）。
3. **新增「关于本机」原生双显卡同时显示 + 真实显卡型号名**
   - 在 `EFI/OC/config.plist` 中将核显 `model` 修正为真实名称 **`AMD Radeon 610M`**；
   - 在 `RembrandtGfx.kext`（`umdpatch.cpp`）新增零磁盘修改的 `cs_validate_page/range` 运行时补丁，放行 `System Information.app` 与 `AboutExtension.appex`（`SPInfoDisplayList`）对无屏显第二显卡的 GMUX/内建总线过滤，**无需修改任何系统文件**即可在「关于本机」与「系统设置 → 通用 → 关于本机」原生显示 **`AMD Radeon 610M 1 GB`** 与 **`NVIDIA GeForce RTX 5060 Laptop GPU 8 GB`**（可用 `-rmbnoaboutdualgpu` 关闭）。
4. **移植 `alloclow / allocboth` 小显存回退机制并清理调试参数**
   - 在 `probe.cpp` 中移植 `wzh4869` 的 `alloclow / allocboth` 显存回退逻辑（版本无关符号解析，支持低位 256 MB BAR0 + 高位全显存联合非连续分配），大幅减少 512 MB–1 GB 小显存下的分配失败与纹理换页（可用 `-rmbnoalloclow` 关闭）；
   - 移除 `boot-args` 中的 `debug=0x100` 与 `-rmbsubmitscan`，并默认加入 **`-rmbnodisklog`** 关闭每 0.5 秒一次的内核磁盘 `fsync` 调试日志，降低日常后台抖动。

---

## 历史版本已集成的核心能力（`v0.2.0-alpha` – `v0.3.1-alpha`）

- **原生电池「低电量模式」（`MacBookPro16,1`）与真实 CPU 名称（`AMD Ryzen 9 8945HX`）**：`revpatch=sbvmm,cpuname`。
- **MediaTek MT7925 原生高速双向隔空投送（AirDrop）与 5 GHz WPA3 热点**：集成 `WTLWireless.kext` v0.15.5 原生 `awdl0` 引擎（80 MHz VHT 2×2 MCS 9 + 64 帧 A-MPDU + `MtkAwdlBurstDetector`，Mac → iPhone 实测 **35.84 MB/s 零丢包**，[`Yangcheng811/WTLWireless@tahoe-awdl-airdrop`](https://github.com/Yangcheng811/WTLWireless/tree/tahoe-awdl-airdrop)）与 `BTLEAdvFixup.kext` v0.9.13（冷启动 IRK 零 `STATUS 712` 修复，[`Yangcheng811/ForbiddenItlwm@mt7925-btleadv`](https://github.com/Yangcheng811/ForbiddenItlwm/tree/mt7925-btleadv)，GPL-3.0）。
- **内屏原生 240 Hz + ProMotion（60–240 Hz VRR）eDP DSC 解锁**：进桌面后双击运行一次 **`Scripts/install-240hz-edid.command`** 并重启即可解锁 `60 / 120 / 165 / 240 Hz` 与 ProMotion（加 `-rmbno240` 关闭）。
- **AMD `XHC1` USB 3.0 与双系统热重启 USB/蓝牙双保险**：内置自研 OpenCore UEFI 预引导驱动 **`ParadePortReset.efi` v1.1**（源码见 `Scripts/ParadePortReset/`，双半体精准单口 VBUS 断电重启 Port 1，根治双系统双向热重启外接 U 盘 `SET_ADDRESS_FAILURE`、零影响同 Hub 接收器与蓝牙）+ **`MtkBtReset.efi` v1.1**（源码见 `Scripts/MtkBtReset/`，新增主动 `ConnectController` 强制递归枚举防懒枚举漏复位，根治双向热重启蓝牙死锁）+ `WTLWirelessBt` 内核级脏 RAM CONNV3 自愈、`HCI 0x1001` 探活与 **`-mtkbtaltmac`** 纯 RAM 双系统 MAC 隔离 + 定制 `UTBMap.kext` + 禁用 `XHC1` UAS Streams 内核补丁。
- **`collect_stb` 40 秒 `WindowServer` 死锁灰屏修复** 与 **DarkWake ~21 秒黑屏修复**。
- **NullMoth 3.1 / 3.4.1（RTX 5060）双显卡协同共存**：610M 标记 `isLowPower = true`，RTX 5060 标记 `isRemovable = true`（支持在访达「显示简介」勾选「首选外部 GPU」，或执行 `defaults write -g GPUSelectionPolicy preferRemovable && defaults write com.apple.Metal deviceNameMatch "NVIDIA"` 全局默认 Metal 分流至 RTX 5060）。

---

## 硬件限制与流畅度调优建议

1. **BIOS UMA 显存与刷新率建议**：
   - **16 GB 内存用户（兼顾 Windows 大型游戏）**：建议 BIOS 将核显显存设为 **`1 GB`**（保留 Windows 15 GB 内存），并在 macOS 中将刷新率设为 **`120 Hz`**、使用**静态壁纸**（动态壁纸会持续占用 610M 2-CU 与显存带宽）；
   - **32 GB 内存用户**：可将 BIOS 核显显存设为 **`2 GB`**，多开窗口的动画流畅度会显著提升；
   - **重度多开 / 追求 240 Hz 满血动画**：推荐直接使用 [`main`](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/tree/main) 分支的 **BIOS 独显直连** 方案。
2. **ACPI S3 休眠**：本机 BIOS 仅提供 Windows S0ix 现代待机，未暴露 macOS 所需 ACPI S3，请使用「关闭显示器（息屏）」代替系统休眠。
3. **RTX 5060 在线视频播放绿屏 / 间歇黑屏（NullMoth v3.4.1 / Blackwell NVDEC）**：若在 Chrome 等浏览器播放部分在线视频（如 B 站 1080P 60 帧）时出现全屏深绿（[nvidia-macos-driver #472](https://github.com/nullmoth/nvidia-macos-driver/issues/472) / [#519](https://github.com/nullmoth/nvidia-macos-driver/issues/519)），或在开启 `NVMTL_NVENCVT=1` 后出现间歇黑屏，可执行以下命令禁用 NVDEC 硬解（无需改动 EFI，完整保留 Metal 渲染、240 Hz 显示与 NVENC 编码，Ryzen 9 8945HX 16C/32T 软解流畅）：
   ```bash
   sudo sed -i '' '/^NVMTL_NVENCVT=/d;/^NVMTL_NO_NVDEC/d' /Library/GPUBundles/nvmtl/nvrm610.conf
   printf 'NVMTL_NO_NVDEC=1\nNVMTL_NO_NVDEC_HEVC=1\n' | sudo tee -a /Library/GPUBundles/nvmtl/nvrm610.conf
   killall VTDecoderXPCService 2>/dev/null || true
   ```
   执行后按 `Cmd+Q` 完全重启浏览器即可生效；也可直接在 **[`ThinkBook 16p G6 Toolbox v3.1.5.2`](https://github.com/Yangcheng811/thinkbook-toolbox/releases/tag/v3.1.5.2) → 驱动** 页面一键检测并切换*（同步内置 `OpenCanopy Theme Studio v1.0.1`、GPL-3.0 [橘雪莉主题](https://github.com/Yangcheng811/Tachibana-Sherry-OpenCore-Theme)、EFI 自动更新器与 `-v` 开关）*。*（升级 NullMoth 驱动时可能覆盖 `/Library/GPUBundles/nvmtl/nvrm610.conf`，升级后需重新确认。）*

---

## 当前 EFI 配置摘要

- **`boot-args`**：
  ```text
  -v keepsyms=1 nvfb=1 nvaccel=1 nvfbheads=4 nvfbhotplugpoll=3 -nvkmsnosmooth amfi_get_out_of_my_way=0x1 amfi=0x80 ipc_control_port_options=0 gfxrst=4 -vi2c-force-polling mtkfe=native mtknativeif=1 revpatch=sbvmm,cpuname nmxaudio=2 ps2kbdonly=1 ps2rst=0 -lilubetaall -rmbnousb4sleep -rmbnohalt -rmbnomode2 -rmbnosleep -rmbnodispsleep -rmbnolinkwatch -rmbnopresdiag -rmbnodmubpoll -btleadv -btleadvnodupfilter -btleadvlocalkeys -btleadvirklist -rmbnodisklog -mtkbtaltmac -rmbprobefloor rmbmingfxclk=1600 rmbgttoverflow=3
  ```
- **`Booter > Quirks > ResizeAppleGpuBars`**：`10`
- **PAT 内核补丁（15.0+）**：`Surgical | _mtrr_update_action / _pat_init | Fix PAT PA6=WB (keep PA2/3/7 UC) | 15.0+`（已启用，替代原 `Algrey / Zormeister 15.0+`）
- **驱动源码仓库**：[`Yangcheng811/raphael-610m-gfx`](https://github.com/Yangcheng811/raphael-610m-gfx)（Tag: [`v1.3.0`](https://github.com/Yangcheng811/raphael-610m-gfx/releases/tag/v1.3.0)）。

---

## 贡献者与致谢（Contributors & Credits）

### 项目贡献者
- **[@Yangcheng811](https://github.com/Yangcheng811)** — 项目发起人、ThinkBook 16p 2025（G6 ADR / `21U0`）实机调试与维护
- **Google Antigravity（Gemini 反重力）** — 深度协作完成 EFI 适配、核显驱动移植、SMU/显存优化、发布流程与中英双语文档
- **OpenAI Codex** — 深度协作完成 `CoreDisplay` / `AppleBacklight` / `NVRMFB` 二进制逆向分析与核显最低亮度黑屏纯 EFI 修复补丁（`-rmbprobefloor`）

### 开源致谢
- 上游核显驱动架构：[caoshiyuan0211-blip / winmax2-2022-6800u-hackintosh](https://github.com/caoshiyuan0211-blip/winmax2-2022-6800u-hackintosh)（`RembrandtGfx`）
- Fire Range `1002:13c0`、`WS VRAM Fast-Path`、`-rmbkeepdsc`、息屏真关背光、DMUB 复位修复、SMU 睡眠降频与外科手术式 PAT `PA6=WB` 验证：**[@Game-5040](https://github.com/Game-5040)**（[`gpumux-610m-macos`](https://github.com/Game-5040/gpumux-610m-macos)，GPL-2.0；[`raphael-610m-gfx#1`](https://github.com/Yangcheng811/raphael-610m-gfx/issues/1)）
- 2-CU `GE_PC_ALLOC` 与 `alloclow` 显存回退参考：RLuf 610M patches & `wzh4869/Radeon-680M-Hackintosh`
- 其余平台组件与开源许可：见 `LICENSES/` 目录及 [`main` 分支文档](https://github.com/Yangcheng811/ThinkBook-16p-2025-G6-ADR-Hackintosh/blob/main/README.zh-CN.md)。
