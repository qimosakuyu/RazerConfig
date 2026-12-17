# RazerConfig · Universal Razer Mouse Configuration Tool

**下载与功能说明：** [v1.0.3 最新发布](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.3) · [传感器与高级功能指南](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.3#传感器与高级功能指南)。先用原厂固件检查基础功能；高级传感器项与硬件帧同步页由设备回报能力门控。 独立实验固件：[毒蝰 V3 Pro 硬件帧同步 v1.17.00-r3b](https://github.com/qimosakuyu/ViperFirmwareTools/releases/tag/v1.17.00-r3b) · [毒蝰 V3 Pro v1.16.00-r4](https://github.com/qimosakuyu/ViperFirmwareTools/releases/tag/v1.16.00-r4) · [炼狱蝰蛇 V3 有线](https://github.com/qimosakuyu/DeathAdderV3WiredFirmwareTools/releases/tag/v1.03.00-r4)。

> **未实机测试免责声明 / Untested on Real Hardware Disclaimer**
>
> 当前源码已针对 DeathAdder V3 Pro（`0x00B6`/`0x00C2` 有线、`0x00B7`/`0x00C3` 原装 1K 无线、`0x00B3` HyperPolling 8K 接收器）及常见雷蛇鼠标完成协议层与 UI 联动加固，并启用 `-Wall -Wextra -Werror` 严格编译门禁；**在正式使用前请在本机运行 `.\build.ps1` 重新编译生成 `RazerConfig.exe` 并完成实机核验**。未知 `VID 0x1532` PID 默认严格**只读且界面编辑项与“应用”按钮自动标灰**，仅支持查看与导出，禁止下发写入命令。请在使用前先备份原配置，修改板载配置或搭配自定义 livehook 固件刷写均需自担风险。
>
> This release hardens protocol compatibility and UI gating for DeathAdder V3 Pro (`0x00B6`/`0x00C2` wired, `0x00B7`/`0x00C3` stock 1K wireless, `0x00B3` HyperPolling 8K dongle) and common Razer mice under `-Wall -Wextra -Werror`. **Run `.\build.ps1` locally to rebuild `RazerConfig.exe` and verify on physical hardware before daily use.** Unknown `VID 0x1532` PIDs default to strict **Read-Only mode with edit controls and Apply visibly greyed out**. Back up existing settings before applying changes; use at your own risk.

![RazerConfig Preview](assets/preview.png)

轻量、离线的 Windows x64 原生 Win32 雷蛇鼠标配置工具（零外部运行时依赖），内置中英文双语界面，采用简洁五页竞技布局（基础设置 / 高级传感器 / 按键 / 按键映射 / 帧同步）。**原厂固件开箱即用，无需刷机**；若设备刷有 `0B:86` livehook 固件（如 Viper V3 Pro v1.15.09/v1.16.00/v1.17.00、DeathAdder V3 v1.03.00 等），则自动开放实时传感器寄存器项；若检测到支持硬件帧同步（`0B:86` `op=0x10/0x11/0x12`，如 Viper V3 Pro `v1.17.00-r3b`），「帧同步」页自动解锁控制与实时遥测。

An offline, lightweight native Win32 x64 configuration utility for Razer gaming mice (`VID 0x1532`) with bilingual EN/ZH UI and a clean 5-tab layout (Basic, Advanced Sensor, Buttons, Button Mapping, Frame Sync). **Works out of the box on stock firmware**; automatically enables live sensor register controls on `0B:86` livehook firmware and unlocks the **Frame Sync** tab (`op=0x10/0x11/0x12`) with live telemetry on compatible firmware such as Viper V3 Pro `v1.17.00-r3b`.

> **最新更新报告与支持设备总表**：详见 [UPDATE_REPORT.md](UPDATE_REPORT.md)（当前已收录 **84 个 PID / 57 款独立雷蛇鼠标 + 2 款独立 8K 接收器/底座**，含每款基础设置上限与能力门控明细）。

## 支持特性 / Capabilities

- **多机型自动识别与未知型号只读标灰 / Multi-device PID Table & Read-Only Unknown PIDs**：内置 Viper、DeathAdder、Basilisk、Cobra、Naga、Orochi、Pro Click 与 HyperPolling Wireless Dongle (`0x00B3`) 等常见实机 PID，准确区分原装 1K 无线接收器与原生 8K 设备、以及双模有线充电状态；未收录的 `VID 0x1532` 设备自动进入只读标灰模式（可查看与导出，传输层与界面层双重禁止写入）。
- **TXID 自动探测与休眠隔离 / TXID Auto-Probe**：连接时按 `defaultTx -> 0x1F -> 0x3F` 探测鼠标通信通道（`00:81` / `00:87`），`RECEIVER_TX = 0xFF` 严格隔离给无线接收器命令；按 PnP 容器/父节点去重同一物理鼠标的多个 `MI_xx` 接口，并支持多设备共存时自动绑定首个响应设备。
- **协议自适应回退与回滚保护 / Protocol Fallbacks & Rollback**：
  - 回报率：优先探测 `00:C0`（兼容 2 字节与 1 字节回复格式；无线双槽写入失败时自动回滚运行时槽位；短回复 `-2`、不支持 `5`、失败 `3`、零载荷 `2` 可安全回退经典 `00:85`/`00:05`，真实 I/O 错 `-1` 与超时 `4` 绝不误回退；原生 HyperPolling 机型禁止写入回退 `00:05`）。
  - DPI：优先锁定 `04:86` 多档表（80B / 38B 自动探测并在写后沿用锁定长度回读，容忍非 V3P 鼠标归零或新档固件填充保留字），不支持时自动回退 `04:85` / `04:05` 单 XY DPI，并按机型 `maxDpi` 限幅。
  - LOD 与动态灵敏度：自动探测 `0B:85` 非对称 LOD 能力（不支持非对称的机型仅显示低/中/高三档），区分原厂未校准 `mode=0` 与对称低档，并在失败时上报回滚告警；`0B:92` / `0B:93` 读取受 `valid[11]` 门控。
- **设备能力分级 / Capability Gating**：已纳入 Mouse Dock Pro (`0x00A4`) 与 HyperPolling 8K 接收器 (`0x00B3`) 的代理上限提示（35K DPI 受配对鼠标限制；`0x00B3`/`0x00A4` 的 `DEV_SPI_ALLOW` 因共享接收器暂缺实机配对 PID 探测而保留并受 `probeSensorHook()` 门控）；AA/AAA 干电池机型跳过 `07:84` 充电查询（`0x00E0` 暂待公开 OpenRazer/FreeRazer 数据库进一步确认）；蓝牙 `0x0095` 固定 125 Hz 只读；仅 6 款确认带可配置指示灯的接收器/底座（`0x00B3`/`0x00A4`/`0x00E6`/`0x00C1`/`0x00BF`/`0x009F`）开放接收器 LED 控制；Gen-3 机型（如 Viper V4 Pro `0x00E5`/`0x00E6` Frame Sync、Focus X 26K 等）屏蔽原厂未证实的旧版 SPI 寄存器。
- **硬件帧同步页（Tab 5 / Frame Sync）**：支持 `0B:86` `op=0x10`（下发模式/提前量/P 跨度）、`op=0x11`（25 字节实时遥测：锁定状态、连续锁定计数、`cur_p`/`want_p`/`p_nom`、`last_err_us`、峰峰值抖动、调节次数、故障总数、无线时隙、采样边沿与读取时刻、回报率与 `D=1/D=2` 分频模式）、`op=0x12`（清零统计与故障锁存）。不支持该协议的原厂固件、旧版 livehook 或未知 PID 自动灰显保护，绝不误下发写入。
- **配置文件 / Profiles (`.rzp` / `.v3p`)**：导出为 `RazerProfile 2`（`.rzp`），兼容导入 `ViperProfile 1` 与 `ViperProfile 2`（`.v3p`），跨设备导入时自动限幅至当前设备 `maxDpi`。

## 编译与离线验收 / Build and Test

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

默认使用 MinGW-w64 GCC（`-Wall -Wextra -Werror -mwindows -Os -s`），支持通过环境变量 `RAZERCONFIG_GCC` 或 `-Compiler` 参数指定编译器。脚本自动运行 `check-settings.c`、`check-transport.c`、AMD64 PE 签名校验以及 `--selftest --en` / `--selftest --zh`，确认无进程占用后输出 `RazerConfig.exe`。

可用 `RazerConfig.exe --preview --zh` 或 `--preview --en` 进行离线预览（不访问任何 HID 设备）。

## 免责声明 / Disclaimer

本项目为独立社区开源工具，与 Razer、PixArt 及 Endgame Gear 无任何隶属或背书关系。修改板载或实时寄存器请自担风险。

## 高级传感器逐档说明

以下按 **RazerConfig v1.0.3** 的界面顺序。档位名和数值来自界面；「原厂」是预设标签，不表示每只鼠标的出厂值都相同。「可能」是需要实际对比的取舍，不是实测成绩。高级页同时包含**原厂协议项**和 **Livehook 项**：后者不刷兼容固件一般不可用；前者同样要设备能读回，不支持则灰显。未知机型默认只读。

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
