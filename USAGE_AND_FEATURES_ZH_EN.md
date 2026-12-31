# RazerConfig 雷蛇全系纯 C 轻量驱动

> **日常主力版 / Main · v1.0.8 正式版** · [版本、校验与适用范围 / Verification](VERIFICATION.md)

> RazerConfig — Lightweight Pure-C Win32 Driver for Razer Mice

## 1. 仓库定位与硬件范围 / Overview & Hardware Scope

- **适用型号 / Supported Models**: 覆盖雷蛇主流 PAW3950（Focus Pro 30K/35K/45K）、Focus X 26K（2 款 DEV_SPI_FOCUSX26K 设备）及 PAW3399（Focus+ 20K，6 款 DEV_SPI_PAW3399 设备）全系有线/无线鼠标（毒蝰 V4 Pro 请使用独立仓库 ViperV4ProConfig） / Supports mainstream Razer PAW3950 (Focus Pro 30K/35K/45K), Focus X 26K (2 DEV_SPI_FOCUSX26K PIDs), and PAW3399 (Focus+ 20K, 6 DEV_SPI_PAW3399 PIDs) wired/wireless mice (for Viper V4 Pro, use standalone ViperV4ProConfig)
- **光学传感器 / Optical Sensor**: PAW3950 / Focus X 26K / PAW3399 (Focus+ 20K)
- **配套仓库 / Companion Repo**: https://github.com/qimosakuyu/ViperV3ProFirmwareTools （及各型号独立固件仓库）
- **开源协议 / License**: 自定义非商用与实质二次开发协议（可自用/改 UI/优化底层，严禁商用与原样搬运换皮，详见 LICENSE） / Non-Commercial & Substantive Derivative License (see LICENSE)

## 2. 功能详解（开/关对比 + 专业术语 + 大白话 + English）

> **验证边界 / Evidence boundary:** 以下内容说明配置项的设计意图与协议映射，不是实测效果或兼容性承诺。本仓库本批仅有离线验证，未完成真机功能、延迟、表面兼容性、功耗/续航、睡眠唤醒或断电保持测试。请勿将“开/关有什么用”理解为已测得的性能结论。

### 2.1 回报率 / Polling Rate (125Hz - 8000Hz)

- **开了有什么用（ON）**: 提高回报率（如 2000Hz / 4000Hz / 8000Hz）：鼠标向电脑汇报坐标的间隔缩短（8000Hz 为 0.125ms 一次），高刷显示器下准星拖影与输入抖动更小。
- **关了有什么用（OFF）**: 降低回报率会减少报告频率；CPU 占用、无线功耗、续航和老游戏兼容性变化取决于设备、主机与固件，本仓库未完成这些项目的真机测量。
- **专业术语说明**: 控制 USB HID 中断端点或 2.4GHz 接收器的轮询周期（1000Hz=1.0ms，4000Hz=0.25ms，8000Hz=0.125ms）。高轮询率可压缩采样与帧提交之间的相位量化误差，但对主机 USB 控制器中断调度和无线射频发射占空比要求更高。
- **大白话说明**: 较高回报率缩短报告间隔，但实际输入体验、CPU 负载和耗电变化取决于主机与无线链路；此处不提供未经测量的最佳档位推荐。
- **English Guide**: **Higher (2000Hz–8000Hz):** Shortens USB/RF report intervals down to 0.125ms for lower input jitter on high-refresh monitors, at the cost of higher CPU interrupt load and faster wireless battery drain. **Lower (500Hz–1000Hz):** Maximizes battery life and game compatibility with minimal CPU overhead.

### 2.2 DPI / CPI 档位与独立 X/Y 轴 / DPI Stages & Independent X/Y

- **开了有什么用（ON）**: 启用多档位或独立 X/Y DPI：可一键切换桌面/游戏灵敏度，或分别微调横向（X）与纵向（Y）灵敏度，压枪与横向拉枪手感互不干扰。
- **关了有什么用（OFF）**: 单档位且锁定 X=Y：防误触切档，横纵移动比例严格 1:1，肌肉记忆最稳定。
- **专业术语说明**: 配置光学传感器每英寸计数分辨率（Counts Per Inch）及水平/垂直轴独立缩放寄存器。高原生 DPI（如 1600/3200）配合较低游戏内灵敏度可降低微小位移时的角分辨率量化阶梯感（Pixel Skipping）。
- **大白话说明**: DPI 就是鼠标移一英寸光标走多少格。开独立 X/Y 可以让上下压枪和左右拉枪速度分开调；怕误触切速度就只留 1 个档位、X 和 Y 保持一样。
- **English Guide**: **ON (Multi-Stage / Split X-Y):** Enables quick sensitivity switching and independent horizontal/vertical scaling for recoil control. **OFF (Single Stage, X=Y):** Prevents accidental DPI switches and preserves strict 1:1 muscle memory.

### 2.3 抬鼠高度与非对称中止 / Lift-Off Distance (LOD) & Asymmetric Cut-Off

- **开了有什么用（ON）**: 设为低档（1mm）或开启非对称中止：该设置旨在调整抬起停止追踪与放下恢复追踪的阈值；实际触发高度、表面兼容性及准星微跳变化尚未完成真机验证。
- **关了有什么用（OFF）**: 设为默认/高档或关闭非对称中止：不同鼠垫、脚贴和传感器状态下的兼容性未实测，不保证不会出现断触或丢帧。
- **专业术语说明**: 调节传感器光学表面检测阈值（Lift-Off / Landing Cut-Off Height）。非对称中止允许抬起停止追踪距离大于落下恢复追踪距离，从而抑制高速抬放复位阶段的伪位移脉冲。
- **大白话说明**: 低 LOD 让鼠标一离开垫子就立刻停住，抬鼠回中不飘准星；但垫子表面纹理特殊或脚贴太厚时，调太低可能断触，关掉非对称或调高一档就稳了。
- **English Guide**: **Low / Asymmetric ON:** Stops tracking immediately on lift and delays re-engagement on landing to prevent cursor jitter during mouse resets. **Default / Asymmetric OFF:** Best surface tolerance for textured pads, glass pads, or thicker skates.

### 2.4 硬件移动同步 / Motion Sync (USB/RF Sync)

- **开了有什么用（ON）**: 开启 Motion Sync：设计目标是让传感器采样与 USB/无线轮询节拍对齐；实际同步行为、轨迹平滑度和抖动变化尚未完成真机测量。
- **关了有什么用（OFF）**: 关闭 Motion Sync：传感器按自身自由频率出数，主机来查就直接拿最新值，理论极限延迟可少约半个轮询周期（8000Hz 下平均约 0.06ms / 最坏 0.125ms，1000Hz 下平均约 0.5ms / 最坏 1.0ms）。
- **专业术语说明**: 该配置旨在将光学传感器 SPI 帧采样周期与 USB SOF / 2.4GHz 射频发包时钟对齐，以降低采样时钟与轮询时钟不同步造成的拍频抖动（Polling Interval Jitter）；实际效果和相位等待需真机测量。
- **大白话说明**: 该选项的设计取舍是同步节拍与异步输出；实际跟枪平滑度、延迟差异及不同回报率下的主观感受均未实测，不据此给出竞技场景推荐。
- **English Guide**: **ON:** Intended to phase-align sensor SPI sampling with USB/RF polling intervals; jitter and tracking effects have not been hardware-verified. **OFF:** Theoretical phase estimates are not end-to-end latency measurements.

### 2.5 硬件帧同步与传感器高帧率预设 / Hardware Frame Sync & Sensor FPS Presets
- **开了有什么用（ON）**:
  - **PAW3950（`DEV_SPI_ALLOW`）**：提供 8 个传感器扫描帧率预设（`07:42 / 06:53 / 06:62`），包括 **20,000 FPS**（`0x11,1,1`）、**13,000 FPS 候选**（`0x1A,1,1`）、**动态**（`0x28,3,2`）、**出厂高帧**（`0x14,1,1`）以及 4 个原厂运行时模式表档位；其中**仅毒蝰 V3 Pro 实验固件**额外支持硬件帧同步（Frame Sync）闭环锁定。
  - **PAW3399（`DEV_SPI_PAW3399`）**：提供 2 档原生扫描帧率切换（`07:42`：**高速有线档 0x2F** vs **标准无线档 0x32**）。
  - **Focus X 26K（`DEV_SPI_FOCUSX26K`）**：提供 2 档原生扫描帧率切换（`07:42 + 06:62`：**高帧竞技档 0x29/0x20** vs **标准省电档 0x53/0x10**）。
- **关了有什么用（OFF）**: 切回动态/标准档或关闭帧同步后，传感器恢复原厂节能变频策略，无线续航明显更长。
- **大白话解释**: 打 FPS 追求微调和起手最跟手，直接切高帧档；无线日常办公想省电，切回动态或标准档。

### 2.6 直线修正 / Angle Snapping

- **开了有什么用（ON）**: 开启直线修正：该配置旨在启用传感器直线修正；实际滤波强度、轨迹变化和绘图/游戏效果未实测。
- **关了有什么用（OFF）**: 关闭直线修正（FPS 推荐）：不主动添加该项直线修正，斜向微调和精细跟枪完全不被算法干预。
- **专业术语说明**: 使能光学传感器内部直线预测滤波器（PAW3950 寄存器 0:0x56 写入 0x0D，关闭为 0x00），对低幅值正交轴分量施加抑制阈值以拟合水平/垂直直线。
- **大白话说明**: 开了以后系统会帮你把歪一点的横线/竖线强行掰直，适合绘图或只拉纯水平线；但打 FPS 精细跟枪和斜着拉枪时会感觉被吸附发黏，竞技玩家默认关掉。
- **English Guide**: **ON:** Enables on-sensor straight-line prediction (PAW3950 reg 0:0x56 = 0x0D) to smooth out minor vertical/horizontal wobble. **OFF (Recommended for FPS):** Raw unmodified 1:1 tracking with zero line magnetism.

### 2.7 禁用传感器休眠 / Disable Sensor Rest Mode

- **开了有什么用（ON）**: 开启禁用休眠：该设置旨在请求禁用传感器 Rest 状态；实体设备是否接受、是否仍进入低功耗状态及唤醒延迟变化尚未验证。
- **关了有什么用（OFF）**: 关闭禁用休眠（原厂默认）：原厂模式可能允许传感器进入低功耗状态；具体休眠条件、唤醒行为和续航变化未实测。
- **专业术语说明**: 置位传感器寄存器 `0:0x40` bit 7 的配置请求，意图是影响 Run/Rest 状态转换；是否阻止进入 Rest 状态及首帧唤醒延迟是否变化，需要真机测量。
- **大白话说明**: 打狙架点不动时，原厂鼠标过一会儿会让传感器打个盹，突然出人拉枪那一下会慢半拍。开了禁用休眠就是让传感器一直瞪大眼睛不睡觉，架枪秒拉最跟手；代价是无线掉电会明显变快。
- **English Guide**: **ON:** Requests a change to the sensor Run/Rest setting (sensor reg 0:0x40 bit 7); actual state transitions, wake-up latency and battery effects have not been hardware-verified. **OFF (Stock):** Runtime behavior remains device-dependent.

### 2.8 高 DPI 平滑（波纹控制） / High-DPI Smoothing & Ripple Control（`0D:4F`，PAW3950 专属 4 档）
- **全部可选档位**: 不是简单的开/关，而是 4 档分级调节（`0D:4F` mask `0x83`）：**全关 Raw（`0x00`）**、**轻度原厂（`0x80`）**、**中度（`0x81`）**、**重度（`0x82`）**。
- **大白话解释**: 平时用 400/800/1600/3200 DPI 打游戏直接选 **全关 Raw**，零滤波延迟最干脆；只有在超高 DPI（如 6400+）觉得光标有细微锯齿抖动时，再按需切到中度或重度平滑。

### 2.8.1 动态降频抑制 / CPI Downshift Disable（`05:44` bit6，PAW3950 专属）
- **默认（bit6=0）vs 关闭降频（bit6=1，掩码 `0x40`）**: 该配置用于请求调整 PAW3950 低速微动时的内部跟踪倍率。是否改变动态降频、慢速跟踪表现或功耗尚未完成真机验证。RazerConfig 对所列位域执行按位读改写（RMW），设计上保留其他位；实际设备行为仍需验证。
- **重要边界（炼狱蝰蛇 V4 Pro · `00BE/00BF`）**: `DeathAdderV4ProFirmwareTools` 当前仅提供离线 SUIT 补丁、**不含 `0B:86` 实时 SPI 钩子**，且 `devices.c` 未对 `00BE/00BF` 开放 `DEV_SPI_ALLOW`，因此上述 8 项实时 SPI 调参暂不适用于炼狱蝰蛇 V4 Pro。

### 2.8.2 落地响应 / Landing Response（`0C:4D + 18:54`，PAW3950 专属 4 档）
- **全部可选档位**: **6.25 ms 极短（`0x02/0x02`）**、**12.5 ms 适中（`0x04/0x04`）**、**450 ms 原厂（`0x90/0x90`）**、**固件高 CPI（`0x10/0x10`）**。
- **大白话解释**: 决定鼠标抬起再落回鼠标垫后等多久恢复追踪。低敏 FPS 经常大范围抬鼠回中的玩家，切到 **6.25 ms** 或 **12.5 ms** 后落地秒跟手，不再吞掉刚落地的前几毫米位移。

### 2.8.3 静止微动死区 / Static Deadzone（`06:6B`，PAW3950 专属 3 档）
- **全部可选档位**: **全关 Raw（`0x00`）**、**轻度原厂（`0x20`）**、**强防震（`0x3F`）**。
- **大白话解释**: 控制手搭在鼠标上静止时过滤掉多少微抖。追求极致跟手选 **全关 Raw**；桌面容易震动导致准星微漂时选 **强防震**。

### 2.9 传感器角度校准 / Sensor Rotation (Angle Tuning)

- **开了有什么用（ON）**: 设置旋转角度（如 -10° 到 +10°）：补偿每个人握鼠标时手腕自然偏斜的角度，让水平扫鼠轨迹真正贴合屏幕水平线。
- **关了有什么用（OFF）**: 设为 0°（原厂默认）：按传感器物理安装方向直接输出坐标。
- **专业术语说明**: 在固件或驱动管线中对原始 (dX, dY) 位移矢量施加二维旋转矩阵变换，修正握姿倾角带来的横向扫动斜率偏差。
- **大白话说明**: 很多人握鼠标其实微微歪着几度，横着拉枪准星会斜着往上或往下飘。调一下角度校准就能把歪掉的拉枪线掰平；习惯原始手感的保持 0 度即可。
- **English Guide**: **Non-Zero Angle:** Applies a 2D rotation correction to raw (dX, dY) motion to compensate for natural wrist tilt. **0° (Off):** Raw physical sensor orientation.

### 2.10 Tier-3 原生寄存器白名单模式 / PAW3399 (DEV_SPI_PAW3399) & Focus X 26K (DEV_SPI_FOCUSX26K)

- **开了有什么用（ON）**: 在 RazerConfig v1.0.7 中自动识别 6 款 PAW3399 设备（DEV_SPI_PAW3399）与 2 款 Focus X 26K 设备（DEV_SPI_FOCUSX26K），按反汇编验证的原厂寄存器白名单精准开放防休眠（00:40）、原生帧率档（PAW3399 07:42；Focus X 26K 07:42+06:62）及 PAW3399 移动同步（0D:48），自动屏蔽不兼容的 PAW3950 专属寄存器写入。
- **关了有什么用（OFF）**: 若用错不支持该芯片的旧工具强写 PAW3950 寄存器：可能导致传感器异常或死机（必须重插复位）。
- **专业术语说明**: PAW3399（Focus+ 20K）与 Focus X 26K 的寄存器地址映射与 PAW3950 不同。RazerConfig v1.0.7 通过 DEV_SPI_PAW3399 与 DEV_SPI_FOCUSX26K 能力标志位在传输层与 UI 层双重白名单隔离，确保仅下发经过验证的安全 SPI 指令。
- **大白话说明**: 老一代 Focus+ 20K（PAW3399）和 Focus X 26K 跟新款 3950 芯片内部菜单不一样。驱动会自动认出芯片型号，把防休眠和原生高帧率等安全选项全开给你，同时挡住不兼容的 3950 寄存器防止写卡死。
- **English Guide**: **Enabled Automatically in RazerConfig v1.0.7:** Splits legacy Tier-3 devices into DEV_SPI_PAW3399 (6 PIDs) and DEV_SPI_FOCUSX26K (2 PIDs), unlocking verified Prevent Sleep (00:40), native FPS presets (07:42 / 06:62), and PAW3399 Motion Sync (0D:48) while blocking incompatible PAW3950-only writes.

### 2.11 无线休眠与低电量模式 / Wireless Sleep & Low-Power Threshold

- **开了有什么用（ON）**: 设置较短休眠时间与合理低电量阈值：离开电脑时自动省电，电量告急时提醒充电。
- **关了有什么用（OFF）**: 拉长休眠时间或关闭低电降频：避免打游戏暂停间隙突然休眠或低电量时性能被偷偷砍半。
- **专业术语说明**: 配置无线鼠标 MCU 进入深度休眠的空闲超时（分钟）以及触发低电量节电模式的电池百分比阈值。
- **大白话说明**: 管鼠标闲着多久开始睡觉、剩多少电开始省电。打排位怕切出去回个消息鼠标睡着，就把休眠时间拉长点。
- **English Guide**: **Configured:** Balances wireless battery endurance with idle timeout and low-battery alerts. **Extended / High Threshold:** Prevents unintended sleep or power-saving throttling mid-match.

### 2.12 自定义灵敏度曲线 / Custom Sensitivity Curve

- **开了有什么用（ON）**: 开启自定义曲线：按手速分段动态调整等效灵敏度（类似 RawAccel 思路），慢速稳健微调、快速大角度转身兼得。
- **关了有什么用（OFF）**: 关闭曲线（竞技主流推荐）：全程线性 1:1 输出，最利于形成固定距离的甩枪肌肉记忆。
- **专业术语说明**: 根据瞬时位移速率在驱动配置层面映射非线性增益曲线，实现低速低敏与高速高敏的连续过渡。
- **大白话说明**: 开了就是慢甩慢、快甩快，适合低敏玩家又想轻松 180 度转身；大部分 FPS 玩家还是习惯关掉，保持纯线性 1:1。
- **English Guide**: **ON:** Applies a velocity-based sensitivity curve for steady slow tracking and fast 180° turns. **OFF (Standard FPS):** Pure 1:1 linear input.

### 2.13 本地配置档与离线自检 / Local Profiles & Offline Diagnostics

- **开了有什么用（ON）**: 使用多套配置档与 --selftest：不同游戏一键切换整套参数，并可随时导出诊断日志排查通信问题。
- **关了有什么用（OFF）**: 单配置即开即用：改完直接关闭软件，退出后无需保持程序窗口打开。
- **专业术语说明**: 纯 Win32 C 单文件架构（约 315 KB，无 .NET/Electron/常驻服务），支持本地配置持久化与无硬件离线自检（--selftest --zh / --en）。
- **大白话说明**: 整个驱动就是一个三百多 KB 的小单文件，日常设置不要求雷云常驻。调完直接关掉就行，也能存几套方案给不同游戏切着用。
- **English Guide**: **Zero-Bloat Standalone EXE (~315 KB):** Pure Win32 C with no background daemon, no telemetry, multi-profile save/load, and built-in offline diagnostics (--selftest).

## 3. 文件核对与使用边界 / Verification and limits

日常调参优先使用 [RazerConfig](https://github.com/qimosakuyu/RazerConfig)，先确认设备型号与连接方式。普通设置不要求更新固件。

本轮未做真机刷写、断电恢复或回滚验收。请勿运行实验更新器。鼠标本体和接收器不是同一目标；不要凭左右位置选择。遇到型号、文件用途或校验值不符，请停止并保留记录。进度到 100% 不是退出指令；以明确完成提示为准，状态不明时不要强关、断电或反复重试。回滚文件不能保证救回失联设备。

For everyday settings use RazerConfig. No physical flashing or recovery was verified in this review. Do not run experimental updaters. Identify the actual target, not a tab position. A matching digest confirms file identity only. A progress percentage is not permission to exit; wait for an explicit completion message. Do not force-close, disconnect, or retry on ambiguous status. Rollback is not guaranteed recovery.
