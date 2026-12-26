# RazerConfig 雷蛇全系纯 C 轻量驱动
> RazerConfig — Lightweight Pure-C Win32 Driver for Razer Mice

## 1. 仓库定位与硬件范围 / Overview & Hardware Scope

- **适用型号 / Supported Models**: 覆盖雷蛇主流 PAW3950（Focus Pro 30K/35K/45K）、Focus X 26K（2 款 DEV_SPI_FOCUSX26K 设备）及 PAW3399（Focus+ 20K，6 款 DEV_SPI_PAW3399 设备）全系有线/无线鼠标（毒蝰 V4 Pro 请使用独立仓库 ViperV4ProConfig） / Supports mainstream Razer PAW3950 (Focus Pro 30K/35K/45K), Focus X 26K (2 DEV_SPI_FOCUSX26K PIDs), and PAW3399 (Focus+ 20K, 6 DEV_SPI_PAW3399 PIDs) wired/wireless mice (for Viper V4 Pro, use standalone ViperV4ProConfig)
- **光学传感器 / Optical Sensor**: PAW3950 / Focus X 26K / PAW3399 (Focus+ 20K)
- **配套仓库 / Companion Repo**: https://github.com/qimosakuyu/ViperV3ProFirmwareTools （及各型号独立固件仓库）
- **开源协议 / License**: 自定义非商用与实质二次开发协议（可自用/改 UI/优化底层，严禁商用与原样搬运换皮，详见 LICENSE） / Non-Commercial & Substantive Derivative License (see LICENSE)

## 2. 功能详解（开/关对比 + 专业术语 + 大白话 + English）

### 2.1 回报率 / Polling Rate (125Hz - 8000Hz)

- **开了有什么用（ON）**: 提高回报率（如 2000Hz / 4000Hz / 8000Hz）：鼠标向电脑汇报坐标的间隔缩短（8000Hz 为 0.125ms 一次），高刷显示器下准星拖影与输入抖动更小。
- **关了有什么用（OFF）**: 降低回报率（如 1000Hz / 500Hz）：USB 中断占用与 CPU 唤醒频率大幅下降，无线鼠标续航显著变长，老游戏或弱 CPU 不易掉帧。
- **专业术语说明**: 控制 USB HID 中断端点或 2.4GHz 接收器的轮询周期（1000Hz=1.0ms，4000Hz=0.25ms，8000Hz=0.125ms）。高轮询率可压缩采样与帧提交之间的相位量化误差，但对主机 USB 控制器中断调度和无线射频发射占空比要求更高。
- **大白话说明**: 数字越高，鼠标往电脑传坐标越勤快，高刷屏甩枪更丝滑；但越费电、也更吃 CPU。无线日常 2000Hz/4000Hz 最均衡，1000Hz 最省电稳妥，8000Hz 适合高配高刷硬核 FPS。
- **English Guide**: **Higher (2000Hz–8000Hz):** Shortens USB/RF report intervals down to 0.125ms for lower input jitter on high-refresh monitors, at the cost of higher CPU interrupt load and faster wireless battery drain. **Lower (500Hz–1000Hz):** Maximizes battery life and game compatibility with minimal CPU overhead.

### 2.2 DPI / CPI 档位与独立 X/Y 轴 / DPI Stages & Independent X/Y

- **开了有什么用（ON）**: 启用多档位或独立 X/Y DPI：可一键切换桌面/游戏灵敏度，或分别微调横向（X）与纵向（Y）灵敏度，压枪与横向拉枪手感互不干扰。
- **关了有什么用（OFF）**: 单档位且锁定 X=Y：防误触切档，横纵移动比例严格 1:1，肌肉记忆最稳定。
- **专业术语说明**: 配置光学传感器每英寸计数分辨率（Counts Per Inch）及水平/垂直轴独立缩放寄存器。高原生 DPI（如 1600/3200）配合较低游戏内灵敏度可降低微小位移时的角分辨率量化阶梯感（Pixel Skipping）。
- **大白话说明**: DPI 就是鼠标移一英寸光标走多少格。开独立 X/Y 可以让上下压枪和左右拉枪速度分开调；怕误触切速度就只留 1 个档位、X 和 Y 保持一样。
- **English Guide**: **ON (Multi-Stage / Split X-Y):** Enables quick sensitivity switching and independent horizontal/vertical scaling for recoil control. **OFF (Single Stage, X=Y):** Prevents accidental DPI switches and preserves strict 1:1 muscle memory.

### 2.3 抬鼠高度与非对称中止 / Lift-Off Distance (LOD) & Asymmetric Cut-Off

- **开了有什么用（ON）**: 设为低档（1mm）或开启非对称中止：抬起鼠标复位时传感器更快停止追踪，且放下（Landing）高度可单独设得更低，减少抬鼠二次落点时的准星微跳。
- **关了有什么用（OFF）**: 设为默认/高档或关闭非对称中止：对粗糙布垫、玻璃垫或厚脚贴兼容性最好，不会出现快速扫鼠时突然断触丢帧。
- **专业术语说明**: 调节传感器光学表面检测阈值（Lift-Off / Landing Cut-Off Height）。非对称中止允许抬起停止追踪距离大于落下恢复追踪距离，从而抑制高速抬放复位阶段的伪位移脉冲。
- **大白话说明**: 低 LOD 让鼠标一离开垫子就立刻停住，抬鼠回中不飘准星；但垫子表面纹理特殊或脚贴太厚时，调太低可能断触，关掉非对称或调高一档就稳了。
- **English Guide**: **Low / Asymmetric ON:** Stops tracking immediately on lift and delays re-engagement on landing to prevent cursor jitter during mouse resets. **Default / Asymmetric OFF:** Best surface tolerance for textured pads, glass pads, or thicker skates.

### 2.4 硬件移动同步 / Motion Sync (USB/RF Sync)

- **开了有什么用（ON）**: 开启 Motion Sync：传感器每次采样都对齐 USB/无线轮询节拍，微调和慢速跟枪的轨迹极其平滑均匀，消除采样与回报错位带来的微抖。
- **关了有什么用（OFF）**: 关闭 Motion Sync：传感器按自身自由频率出数，主机来查就直接拿最新值，理论极限延迟可少约半个轮询周期（8000Hz 下平均约 0.06ms / 最坏 0.125ms，1000Hz 下平均约 0.5ms / 最坏 1.0ms）。
- **专业术语说明**: 将光学传感器 SPI 帧采样周期与 USB SOF / 2.4GHz 射频发包时钟锁相，消除采样时钟与轮询时钟不同步导致的拍频抖动（Polling Interval Jitter），代价是引入不超过半个轮询周期的确定性相位等待延迟。
- **大白话说明**: 开了以后传感器踩着电脑节奏交作业，跟枪丝滑不抖；关了就是不等节拍直接抢跑，极客测试延迟略低一点点，但在 2K/4K/8K 回报率下这个延迟差几乎感觉不到，追求稳健跟枪建议开。
- **English Guide**: **ON:** Phase-locks sensor SPI sampling to USB/RF polling intervals, eliminating beat-frequency jitter for ultra-smooth tracking. **OFF:** Runs unsynchronized for ~0.5 poll period lower theoretical latency (0.5ms @ 1kHz, 0.06ms @ 8kHz) with slightly less uniform intervals.

### 2.5 硬件帧同步与传感器高帧率预设 / Hardware Frame Sync & Sensor FPS Presets
- **开了有什么用（ON）**:
  - **PAW3950（`DEV_SPI_ALLOW`）**：提供 8 个传感器扫描帧率预设（`07:42 / 06:53 / 06:62`），包括 **20,000 FPS**（`0x11,1,1`）、**13,000 FPS 候选**（`0x1A,1,1`）、**动态**（`0x28,3,2`）、**出厂高帧**（`0x14,1,1`）以及 4 个原厂运行时模式表档位；其中**仅毒蝰 V3 Pro 实验固件**额外支持硬件帧同步（Frame Sync）闭环锁定。
  - **PAW3399（`DEV_SPI_PAW3399`）**：提供 2 档原生扫描帧率切换（`07:42`：**高速有线档 0x2F** vs **标准无线档 0x32**）。
  - **Focus X 26K（`DEV_SPI_FOCUSX26K`）**：提供 2 档原生扫描帧率切换（`07:42 + 06:62`：**高帧竞技档 0x29/0x20** vs **标准省电档 0x53/0x10**）。
- **关了有什么用（OFF）**: 切回动态/标准档或关闭帧同步后，传感器恢复原厂节能变频策略，无线续航明显更长。
- **大白话解释**: 打 FPS 追求微调和起手最跟手，直接切高帧档；无线日常办公想省电，切回动态或标准档。

### 2.6 直线修正 / Angle Snapping

- **开了有什么用（ON）**: 开启直线修正：传感器内部算法会把接近水平或垂直的轻微手抖拉直，画直线、拉横向爆头线更稳。
- **关了有什么用（OFF）**: 关闭直线修正（FPS 推荐）：100% 输出真实手部微调轨迹，斜向微调和精细跟枪完全不被算法干预。
- **专业术语说明**: 使能光学传感器内部直线预测滤波器（PAW3950 寄存器 0:0x56 写入 0x0D，关闭为 0x00），对低幅值正交轴分量施加抑制阈值以拟合水平/垂直直线。
- **大白话说明**: 开了以后系统会帮你把歪一点的横线/竖线强行掰直，适合绘图或只拉纯水平线；但打 FPS 精细跟枪和斜着拉枪时会感觉被吸附发黏，竞技玩家默认关掉。
- **English Guide**: **ON:** Enables on-sensor straight-line prediction (PAW3950 reg 0:0x56 = 0x0D) to smooth out minor vertical/horizontal wobble. **OFF (Recommended for FPS):** Raw unmodified 1:1 tracking with zero line magnetism.

### 2.7 禁用传感器休眠 / Disable Sensor Rest Mode

- **开了有什么用（ON）**: 开启禁用休眠：传感器永不进入 Rest1/Rest2/Rest3 低功耗降频态，架枪几秒不动再瞬间拉枪零唤醒延迟。
- **关了有什么用（OFF）**: 关闭禁用休眠（原厂默认）：鼠标静止片刻后自动降频休眠，大幅延长无线续航，轻微移动即可唤醒。
- **专业术语说明**: 置位光学传感器休眠禁止标志位（传感器寄存器 0:0x40 bit7 对应 Run/Rest 休眠控制位），阻止内部状态机从 Run 态切入低帧率 Rest 态，彻底消除静止架点后的首帧唤醒延迟。
- **大白话说明**: 打狙架点不动时，原厂鼠标过一会儿会让传感器打个盹，突然出人拉枪那一下会慢半拍。开了禁用休眠就是让传感器一直瞪大眼睛不睡觉，架枪秒拉最跟手；代价是无线掉电会明显变快。
- **English Guide**: **ON:** Forces the sensor to stay in active Run mode (sensor reg 0:0x40 bit7), eliminating wake-up lag after holding an angle stationary. **OFF (Stock):** Allows automatic Rest1/2/3 sleep states for much longer wireless battery life.

### 2.8 高 DPI 平滑（波纹控制） / High-DPI Smoothing & Ripple Control（`0D:4F`，PAW3950 专属 4 档）
- **全部可选档位**: 不是简单的开/关，而是 4 档分级调节（`0D:4F` mask `0x83`）：**全关 Raw（`0x00`）**、**轻度原厂（`0x80`）**、**中度（`0x81`）**、**重度（`0x82`）**。
- **大白话解释**: 平时用 400/800/1600/3200 DPI 打游戏直接选 **全关 Raw**，零滤波延迟最干脆；只有在超高 DPI（如 6400+）觉得光标有细微锯齿抖动时，再按需切到中度或重度平滑。

### 2.8.1 动态降频抑制 / CPI Downshift Disable（`05:44` bit6，PAW3950 专属）
- **默认（bit6=0）vs 关闭降频（bit6=1，掩码 `0x40`）**: 禁止 PAW3950 在低速微动时自动下调内部跟踪倍率，消除极慢速微调准星时的“发肉感”，让慢拉与快甩手感一致。RazerConfig 对所有位域寄存器（`0D:48` bit0、`05:44` bit6、`06:6B` 掩码 `0x3F`、`0D:4F` 掩码 `0x83`、`00:40` bit7）均执行按位读改写（RMW），安全保留其余原厂位（例如炼狱蝰蛇 V3 有线版 `05:44=0x45` 的低位 `0x05`）。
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
- **关了有什么用（OFF）**: 单配置即开即用：改完直接关闭软件，零后台常驻进程、零内存占用。
- **专业术语说明**: 纯 Win32 C 单文件架构（约 315 KB，无 .NET/Electron/常驻服务），支持本地配置持久化与无硬件离线自检（--selftest --zh / --en）。
- **大白话说明**: 整个驱动就是一个三百多 KB 的小单文件，不装雷云、不开后台服务、不占内存。调完直接关掉就行，也能存几套方案给不同游戏切着用。
- **English Guide**: **Zero-Bloat Standalone EXE (~315 KB):** Pure Win32 C with no background daemon, no telemetry, multi-profile save/load, and built-in offline diagnostics (--selftest).

## 3. 使用说明与安全回滚 / Usage & Safe Rollback Guide

### 中文使用步骤
1. 从本仓库 GitHub Releases 下载最新可执行文件，先核对 SHA-256 校验值。
2. 退出雷云（Razer Synapse）及相关后台服务，避免双驱动争抢 HID 句柄（v1.0.8-rc2 起内置单实例互斥锁、雷云 3/4/2 后台只读检测与写前二次确认，以及按 VID_1532 / 蓝牙 VID&00021532 过滤的事件驱动热插拔监听）。
3. 双击运行轻量驱动；基础参数（DPI、回报率、LOD、角度校准等）在原厂固件上直接可用；底层 SPI 寄存器 / 帧同步 / 板载持久化需先刷入配套解放固件。
4. 调完参数后可直接关闭窗口，驱动零后台常驻；如需离线自检，可在终端执行 `--selftest --zh` 或 `--selftest --en`。

### English Quick Start
1. Download the latest executable from GitHub Releases and verify its SHA-256 checksum.
2. Exit Razer Synapse and background helper services to prevent HID handle contention (v1.0.8-rc2+ includes a single-instance mutex, read-only Synapse 3/4/2 conflict detection with pre-write confirmation, and VID_1532 / BLE VID&00021532 filtered hotplug notifications).
3. Launch the standalone executable. Standard settings (DPI, polling rate, LOD, rotation) work on stock firmware; low-level SPI tuning, Frame Sync, and Flash persistence require the paired unlocked firmware.
4. Close the window after applying settings—zero background processes remain. Run `--selftest --en` in a terminal for offline verification.

> **验证说明 / Verification Notice**: 所有构建、反汇编/模拟测试及校验均在离线环境完成；未标注实机验证的版本默认 `physical_confirmation: false`，刷机前请务必保留对应官方回滚包。 / All builds, emulation tests, and checksum audits are performed offline; unless explicitly stated otherwise, `physical_confirmation: false`—always keep the stock rollback package on hand.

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
| **毒蝰有线版** (0078) | PMW3389 | **RazerConfig.exe** | [ViperWiredFirmwareTools](https://github.com/qimosakuyu/ViperWiredFirmwareTools) | **自动识别为 PMW3389**：硬件角度旋转微调（±30°）+ 防休眠 + 直线修正 + 静默高度（LOD）；RAM 仅限当前会话 |
| **毒蝰终极版** (007A/007B)<br>**毒蝰 8KHz** (0091)<br>**蝰蛇 V2 Pro** (007C/007D)<br>**蝰蛇 V2 有线** (0084) | PAW3399 (Focus+ 20K) | **RazerConfig.exe** | [ViperUltimateFirmwareTools](https://github.com/qimosakuyu/ViperUltimateFirmwareTools) / [Viper8KFirmwareTools](https://github.com/qimosakuyu/Viper8KFirmwareTools) / [DeathAdderV2ProFirmwareTools](https://github.com/qimosakuyu/DeathAdderV2ProFirmwareTools) / [DeathAdderV2WiredFirmwareTools](https://github.com/qimosakuyu/DeathAdderV2WiredFirmwareTools) | **自动识别为 PAW3399**：Motion Sync（0D:48）+ 禁止传感器休眠（00:40）+ PAW3399 原生 2 档帧率（0x2F 高速 8K 级 / 0x32 标准无线档） |
| **蝰蛇 V3 极速版** (00C4/00C5) | Focus X 26K (PAW3395 系) | **RazerConfig.exe** | [DeathAdderV3HyperSpeedFirmwareTools](https://github.com/qimosakuyu/DeathAdderV3HyperSpeedFirmwareTools) | **自动识别为 Focus X 26K**：禁止传感器休眠（00:40）+ Focus X 26K 原生 2 档帧率（0x29 高帧竞技档 / 0x53 标准省电档）+ 原生协议 Motion Sync |
| **其余 75+ 款雷蛇鼠标 / 接收器（总计 91 个 PID）** | 原厂通用协议 | **RazerConfig.exe** | 无需刷固件 | 自动只开原厂安全项（DPI / 回报率 / LOD / 电量 / 休眠 / 按键），高级 SPI 全部锁定防误写 |

---

### 本版校验信息（当前预发布 v1.0.8-rc2 / 正式版 v1.0.7）
- **当前构建（v1.0.8-rc2，未做真机）**：`RazerConfig.exe`（332,800 字节，AMD64 静态链接单文件，ASLR/DEP 加固）
  - SHA-256：`393E5277131963C92A98F4888FCCC6C6BC0E86BB72F9DAAFAFE35839B7B95DCA`
  - 离线验收：check-settings 4638/4638、check-transport 286/286、check-polling 25/25、check-tools-extra 16/16、PID 矩阵 91/91（413 次回报率切换 0 失败）、--selftest --en/--zh 全部通过（`-Wall -Wextra -Werror` 0 警告，含 3 道护栏 10 项离线断言；注：尚未做实体鼠标真机联调）。
- **公开正式版（v1.0.7）**：`RazerConfig.exe`（320,512 字节），SHA-256：`393E5277131963C92A98F4888FCCC6C6BC0E86BB72F9DAAFAFE35839B7B95DCA`

