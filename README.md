# RazerConfig · Universal Razer Mouse Configuration Tool

**下载与功能说明：** [v1.0.3 最新发布](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.3) · [传感器与高级功能指南](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.3#传感器与高级功能指南)。先用原厂固件检查基础功能；高级传感器项由设备回报能力门控。

> **未实机测试免责声明 / Untested on Real Hardware Disclaimer**
>
> 当前版本已完成 MinGW-w64 GCC (`-Wall -Wextra`) 零警告构建、**184 项**离线协议/边界单测、**26 项**传输与句柄安全单测、中英文 `--selftest` 及无实机界面验收，但**尚未在真实 USB/HID 雷蛇鼠标硬件上完成全机型实机通测**。未知 `VID 0x1532` PID 默认严格**只读**，不会下发写入命令。请在使用前先备份原配置，修改板载配置或搭配自定义 livehook 固件刷写均需自担风险。
>
> This release has passed zero-warning AMD64 builds, **184** offline protocol/edge-case unit tests, **26** transport/handle safety tests, and bilingual UI `--selftest`, but has **NOT yet been tested on physical Razer USB/HID mice**. Unknown `VID 0x1532` PIDs default to strict **Read-Only** mode. Back up existing settings before applying changes; use at your own risk.

![RazerConfig Preview](assets/preview.png)

轻量、离线的 Windows x64 原生 Win32 雷蛇鼠标配置工具（零外部运行时依赖），内置中英文双语界面，延续简洁四页竞技布局（基础设置 / 高级传感器 / 按键 / 按键映射）。**原厂固件开箱即用，无需刷机**；若设备刷有 `0B:86` livehook 固件（如 Viper V3 Pro v1.15.09/v1.16.00、DeathAdder V3 v1.03.00 等），则自动开放实时传感器寄存器项。

An offline, lightweight native Win32 x64 configuration utility for Razer gaming mice (`VID 0x1532`) with bilingual EN/ZH UI and a clean 4-tab layout (Basic, Advanced Sensor, Buttons, Button Mapping). **Works out of the box on stock firmware**; automatically enables live sensor register controls on any mouse whose firmware responds to the `0B:86` probe.

## 支持特性 / Capabilities

- **多机型自动识别 / Multi-device PID Table & Fallback**：内置 Viper V4 Pro / V3 Pro / V3 Pro SE / V3 HyperSpeed / V2 Pro / 8KHz / Mini SE / Mini / Ultimate、DeathAdder V4 Pro / V3 / V3 Pro / V3 HyperSpeed / V2、Basilisk V3 / V3 35K / V3 Pro / V3 Pro 35K / V3 X HS、Cobra / Pro / HyperSpeed、Naga V2 Pro / HS、Orochi V2、Pro Click V2、HyperPolling Wireless Dongle 等 80+ 实机 PID，并对未知未来 `VID 0x1532` 鼠标提供通用能力探测与回退。
- **TXID 自动探测与休眠隔离 / TXID Auto-Probe**：连接时按 `defaultTx -> 0x1F -> 0x3F` 探测鼠标通信通道（`00:81` / `00:87`），`RECEIVER_TX = 0xFF` 严格隔离给无线接收器命令；按 PnP 容器/父节点去重同一物理鼠标的多个 `MI_xx` 接口。
- **协议自适应回退 / Protocol Fallbacks**：
  - 回报率：优先探测 `00:C0`（无线仅在 `isWireless` 时查存储槽位，有线 8K 如 DeathAdder V3 不发接收器命令），遇到 `0x05`（NOT_SUPPORTED）自动回退经典 `00:85` / `00:05`（`125/250/500/1000 Hz`）。
  - DPI：优先探测 `04:86` 多档表（写入校验容忍非 V3P 鼠标保留字节 `0x0000`），遇到 `0x05` 自动回退 `04:85` / `04:05` 单 XY DPI，并按机型 `maxDpi` 限幅。
  - 动态灵敏度：`0B:92` / `0B:93` 读取受 `valid[11]` 门控，避免旧机型无效重试；按键映射支持 `1..16` 逻辑按键。
- **配置文件 / Profiles (`.rzp` / `.v3p`)**：导出为 `RazerProfile 2`（`.rzp`），完全向下兼容导入 `ViperProfile 1` 与 `ViperProfile 2`（`.v3p`），跨设备导入时自动将 DPI 限幅至当前设备 `maxDpi` 并跳过当前设备不支持的可选字段。

## 编译与离线验收 / Build and Test

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

默认使用 MinGW-w64 GCC（`-Wall -Wextra -mwindows -Os -s`），也可传 `-Compiler` 指定其他 `gcc.exe` 或 `tcc.exe`。脚本自动运行 `check-settings.c`、`check-transport.c`、AMD64 PE 校验以及 `--selftest --en` / `--selftest --zh`，输出 `RazerConfig.exe`。

可用 `RazerConfig.exe --preview --zh` 或 `--preview --en` 进行离线预览（不访问任何 HID 设备）。

## 免责声明 / Disclaimer

本项目为独立社区开源工具，与 Razer、PixArt 及 Endgame Gear 无任何隶属或背书关系。修改板载或实时寄存器请自担风险。
