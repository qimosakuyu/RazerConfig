# RazerConfig · 发行说明核验候选 / Release-note candidate

仅供审阅，未修改历史 Release。公开文案核对基线：`05f1baa67c77bd244a77fb029d850bde874c216a`。核对范围见[仓库版本说明](https://github.com/qimosakuyu/RazerConfig/releases)。

| 工具 / Tool | 适用范围 / Scope |
|---|---|
| [RazerConfig](https://github.com/qimosakuyu/RazerConfig) · RazerConfig.exe | 日常主力，按型号和连接方式选择支持项。 / Main for supported stock settings. |
| [ViperConfig](https://github.com/qimosakuyu/ViperConfig) · ViperConfig.exe | 毒蝰 V3 Pro 专用。 / Viper V3 Pro specialist. |
| [ViperV4ProConfig](https://github.com/qimosakuyu/ViperV4ProConfig) · ViperV4ProConfig.exe | 毒蝰 V4 Pro 专用（有线 00E5 / 接收器 00E6），不是炼狱蝰蛇 V4 Pro（00BE / 00BF）。 / Viper V4 Pro, not DeathAdder V4 Pro. |

Windows x64。同一时间只运行一套。普通调参不用刷固件；DPI、回报率、LOD 和按键等支持情况以型号、连接方式和读取状态为准。 / Use one tool at a time. Supported stock settings do not require a firmware update.

## 公开附件和离线记录 / Public assets and test records

| 公开标签 / Published tag | 附件 / Asset | SHA-256 | 附带 SHA256SUMS.txt |
|---|---|---|---|
| [v1.0.7](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.7) | `RazerConfig.exe` · 231,936 B | `ecf55a63592bc5dc0d35a18935189cf2f1104072faf05dd58cfb00b939e60ccf` | 无 / No |
| [v1.0.8-rc3](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.8-rc3) | `RazerConfig.exe` · 337,408 B | `4222526b21c7d22f5e1493028753a3095a87c6c698dbfe801a13f7513f74df47` | 有 / Yes |

- **v1.0.7**：历史发行说明：4533 项设置检查、183 项传输检查，本轮未重跑旧标签。
- **v1.0.8-rc3**：公开预发：4638 项设置检查、292 项传输检查与双语自测；[CI Gate #52047214592](https://github.com/qimosakuyu/RazerConfig/actions/runs/52047214592)。该版测试口径的回报率日志为 26 条 PASS，旧 rc2 的 25 条不适用。

没有独立校验清单附件的标签，请直接核对 GitHub 公开附件摘要。摘要只对应各自标签的 EXE，不能用于本地重编，不代表真机已验收。 / Public asset digests identify the matching builds only.

LAB3 及后续候选构建、mock 结果和摘要不得套到历史标签。本轮未对历史稳定版源码做完整回归，未验收真机刷写、掉电或恢复。

驱动测试注释里的 `v1.13.02` 标识传感器矩阵映射规格，公开固件工具的历史参考基线是 `ViperV4ProFirmwareTools v1.13.00`。不是同一版本号，也不等于真机兼容结论。

31 件历史固件继续 HOLD，请勿运行。硬件异常请按型号通过[雷蛇官方支持](https://mysupport.razer.com/)核查，不承诺可自行恢复。


## 编辑备注（不放入旧标签正文）

本地 LAB3 UI 候选仅做配置界面回归。F2 将当前回报率与已保存值分开，未确认显示 -1；刷新按上次读取状态区分撤销与重连。以上改动不属于旧版发布说明。本文不包含新版本号、正式附件或发布授权。
