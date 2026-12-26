# RazerConfig · Universal Razer Mouse Configuration Tool

**Windows x64 · 公开正式版 v1.0.7** | [下载 / Download](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.7) · [预发布 / Pre-release v1.0.8-rc2](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.8-rc2) · [毒蝰 V3 Pro 实验性帧同步 / Experimental Frame Sync](https://github.com/qimosakuyu/ViperV3ProFirmwareTools/releases/tag/v1.17.00-r3c)

![RazerConfig Preview](assets/preview.png)

轻量、离线的 Windows x64 原生 Win32 雷蛇鼠标配置工具（零外部运行时依赖），内置中英文双语界面，采用简洁六页竞技布局（基础设置 / 高级传感器 / 按键 / 按键映射 / 帧同步 / 工具）。**原厂固件开箱即用，无需刷机**；若设备刷有 `0B:86` livehook 固件（如 Viper V3 Pro v1.15.09/v1.16.00/v1.17.00、DeathAdder V3 v1.03.00 等），则自动开放实时传感器寄存器项；若检测到支持硬件帧同步（`0B:86` `op=0x10/0x11/0x12`，如 Viper V3 Pro `v1.17.00-r3c`），「帧同步」页自动解锁控制与实时遥测。

An offline, lightweight native Win32 x64 configuration utility for Razer gaming mice (`VID 0x1532`) with bilingual EN/ZH UI and a clean 6-tab layout (Basic, Advanced Sensor, Buttons, Button Mapping, Frame Sync, Tools). **Works out of the box on stock firmware**; automatically enables live sensor register controls on `0B:86` livehook firmware and unlocks the **Frame Sync** tab (`op=0x10/0x11/0x12`) with live telemetry on compatible firmware such as Viper V3 Pro `v1.17.00-r3c`.

> **当前回报率能力表**：[POLLING_AUDIT.md](POLLING_AUDIT.md)。[旧版测试记录](docs/UPDATE_REPORT.md) 仅供历史对照。

> **独立非官方工具 · 风险自担提示 / Unofficial Independent Tool · Use at Your Own Risk**
>
> `RazerConfig` 为独立社区开源原生 Win32 HID 配置工具，**与 Razer Inc.（雷蛇）及任何硬件厂商无任何隶属、授权或背书关系**；名称中的“Razer”仅用于客观说明兼容的第三方硬件（`VID 0x1532`）。当前版本已加固协议与未知 PID 只读标灰保护，并启用 `-Wall -Wextra -Werror` 编译门禁，但**部分机型及功能尚未完成全量实机核验**——正式使用前请在本机运行 `.\build.ps1` 重新编译、备份原配置并完成实机核验。修改板载配置、传感器寄存器或搭配第三方 `0B:86` livehook/帧同步固件均存在配置异常、硬件/续航异常或违反赛事/反作弊规则的风险。**本软件按“现状”（AS IS）提供，不附带任何担保；使用前请阅读文末[《法律与免责声明》](#法律与免责声明--legal--liability-disclaimer)，一切风险由使用者自担。**
>
> `RazerConfig` is an independent, unofficial open-source Win32 HID utility **not affiliated with, authorized, sponsored, or endorsed by Razer Inc. or any hardware vendor**; "Razer" is used solely in a nominative sense to identify compatible `VID 0x1532` hardware. While protocol gating, `-Wall -Wextra -Werror` builds, and Read-Only mode for unknown PIDs are enforced, **not all models and firmware revisions have been validated on physical hardware**. Run `.\build.ps1` locally, back up existing settings, and verify on your own hardware before daily use. Modifying onboard settings, sensor registers, or pairing with third-party `0B:86` livehook/Frame Sync firmware carries risk of misconfiguration, hardware/battery anomalies, or anti-cheat/tournament non-compliance. **PROVIDED "AS IS" WITHOUT WARRANTY; READ THE FULL [LEGAL & LIABILITY DISCLAIMER](#法律与免责声明--legal--liability-disclaimer) BEFORE USE. YOU ASSUME ALL RISK.**

### v1.0.7 正式版更新（Tier-3 传感器原生白名单、00B3/00A4 权限收口与安全加固）

**本版本在整合此前全部回报率与配置安全加固的基础上，新增 Tier-3 传感器白名单并收紧共享 8K 接收器默认 SPI 权限。** 普通设置原厂固件开箱即用，无需刷机；部分机型与实验性仅回报率路由尚未完成全量实体鼠标复测。请确认窗口标题含 **RazerConfig v1.0.7**（正式版）或 **RazerConfig v1.0.8-rc2**（当前预发布版）。

- **v1.0.8-rc2 防抢占、防变砖 3 道工程护栏（离线验收通过，未做真机）**：（1）**单实例互斥锁**（`Local\RazerConfig_SingleInstance_v1`，含管理员/普通用户 `ERROR_ACCESS_DENIED` 拦截、词边界 CLI 参数解析与同路径窗口唤起）；（2）**雷云 3/4/2 后台进程分级只读检测**（核心 HID 进程如 `RazerAppEngine.exe` / `Razer Synapse 3.exe` / `razer_elevation_service.exe` / `RzActionSvc.exe` 触发状态栏短前缀提示与全部 3 条写入入口写前二次确认，伴随服务仅状态栏提示，绝不强杀用户进程）；（3）**事件驱动 USB/HID 热插拔监听**（`RegisterDeviceNotificationW` 双向注册 HID/USB，按 `VID_1532` 与蓝牙 `VID&00021532` 长度安全过滤，到达 500 ms / 拔出 250 ms 防抖 + 1.8 s 兜底重扫 + 修复唤醒定时器 ID 冲突），同时加固静态链接、ASLR/DEP 与 `SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32)`。

- **配置备份、导入、草稿与系统加载安全加固（P1-01/02/03 & P2-01/02/03 & P2-A/B）**：覆盖已有有效 `.rzp`/`.v3p` 备份时若当前快照缺失字段或跨低配机型则拒覆保原件；导入新配置后仅保留真正休眠草稿（含帧同步锁帧率与底座 `pairedPid` 隔离），防旧草稿刷新复活；全跳过与零字段空配置不再清空当前未保存编辑；封堵 `-1` 非法值导入校验绕过；静止死区（`220`）与高 DPI 平滑（`221`）新增「未收录 / 保持原值」只读占位项；`setupapi.dll` 与 `comctl32.dll` 统一锁定仅从 System32 加载，并补齐按键映射两层数量一致性校验与全 17 键离线回归。

- [逐 PID 核查与官方资料](POLLING_AUDIT.md)：91 个驱动配置，区分 USB、普通接收器、高回报率接收器及蓝牙。配件最高 8K 不表示配对鼠标、原装接收器或有线模式也支持。
- 5 个新增 PID 能力分级：Basilisk V4 HyperSpeed 原装接收器 00EA、有线 00EB（最高 33K DPI、12 键映射）与 Naga V3 Pro 有线 00E7、原装接收器 00E8（最高 50K DPI，按键映射上限 `MAX_MAP_BUTTONS` 扩至 40 完整容纳 33 键）已开放 DPI、5 档位、休眠/低电/充电与按键映射（仍禁写 `0B:86` SPI，回报率最高 1K，仅 00EB 开放 250 Hz）；Mouse Dock V2 Pro 00F1 仍保持实验性**仅回报率**，仅在配对查询确认唯一在线的 00E3 或 00E8 时开放最高 8K。上述新增路径均为离线模拟验证，尚未做实体鼠标复测，请勿在操作期间切换配对。
- 0x00C3（DeathAdder V3 Pro 专用无线变体）从 1K 修正为最高 8K，仅 V2；0x00C2 有线和 0x00B7 普通接收器上限不变。
- 新增 Basilisk V4 Pro 0x00E2（USB）及 0x00E3（2.4 GHz），均最高 8K，实验性**仅支持回报率**。接收器设置和真实出报仍需设备复测。未开放配置导入、DPI、映射或传感器寄存器写入。
- 离线测试使用模拟 HID，不等于真机认证。91 个配置做 413 次顺序切换，另做 420 次高档跨档、420 次丢确认恢复和 231 次高档越界拦截。0x0095 仅测蓝牙固定档。
- 保留多机型经典协议优先路径及 0x0091、0x009E（有线 V2 模式按 OpenRazer 双写 0x1F，经典回退不触发）的第二条 V2 设置。
- 修正部分 1K 设备的协议选择，按已知机型区分两次设置与独立存储槽；0x00B3 和 0x00C3 在 V2 下的保存值由接收器确认，无法取得基线时不写入。兼容性参考 [OpenRazer 鼠标驱动](https://github.com/openrazer/openrazer/blob/master/driver/razermouse_driver.c)，不代表厂商保证。
- 下拉框可能是未应用的草稿。底部显示 PID、协议和设备报告的回报率；设备读回 500 Hz 不证明电脑实际收到了 500 Hz 的移动事件。写入失败后先刷新，核对当前值和存储值，不能假设已成功回滚。
- 从可写目录运行 RazerConfig.exe --zh --poll-log 可选择记录诊断。默认不记录；启用后在当前工作目录新建 poll-*.txt，含计时、PID、回报率命令与回复、测速汇总，不记录光标坐标或序列号，不上传。
- 记录原档位，选定同一只鼠标和同一种连接，分别在 1000、500 Hz 下应用并刷新。每次重新进入第三页「主机回报间隔」，开始测速后持续画圈约 5 秒，保持窗口在前台。比较稳定读数和间隔（约 1 ms 与 2 ms）。完成后按需恢复原档位。该测量反映 Windows 移动事件，不是 USB 总线测量。

**Release v1.0.7:** Adds Tier-3 sensor SPI whitelists (`DEV_SPI_PAW3399` for 6 PIDs, `DEV_SPI_FOCUSX26K` for 2 PIDs) and tightens shared 8K proxy dongles (`0x00B3`/`0x00A4`) to block `0B:86` SPI by default until paired mouse PID probing is verified, while retaining all prior Polling RC2–RC6 hardening, profile backup overwrite protection, post-import draft reconciliation (respecting Frame Sync FPS lock and dock pairing isolation), empty/all-skipped import guards, `-1` preset validation hardening, read-only unlisted placeholders for Rest deadzone / High-DPI smooth, System32-restricted DLL loading (`setupapi.dll` / `comctl32.dll`), and symmetric dual-layer mapping count validation. Unlocks DPI, 5-stage DPI, sleep/battery/charging, and button mapping (`MAX_MAP_BUTTONS` expanded to 40 for 33-slot side plates) for Basilisk V4 HyperSpeed (`00EA`/`00EB`) and Naga V3 Pro (`00E7`/`00E8`) while keeping `0B:86` SPI blocked; keeps experimental polling-only gating for Basilisk V4 Pro (`00E2`/`00E3`) and Mouse Dock V2 Pro (`00F1`, up to 8K for a single confirmed `00E3` or `00E8` peer only). Do not switch pairings during use. Offline tests use simulated HID devices, not every physical mouse. The footer separates a draft from device readback. For comparison, start a new host timing measurement at each rate. Optional --poll-log writes a local diagnostic file in the working directory. Restore the original setting manually after testing.

普通设置不需要刷机。帧同步不是所有鼠标的通用功能，仅在检测到兼容固件和设备时开放。此版本已做 Windows 离线回归，未用实体鼠标验证。8K 需单独开启。切换至帧同步会取消未应用的手动帧率选择，并显示已读取的预设值。

Stock settings do not require a firmware change. Frame Sync requires compatible hardware and firmware. It is experimental, off by default, and 8K is a separate opt-in. Tested offline, not on a physical mouse.

帧同步开启、待恢复、故障锁存或写入结果未确认时，禁止直接修改、导入或随 DPI/回报率重放高级帧率预设。写入后回读失败、已识别设备返回不支持或遥测超时，不等于已经关闭。先刷新遥测，确认关闭且无待恢复或故障，才可改帧率。首次探测即明确不支持的机型不套用此互锁。未读到原厂帧率预设时，不从关闭态启动帧同步。关闭和清故障可能需要等到下一安全时隙，请以新遥测为准。

## 支持特性 / Capabilities

- **多机型自动识别与未知型号只读标灰 / Multi-device PID Table & Read-Only Unknown PIDs**：内置 Viper、DeathAdder、Basilisk、Cobra、Naga、Orochi、Pro Click 与 HyperPolling Wireless Dongle (`0x00B3`) 等常见实机 PID，准确区分原装 1K 无线接收器与原生 8K 设备、以及双模有线充电状态；未收录的 `VID 0x1532` 设备自动进入只读标灰模式（可查看与导出，传输层与界面层双重禁止写入）。
- **TXID 自动探测与休眠隔离 / TXID Auto-Probe**：连接时按 `defaultTx -> 0x1F -> 0x3F` 探测鼠标通信通道（`00:81` / `00:87`），`RECEIVER_TX = 0xFF` 不参与鼠标自动探测；除接收器外，仅 0x0091 允许指定格式的第二条回报率设置；按 PnP 容器/父节点去重同一物理鼠标的多个 `MI_xx` 接口，并支持多设备共存时自动绑定首个响应设备。
- **协议自适应回退与回滚保护 / Protocol Fallbacks & Rollback**：
  - 回报率：根据设备型号选择传统协议或 V2。V2 专用设备不回退到旧式写入，已确认超时或 I/O 故障不会触发另一协议的盲写。未知机型和蓝牙固定档位不开放修改。
  - DPI：优先锁定 `04:86` 多档表（80B / 38B 自动探测并在写后沿用锁定长度回读，容忍非 V3P 鼠标归零或新档固件填充保留字），不支持时自动回退 `04:85` / `04:05` 单 XY DPI，并按机型 `maxDpi` 限幅。
  - LOD 与动态灵敏度：自动探测 `0B:85` 非对称 LOD 能力（不支持非对称的机型仅显示低/中/高三档），区分原厂未校准 `mode=0` 与对称低档，并在失败时上报回滚告警；`0B:92` / `0B:93` 读取受 `valid[11]` 门控。
- **设备能力分级 / Capability Gating**：已纳入 Mouse Dock Pro (`0x00A4`) 与 HyperPolling 8K 接收器 (`0x00B3`) 的代理上限提示（35K DPI 受配对鼠标限制；`0x00B3`/`0x00A4` 因共享接收器暂缺实机配对 PID 探测，默认移除 `DEV_SPI_ALLOW` 并拦截 `0B:86` 写操作，仅在通过 `0B:86` 只读探针动态验证配对鼠标为受支持定制补丁固件后放行 SPI/帧同步，切设备或断开时自动重新锁死，同时完整保留 8K 回报率、DPI、按键映射与接收器 LED 控制）；AA/AAA 干电池机型跳过 `07:84` 充电查询（`0x00E0` 暂待公开 OpenRazer/FreeRazer 数据库进一步确认）；蓝牙 `0x0095` 固定 125 Hz 只读；仅 6 款确认带可配置指示灯的接收器/底座（`0x00B3`/`0x00A4`/`0x00E6`/`0x00C1`/`0x00BF`/`0x009F`）开放接收器 LED 控制；Gen-3 机型（如 Viper V4 Pro `0x00E5`/`0x00E6`）默认屏蔽 PAW3950 SPI 寄存器；PAW3399（6 PID，`DEV_SPI_PAW3399`）与 Focus X 26K（2 PID，`DEV_SPI_FOCUSX26K`）仅按反汇编实测白名单放行对应寄存器。
- **硬件帧同步页（Tab 5 / Frame Sync）**：支持 `0B:86` `op=0x10`（下发模式/提前量/P 跨度）、`op=0x11`（25 字节实时遥测：锁定状态、连续锁定计数、`cur_p`/`want_p`/`p_nom`、`last_err_us`、峰峰值抖动、调节次数、故障总数、无线时隙、采样边沿与读取时刻、回报率与 `D=1/D=2` 分频模式）、`op=0x12`（清零统计计数；清除故障锁存由 `op=0x10` bit 2 执行）。不支持该协议的原厂固件、旧版 livehook 或未知 PID 自动灰显保护，不开放帧同步写入。
- **配置文件 / Profiles (`.rzp` / `.v3p`)**：导出为 `RazerProfile 2`（`.rzp`），兼容导入 `ViperProfile 1` 与 `ViperProfile 2`（`.v3p`），跨设备导入时自动限幅至当前设备 `maxDpi`。

## 编译与离线验收 / Build and Test

```powershell
pwsh -NoProfile -File .\build.ps1
```

默认使用 MinGW-w64 GCC（`-Wall -Wextra -Werror -mwindows -Os -s`），支持通过环境变量 `RAZERCONFIG_GCC` 或 `-Compiler` 参数指定编译器。脚本自动运行 `check-settings.c`、`check-transport.c`、`check-polling.c`、`check-pid-matrix.c`、`check-tools-extra.c`、AMD64 PE 文件头与架构校验（不是数字签名）以及 `--selftest --en` / `--selftest --zh`，确认无进程占用后输出 `RazerConfig.exe`。

可用 `RazerConfig.exe --preview --zh` 或 `--preview --en` 进行离线预览（不访问任何 HID 设备）。

完整法律边界、商标声明与风险自担条款详见文末[《法律与免责声明》](#法律与免责声明--legal--liability-disclaimer)。

## 高级传感器逐档说明

以下按 **RazerConfig v1.0.7** 的界面顺序。档位名和数值来自界面；「原厂」是预设标签，不表示每只鼠标的出厂值都相同。「可能」是需要实际对比的取舍，不是实测成绩。高级页同时包含**原厂协议项**和 **Livehook 项**：后者不刷兼容固件一般不可用；前者同样要设备能读回，不支持则灰显。未知机型默认只读。

### 1. 传感器帧率（Livehook）

传感器拍帧和电脑收报告是两件事。20,000 FPS 档不等于 20,000 Hz 的 USB 回报率。

| 界面选项 | 有什么用 | 有什么代价或限制 |
|---|---|---|
| 20,000 FPS | 选择高采样预设，用来比较快速移动与起手表现 | 不代表实测恒定 20K；无线可能更耗电，也不保证比原厂更低延迟。 |
| 13,000 FPS 候选 | 提供较低固定帧率方向的对照预设 | 名称里的 13K 是候选值，不是仪器测量。 |
| 动态 | 让固件按内部策略选择采样强度 | 状态切换时表现可能变化，做固定帧率对照时不容易归因。 |
| 出厂高帧 | 用高帧方向的既有配方做对照 | 不是把整只鼠标恢复出厂；不同模式原值可能不一样。 |
| 固件高帧 | 选择固件模式表中的另一套高帧配方 | 与 20K 档或出厂高帧不是同一预设，不保证排序或实际档速。 |
| 固件高 CPI | 选择固件为高 CPI 路径使用的配方 | 不会提高最高 DPI；不一定更适合低 DPI。 |
| 固件模式 2 | 保留固件表中的另一组原生组合，方便对照 | 没有一手数据能证明它的频率或延迟优势，别把编号当等级。 |
| 固件低功耗 | 比较偏省电的模式组合 | 采样或唤醒表现可能改变；续航提升没有测定。 |
| 自定义配置 | 显示读到了未收录组合 | 是状态提示，不是可写入的第 9 档。 |

### 2. 动作同步 / Motion Sync（Livehook）
- **关**：作为不使用同步滤波的对照，追求未经该设置处理的响应；报告间速度波动可能更明显。
- **开**：让采样和报告节奏按设备支持方式配合，看看曲线是否更均匀；响应和手感可能变化，不保证增加固定的延迟，也不是无线、USB 和传感器的三端帧锁。

### 3. CPI 降档（Livehook）
- **默认**：保留该预设的降档行为，适合当基线；不同速度或模式下的表现需要实测。
- **关闭**：避免这条降档策略介入，用来比较低速微瞄；细微噪声可能更明显。不改变你设定的 DPI 或设备上限。

### 4. 落地平滑（Livehook）
- **6.25 ms 极短**：用较短的落地滤波预设，方便频繁抬鼠后迅速重定位；落垫重或表面粗时可能更容易看到跳动。
- **12.5 ms 适中**：介于极短与保守档，适合先比较跟手与落地稳定；仍可能感觉到一点过渡。
- **450 ms 原厂**：选界面标作原厂的保守配方；落垫过渡可能更明显。不要把标签当成已经测到的半秒输入延迟。
- **固件高 CPI**：使用另一组高 CPI 配方；不同垫面或 DPI 不一定同样舒服。
- **模式原值 / 自动**：显示未收录的当前配方，或保留原样；它不是一个可写入的统一“自动”开关。上述毫秒数均为界面标签。

### 5. 动态灵敏度、灵敏度曲线和起效阈值（原厂协议）
- **动态灵敏度关 / 开**：关能作为固定灵敏度的基线；开能兼顾慢速微调与快速转向，代价是同样移动距离可能因手速不同而得到不同输出。
- **经典**：从较传统的加速手感开始试，适合逐步熟悉；快甩时容易超过原本习惯的转向量。
- **自然**：用于比较更柔和的变化；如果想要很明确的快速转向变化，可能觉得不够强。
- **跳跃**：适合比较阈值附近更明显的倍率变化；速度刚好在边缘时可能手感跳变。
- **自定义**：支持时用五个控制点调预览，按「重置曲线」回到平直曲线，不是恢复整只鼠标出厂值。控制更细，但陡峭曲线会让微调难复现。
- **起效阈值**：控制当前曲线何时介入。过低，慢速微瞄也可能触发；过高，快速转向才有机会触发。预览不是各机型的速度标定。

### 6. 传感器角度档位（原厂协议）
支持时可在 **−44° 到 +44°** 内旋转追踪坐标轴；**0°** 是不加旋转的对照。斜握时可用小角度补偿；换握姿或借给别人时可能整体跑偏。它不会自动把曲线拉直。

### 7. 无线休眠（原厂协议）
设置静置多久进入无线休眠。**短一些**有利于闲置省电，但可能更常遇到唤醒；**长一些**减少反复睡醒，但闲置耗电可能增加。**0 秒**按机型实际行为核对，不把它解释成通用的永久不休眠。有线版不适用。

### 8. 低电量阈值（原厂协议）
本工具接受 **5%–100%**。设高一点能更早提醒充电，也可能提前出现告警；设低一点平时干扰少，但留的充电时间较短。它不是电池容量设置。

### 9. 静止死区（Livehook）
- **全关（Raw）**：更容易看到极轻的位移，适合做微动对照；桌面震动和静态抖动也更容易显出来。
- **轻度（原厂）**：偏向平衡微动与防抖；细小起手仍可能被过滤一点。
- **强防震**：倾向压住静止时的细碎抖动；特别小的主动微调也可能被吞掉。

### 10. 直线修正（Livehook）
- **关**：尽量保留原始轨迹，适合作为竞技瞄准基线；人手抖动不会靠这项遮盖。
- **开**：接近直线的移动可能更容易拉直；斜向微调或画弧时可能失真。不是“传感器角度”。

### 11. 禁止传感器休眠（Livehook）
- **关**：允许内部使用省电状态；静置后第一次移动可能受唤醒过程影响。
- **开**：在支持路径上抑制传感器睡眠，用来对比重复起手；无线耗电可能增加，也不代表无线链路永远在线或唤醒必然零延迟。

### 12. 接收器灯效（原厂协议）
- **模式 0**：保留设备定义的基础模式；不能保证所有接收器都表示关灯。
- **连接状态**：适合快速判断是否已连接；灯色不是信号强度读数。
- **电量指示**：方便不打开软件看电量等级；颜色、常亮与否取决于接收器。
- **低电警示**：更关注电量是否跌到警戒线；不适合随时读剩余比例。有线鼠标不提供接收器灯效。

### 13. 高 DPI 平滑（Livehook）
- **全关（Raw）**：用来对比关闭这一层平滑后的细节；高 DPI 下手抖和底噪更容易显现，不等于整个数据链零滤波。
- **轻度（原厂）**：只做轻度平滑方向的基线；微小快速变化可能没那么明显。
- **中度**：在高 DPI 下进一步压住细碎波动；瞬态手感可能比轻度柔一些。
- **重度**：适合主要在意线条稳定的对比；更可能牺牲手感的直接性，留意急停和微调。

**两套 r4 固件的额外边界：** Livehook 让兼容软件能实时调整已识别的项目，免去每改一项就刷一次；这不等于原厂固件开放了所有写入。毒蝰 r4 的模式表压缩与设置重放也不是硬件帧同步：切档、唤醒、完全断电及回滚的实际表现仍需逐项验收。刷写中途报错时不要反复试刷；先保留当前错误文字、包版本与文件摘要，再区分设备状态和打包问题。

## 法律与免责声明 / Legal & Liability Disclaimer

### 1. 非官方声明与商标指示性使用 / Non-Affiliation & Nominative Trademark Notice
本项目（`RazerConfig`）为独立社区开源工具，**与 Razer Inc.（雷蛇）、PixArt Imaging 或任何其他硬件/软件厂商均无任何隶属、合作、授权、赞助或背书关系**。项目名称及文档中出现的 `Razer`、`Viper`、`DeathAdder`、`Basilisk`、`Cobra`、`Naga`、`Orochi`、`Pro Click`、`HyperPolling`、`Mouse Dock Pro`、`Focus Pro`、`Synapse`、`PixArt`、`Windows` 等名称与标识均归其各自权利人所有，仅作指示性/描述性使用，用以说明所支持的 `VID 0x1532` 硬件设备兼容性。

`RazerConfig` is an independent community open-source utility and is **not affiliated with, associated with, authorized, sponsored, or endorsed by Razer Inc., PixArt Imaging, or any other vendor**. All trademarks, brand names, and product names—including "Razer" in the project name—are the property of their respective owners and are used strictly in a nominative, descriptive manner to indicate hardware compatibility with `VID 0x1532` devices.

### 2. 独立洁净室实现与零厂商专有资产 / Clean-Room Interoperability & Zero Proprietary Assets
本仓库为完全独立编写的开源 Win32 HID 工具，**不包含、不链接、亦不分发**任何 Razer Synapse 专有程序、官方驱动、动态库、美术资源或设备固件。本项目旨在提供面向用户自有硬件的轻量离线互操作与配置管理能力。若使用者选择将本工具配合第三方实验固件（如 `0B:86` livehook 或硬件帧同步固件）使用，须另行遵守对应项目的许可与免责条款。

This repository is an independently written, clean-room open-source Win32 HID utility. It **does not contain, link against, or distribute** any proprietary Razer Synapse binaries, official drivers, libraries, assets, or device firmware. Its sole purpose is lightweight, offline interoperability and configuration for hardware lawfully owned by the user. Use with any third-party experimental firmware (such as `0B:86` livehook or Frame Sync firmware) is optional and subject to that project's own disclaimers.

### 3. 风险自担（硬件、配置、固件联动与数据） / Full Assumption of Risk
通过 USB/HID 协议读取或写入外设板载参数及实时寄存器存在固有风险。使用者下载、编译或运行本工具即视为知晓并**自行承担全部风险**，包括但不限于：
- 因固件版本差异或未验证机型导致的 HID 通信异常、板载配置/DPI/按键映射损坏或无法恢复；
- 传感器追踪异常、异常耗电、电池衰减、休眠唤醒故障、接收器灯效异常或硬件故障；
- 与第三方自定义固件联动使用所引发的设备损坏、变砖或官方保修/RMA 失效；
- 配置文件（`.rzp` / `.v3p`）丢失或操作系统 USB/外设稳定性问题。

Communicating with peripherals over low-level USB/HID protocols carries inherent risk. By compiling or running `RazerConfig`, **you expressly assume all risks**, including without limitation: corrupted onboard profiles, DPI tables, or button mappings; unexpected HID behavior across firmware revisions; tracking, sleep/wake, LED, power-draw, or battery anomalies; hardware malfunction or voided manufacturer warranty/RMA (especially when paired with third-party firmware); and data or configuration loss.

### 4. 电竞赛事与反作弊合规责任 / Esports, Anti-Cheat & Tournament Compliance
本工具提供的动态灵敏度曲线、传感器角度旋转、按键重映射、底层传感器寄存器调节及硬件帧同步控制等功能，可能受到特定游戏服务条款、反作弊系统或电竞赛事硬件/软件规则的限制。使用者须在参与联机或竞技赛事前自行核实合规性，并独立承担由此产生的一切账号处罚或取消参赛资格的风险。

Features such as dynamic sensitivity curves, sensor angle rotation, button remapping, live sensor register controls, and Frame Sync tuning may be restricted by game Terms of Service, anti-cheat software, or tournament rules. Users are solely responsible for verifying compliance prior to competitive play and assume all risks of account sanctions or disqualification.

### 5. 无担保与责任限制（非商用与实质二次开发许可） / No Warranty & Limitation of Liability (Non-Commercial License)
本项目依据仓库根目录下的 [非商用与实质二次开发许可协议](LICENSE) 发布（可自用、可改 UI 与底层逻辑，严禁商用及原样搬运换皮）。在适用法律允许的最大范围内：
- **按“现状”提供**：本软件及文档按“现状”（AS IS）提供，不附带任何明示或默示担保（含适销性、特定用途适用性、兼容性、准确性或不侵权担保）。
- **无赔偿责任**：在任何情况下，作者或贡献者均不对因使用或无法使用本软件所导致的任何直接、间接、附带、特殊、惩罚性或后果性损害承担责任（包括硬件损坏、保修失效、数据丢失或账号/赛事损失），无论基于合同、侵权（含过失）、严格责任或其他法理。
- **无维护与支持义务**：作者与贡献者不承担任何技术支持、故障修复、设备赔偿或适配未来官方固件/操作系统的义务。

This project is licensed under the [Non-Commercial Personal Use & Substantive Derivative License](LICENSE) (free for personal use, UI customization, and core logic improvements; strictly non-commercial and no verbatim reposting/reskinning). TO THE MAXIMUM EXTENT PERMITTED BY APPLICABLE LAW:

> **THE SOFTWARE AND DOCUMENTATION ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, COMPATIBILITY, AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS, MAINTAINERS, OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES, OR OTHER LIABILITY—WHETHER IN AN ACTION OF CONTRACT, TORT (INCLUDING NEGLIGENCE), STRICT LIABILITY, OR OTHERWISE—ARISING FROM, OUT OF, OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE, INCLUDING HARDWARE MALFUNCTION, ONBOARD MEMORY CORRUPTION, WARRANTY LOSS, BATTERY DAMAGE, DATA LOSS, OR ACCOUNT/TOURNAMENT PENALTIES. THE AUTHORS ASSUME NO OBLIGATION TO PROVIDE SUPPORT, UPDATES, OR MAINTENANCE.**

### 6. 权利人联系与中立处理 / Rights-Holder Notice & Neutral Takedown
本项目尊重所有第三方的合法知识产权与商标权益。如任何权利人认为本仓库名称、文档或代码涉及侵权，请通过 GitHub Issue 或维护者公开联系方式提供具体说明与权属依据，维护者将本着善意与中立原则及时审查并采取修改或移除措施。

This project respects third-party intellectual property and trademark rights. If any rights holder believes any name, code, or documentation in this repository infringes their rights, please contact the maintainer via GitHub Issues or public profile contact details with specific identification and supporting basis for prompt, good-faith review and remediation or removal.

## 中英使用说明与功能详解 / Bilingual Usage & Feature Guide

- 完整功能开/关对比、专业术语说明、大白话解读及中英使用步骤，请查看：[USAGE_AND_FEATURES_ZH_EN.md](./USAGE_AND_FEATURES_ZH_EN.md)
- Full Chinese/English feature breakdown (ON vs OFF, technical + plain language) and step-by-step usage guide: [USAGE_AND_FEATURES_ZH_EN.md](./USAGE_AND_FEATURES_ZH_EN.md)

---

## Tier-3 传感器原生解放明细 / Tier-3 Native Sensor Unlock Matrix (PAW3399 & Focus X 26K)

所有寄存器地址与档位均从对应官方原厂固件二进制反汇编实证提取，**绝不混用不兼容的 PAW3950 寄存器，也绝不伪造芯片不支持的 20K/13K 帧率**：

| 传感器家族 / 适用鼠标 | 已解放的原生 SPI 选项（大白话 + 寄存器） | 为什么这样分 / 安全护栏 |
|---|---|---|
| **PAW3399 (Focus+ 20K)**<br>毒蝰终极版 (007A/007B)<br>毒蝰 8KHz (0091)<br>炼狱蝰蛇 V2 Pro (007C/007D)<br>炼狱蝰蛇 V2 有线 (0084) | 1. **Motion Sync（运动同步）**：b13:0x48 bit 0（0xDC=关 / 0xDD=开）<br>2. **禁止传感器休眠（常驻唤醒）**：b00:0x40 bit 7（1=强制不休眠 / 0=允许休眠）<br>3. **PAW3399 原生帧率档位**：b07:0x42（0x2F=高速有线 8K 级 / 0x32=标准无线省电档） | 传输层严格白名单放行 0D:48、00:40、07:42，拦截所有 PAW3950 专属寄存器与 Frame Sync 指令；读改写前校验原值 |
| **Focus X 26K (PAW3395 系)**<br>炼狱蝰蛇 V3 极速版 (00C4/00C5) | 1. **禁止传感器休眠（常驻唤醒）**：b00:0x40 bit 7（1=强制不休眠 / 0=允许休眠）<br>2. **Focus X 26K 原生帧率档位**：b07:0x42 + b06:0x62（0x29/0x20=高帧竞技档 / 0x53/0x10=标准省电档）<br>3. **修复**：移除错误的 b13:0x48 SPI 探测/写入（Focus X 26K 的 Motion Sync 走雷蛇原生 0B:10/0B:90 协议） | 传输层严格白名单放行 00:40、07:42、06:62，探测探针自动改读 00:40；拦截所有不兼容寄存器 |

---

## 一张表看懂：怎么区分我的鼠标？（完全不会分不清 / 绝不写错）

每只雷蛇鼠标芯片里都烧录了唯一的硬件身份证号（USB PID）。插上电脑后，**驱动和固件会自动认身份证，绝对不会张冠李戴**：

1. **驱动自动按芯片分流**：RazerConfig 读到 PID 后，自动只显示和放行这颗芯片实证支持的选项；不兼容的寄存器在界面灰掉的同时，**底层传输层也会硬拦截（发包数 = 0）**，物理上不可能写错寄存器。
2. **刷固件也不会刷错**：每个解锁固件升级器都保留原厂 PID 校验，插错鼠标根本点不亮更新按钮。
3. **只有 2 个驱动，记一句话就够**：**毒蝰 V4 Pro 用专属的 ViperV4ProConfig.exe，其余所有雷蛇鼠标通吃 RazerConfig.exe**。

| 鼠标型号（硬件 PID） | 芯片平台 | 用哪个驱动 | 对应解锁固件仓库 | 刷完后自动解放的功能（不刷也能用基础 DPI / 回报率 / LOD） |
|---|---|---|---|---|
| **毒蝰 V4 Pro** (00E5/00E6) | Focus Pro 50K Gen-3 | **ViperV4ProConfig.exe** | [ViperV4ProFirmwareTools](https://github.com/qimosakuyu/ViperV4ProFirmwareTools) | 原生 1-DPI 精调 + 4 档大白话手感预设（原厂柔稳 / V3P 干脆 / 16K 极脆锁相 / 自由异步裸感）+ 防休眠 + 完整帧同步 |
| **毒蝰 V3 Pro / 毒蝰 V2 Pro / 毒蝰 Mini SE / 蝰蛇 V3 Pro / 蝰蛇 V3 有线** | PAW3950 (Focus Pro 30K/35K) | **RazerConfig.exe** | [ViperV3ProFirmwareTools](https://github.com/qimosakuyu/ViperV3ProFirmwareTools) / [ViperV2ProFirmwareTools](https://github.com/qimosakuyu/ViperV2ProFirmwareTools) / [ViperMiniSEFirmwareTools](https://github.com/qimosakuyu/ViperMiniSEFirmwareTools) / [DeathAdderV3ProFirmwareTools](https://github.com/qimosakuyu/DeathAdderV3ProFirmwareTools) / [DeathAdderV3WiredFirmwareTools](https://github.com/qimosakuyu/DeathAdderV3WiredFirmwareTools) | **全项解放**：8 档传感器帧率（含 20K / 13K 候选 / 动态）+ 硬件 Frame Sync（**仅毒蝰 V3 Pro 实验版支持**）+ Motion Sync + 防休眠 + 直线修正 + CPI 降档 + 落地恢复 + 静止死区 + 高 DPI 平滑 |
| **炼狱蝰蛇 V4 Pro** (00BE/00BF) | PAW3950 (Focus Pro 45K Gen-2) | **RazerConfig.exe** | [DeathAdderV4ProFirmwareTools](https://github.com/qimosakuyu/DeathAdderV4ProFirmwareTools) | **仅原厂支持项**：配套固件仓目前仅提供 SUIT `#radio` 离线阈值差分，暂不含 `0B:86` 实时 SPI 钩子与帧同步 |
| **毒蝰有线版** (0078) | PMW3389 | **RazerConfig.exe** | [ViperWiredFirmwareTools](https://github.com/qimosakuyu/ViperWiredFirmwareTools) | **自动识别为 PMW3389**：硬件角度旋转微调 (±30°) + 禁止传感器休眠 + 直线修正 + 静默高度（实验性，RAM 仅限当前会话） |
| **毒蝰终极版** (007A/007B)<br>**毒蝰 8KHz** (0091)<br>**蝰蛇 V2 Pro** (007C/007D)<br>**蝰蛇 V2 有线** (0084) | PAW3399 (Focus+ 20K) | **RazerConfig.exe** | [ViperUltimateFirmwareTools](https://github.com/qimosakuyu/ViperUltimateFirmwareTools) / [Viper8KFirmwareTools](https://github.com/qimosakuyu/Viper8KFirmwareTools) / [DeathAdderV2ProFirmwareTools](https://github.com/qimosakuyu/DeathAdderV2ProFirmwareTools) / [DeathAdderV2WiredFirmwareTools](https://github.com/qimosakuyu/DeathAdderV2WiredFirmwareTools) | **自动识别为 PAW3399**：Motion Sync（0D:48）+ 禁止传感器休眠（00:40）+ PAW3399 原生 2 档帧率（0x2F 高速 8K 级 / 0x32 标准无线档） |
| **蝰蛇 V3 极速版** (00C4/00C5) | Focus X 26K (PAW3395 系) | **RazerConfig.exe** | [DeathAdderV3HyperSpeedFirmwareTools](https://github.com/qimosakuyu/DeathAdderV3HyperSpeedFirmwareTools) | **自动识别为 Focus X 26K**：禁止传感器休眠（00:40）+ Focus X 26K 原生 2 档帧率（0x29 高帧竞技档 / 0x53 标准省电档）+ 原生协议 Motion Sync |
| **其余 75+ 款雷蛇鼠标 / 接收器（总计 91 个 PID）** | 原厂通用协议 | **RazerConfig.exe** | 无需刷固件 | 自动只开原厂安全项（DPI / 回报率 / LOD / 电量 / 休眠 / 按键），高级 SPI 全部锁定防误写 |

---

### 本版校验信息（当前预发布 v1.0.8-rc2 / 正式版 v1.0.7）
- **当前构建（v1.0.8-rc2，未做真机）**：`RazerConfig.exe`（332,800 字节，AMD64 静态链接单文件，ASLR/DEP 加固）
  - SHA-256：`393E5277131963C92A98F4888FCCC6C6BC0E86BB72F9DAAFAFE35839B7B95DCA`
  - 离线验收：check-settings 4638/4638、check-transport 286/286、check-polling 25/25、check-tools-extra 16/16、PID 矩阵 91/91（413 次回报率切换 0 失败）、--selftest --en/--zh 全部通过（`-Wall -Wextra -Werror` 0 警告，含 3 道护栏 10 项离线断言；注：本版尚未做实体鼠标真机联调）。
- **公开正式版（v1.0.7）**：`RazerConfig.exe`（320,512 字节），SHA-256：`393E5277131963C92A98F4888FCCC6C6BC0E86BB72F9DAAFAFE35839B7B95DCA`

<!-- LEGAL-NOTICE:START -->
## 安全红线与免责声明 / Safety Redline & Disclaimer
- **使用前自检 / Pre-Use Check**：修改底层寄存器前请先导出配置备份；知晓非官方工具可能影响保修，风险自担。
- **非官方与零原厂二进制 / Non-Affiliation & No Binaries**：独立社区研究项目，与 Razer Inc. 及 PixArt Imaging 无隶属关系，不含亦不分发任何受版权保护的原厂固件镜像；依据本仓 [LICENSE](LICENSE)（非商用许可）按原样（AS-IS）提供，反作弊与赛事合规由用户自负。
- **免费防骗 / Free & Anti-Scam**：完整源码与脚本均在 GitHub 免费获取，严禁商用与二手平台付费倒卖；作者不提供付费售后，请警惕二次打包篡改。
- **权利人通道与完整条款 / Contact & Full Terms**：权利人如有异议请通过 [GitHub Issues](https://github.com/qimosakuyu/RazerConfig/issues) 联系核实处理；完整条款见 [DISCLAIMER.md](https://github.com/qimosakuyu/qimosakuyu/blob/main/DISCLAIMER.md)。
<!-- LEGAL-NOTICE:END -->
