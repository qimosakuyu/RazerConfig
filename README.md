# RazerConfig · Universal Razer Mouse Configuration Tool

> [!WARNING]
> **使用前必读 · 非官方 · 本批仅离线验证**　这是 Windows 配置工具，不是官方驱动。普通调参无需刷固件。误写可能导致按键失效、指针异常或设置丢失。
> [完整风险和责任边界 / Read before use](DISCLAIMER.md) · [许可 / License](LICENSE) · [反馈 / Issues](https://github.com/qimosakuyu/RazerConfig/issues)
> Unofficial Windows configuration tool. Settings may be lost or impair input. Offline checks only; no hardware validation.

**v1.0.10 · Windows x64** · [RazerConfig.exe](https://github.com/qimosakuyu/RazerConfig/releases/download/v1.0.10/RazerConfig.exe) · [SHA256SUMS.txt](https://github.com/qimosakuyu/RazerConfig/releases/download/v1.0.10/SHA256SUMS.txt) · [Release](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.10)

384,000 B · SHA-256: `57e34b3b6973ccce97d48a860fab0ab122da9ad2b61a899cc19703571619bfa3`

PowerShell：`Get-FileHash .\RazerConfig.exe -Algorithm SHA256`，核对一致后再运行。仅离线验证，未做真机验收。 / Offline tests only; not hardware tested.

> **日常主力版 / Main · v1.0.10 正式版** · [版本、校验与适用范围 / Verification](VERIFICATION.md)

| 工具 / Tool | 适用范围 / Scope |
|---|---|
| [RazerConfig](https://github.com/qimosakuyu/RazerConfig/releases/latest) · RazerConfig.exe | 日常主力，按型号和连接方式选择支持项。 / Main for supported stock settings. |
| [ViperConfig](https://github.com/qimosakuyu/ViperConfig/releases/latest) · ViperConfig.exe | 毒蝰 V3 Pro 专用。 / Viper V3 Pro specialist. |
| [ViperV4ProConfig](https://github.com/qimosakuyu/ViperV4ProConfig/releases/latest) · ViperV4ProConfig.exe | 毒蝰 V4 Pro 专用（有线 00E5 / 接收器 00E6），不是炼狱蝰蛇 V4 Pro（00BE / 00BF）。 / Viper V4 Pro, not DeathAdder V4 Pro. |

Windows x64。同一时间只运行一套。普通调参不用刷固件；DPI、回报率、LOD 和按键等支持情况以型号、连接方式和读取状态为准。 / Use one tool at a time. Supported stock settings do not require a firmware update.

![界面参考，非本轮实机截图 / Reference preview](assets/preview.png)

## 历史版本与离线记录 / Previous builds

| 公开标签 / Published tag | 附件 / Asset | SHA-256 | 附带 SHA256SUMS.txt |
|---|---|---|---|
| [v1.0.7](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.7) | `RazerConfig.exe` · 231,936 B | `ecf55a63592bc5dc0d35a18935189cf2f1104072faf05dd58cfb00b939e60ccf` | 无 / No |
| [v1.0.8-rc3](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.8-rc3) | `RazerConfig.exe` · 337,408 B | `4222526b21c7d22f5e1493028753a3095a87c6c698dbfe801a13f7513f74df47` | 有 / Yes |
| [v1.0.8](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.8) | `RazerConfig.exe` · 373,760 B | `8ab765965f6d8d08dd0bccb7c6dbb25ec7448884ef0f5737c9d276a17d88e11a` | 有 / Yes |
| [v1.0.9](https://github.com/qimosakuyu/RazerConfig/releases/tag/v1.0.9) | `RazerConfig.exe` · 377,856 B | `1ec88d2541d83e3eba06b59eec12c97f47293c9ca1995aedf79341541e6acdf8` | 有 / Yes |

- **v1.0.7**：历史发行说明：4533 项设置检查、183 项传输检查，本轮未重跑旧标签。
- **v1.0.8-rc3**：公开预发：4638 项设置检查、292 项传输检查与双语自测；[CI Gate #52047214592](https://github.com/qimosakuyu/RazerConfig/actions/runs/52047214592)。该版测试口径的回报率日志为 26 条 PASS，旧 rc2 的 25 条不适用。

没有独立校验清单附件的标签，请直接核对 GitHub 公开附件摘要。摘要只对应各自标签的 EXE，不能用于本地重编，不代表真机已验收。 / Public asset digests identify the matching builds only.

## 使用说明 / Usage

- `RazerConfig.exe --preview --zh` 或 `RazerConfig.exe --preview --en` 使用模拟数据，不访问物理 HID；直接双击不是离线预览。
- F1 看读回状态；F2 看待应用差异、未确认保存值及覆盖范围；F3 只在预览中模拟缩放；Ctrl+Shift+D 会用诊断文字替换剪贴板。
- `%LOCALAPPDATA%\MouseSuiteHistory` 保存同工具同 PID 的部分已读设置；不能确认的字段可能省略。导入只生成草稿，请先用 F2 核对。它不是完整键位备份、事务回滚或固件备份。
- 预览或界面显示在线时，手动刷新可撤回待重试的回报率保存。若已显示离线，重连后按设备身份和回读结果处理。该行为仅在离线回归与桌面模拟中检查过。
- 离线结果不是设备写入、断电保持或恢复验收。 / Local mock results are not hardware acceptance.

[发行说明校订稿，仅供审阅](RELEASE-candidates.md) · [草稿行为与验证边界](VERIFICATION.md)

## 构建与资料 / Build and documentation

- Windows PowerShell：`.\build.ps1`。构建回归使用离线模拟检查。
- [中英功能资料 / Technical feature notes](USAGE_AND_FEATURES_ZH_EN.md)。高级传感器能力取决于型号、连接和固件支持，并非通用功能。

[回报率能力与限制 / Polling audit](POLLING_AUDIT.md)。

驱动测试注释里的 `v1.13.02` 标识传感器矩阵映射规格，公开固件工具的历史参考基线是 `ViperV4ProFirmwareTools v1.13.00`。不是同一版本号，也不等于真机兼容结论。

31 件历史固件继续 HOLD，请勿运行。硬件异常请按型号通过[雷蛇官方支持](https://mysupport.razer.com/)核查，不承诺可自行恢复。

## 普通调参速查 / Settings at a glance

### 动态灵敏度、灵敏度曲线和起效阈值（原厂协议）
- **动态灵敏度关 / 开**：关能作为固定灵敏度的基线；开能兼顾慢速微调与快速转向，代价是同样移动距离可能因手速不同而得到不同输出。
- **经典**：从较传统的加速手感开始试，适合逐步熟悉；快甩时容易超过原本习惯的转向量。
- **自然**：用于比较更柔和的变化；如果想要很明确的快速转向变化，可能觉得不够强。
- **跳跃**：适合比较阈值附近更明显的倍率变化；速度刚好在边缘时可能手感跳变。
- **自定义**：支持时用五个控制点调预览，按「重置曲线」回到平直曲线，不是恢复整只鼠标出厂值。控制更细，但陡峭曲线会让微调难复现。
- **起效阈值**：控制当前曲线何时介入。过低，慢速微瞄也可能触发；过高，快速转向才有机会触发。预览不是各机型的速度标定。

### 传感器角度档位（原厂协议）
角度设置的范围因型号而异，以当前设备可选值为准；**0°** 是不加旋转的对照。斜握时可用小角度补偿；换握姿或借给别人时可能整体跑偏。它不会自动把曲线拉直。

### 无线休眠（原厂协议）
设置静置多久进入无线休眠。**短一些**有利于闲置省电，但可能更常遇到唤醒；**长一些**减少反复睡醒，但闲置耗电可能增加。**0 秒**按机型实际行为核对，不把它解释成通用的永久不休眠。有线版不适用。

### 低电量阈值（原厂协议）
本工具接受 **5%–100%**。设高一点能更早提醒充电，也可能提前出现告警；设低一点平时干扰少，但留的充电时间较短。它不是电池容量设置。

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

<!-- LEGAL-NOTICE:START -->
## 安全红线与免责声明 / Safety Redline & Disclaimer
- **使用前自检 / Pre-Use Check**：修改底层寄存器前请先导出配置备份；知晓非官方工具可能影响保修，风险自担。
- **非官方与零原厂二进制 / Non-Affiliation & No Binaries**：独立社区研究项目，与 Razer Inc. 及 PixArt Imaging 无隶属关系，不含亦不分发任何受版权保护的原厂固件镜像；依据本仓 [LICENSE](LICENSE)（非商用许可）按原样（AS-IS）提供，反作弊与赛事合规由用户自负。
- **免费防骗 / Free & Anti-Scam**：完整源码与脚本均在 GitHub 免费获取，严禁商用与二手平台付费倒卖；作者不提供付费售后，请警惕二次打包篡改。
- **权利人通道与完整条款 / Contact & Full Terms**：权利人如有异议请通过 [GitHub Issues](https://github.com/qimosakuyu/RazerConfig/issues) 联系核实处理；完整条款见 [DISCLAIMER.md](https://github.com/qimosakuyu/qimosakuyu/blob/main/DISCLAIMER.md)。
<!-- LEGAL-NOTICE:END -->
