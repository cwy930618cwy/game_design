# Myra 开发约定

在 `C:\ue5\game_design\code\Myra` 继续开发。先读 [AI_Skills 首页](AI_Skills/从零重学Lyra_每步一个UE5案例/00_新项目先读我.md) 和 [实际进度](AI_Skills/从零重学Lyra_每步一个UE5案例/md/07_上课模板与进度.md)，再看本次涉及的工程文件。旧项目已删除，迁移前的瘦身清单只作历史记录。沿用现有讲义和源码包时先核对版本与差异，保留 Myra 现有代码、配置和资产。

## 写代码和讲解方法前先核对源码

1. 优先仿照本机 Lyra 5.6.1，项目根目录为 `C:\ue5\LyraStarterGame5.6\LyraStarterGame`。对照 `Source\LyraGame`、`Plugins` 和 `Config`，保留类名、方法名、目录和职责。Myra 的模块名、导出宏、依赖和资源路径按本工程适配。
2. 每个新增、修改或建议使用的方法都要在这份 Lyra 或 `C:\ue5\epic\UE_5.6\Engine` 的源码中找到对应声明、实现或实际调用。核对签名、头文件、所属模块、插件依赖、调用时机与前置条件。禁用仅凭记忆、UE 5.1 教程或其他版本猜出的写法。
3. 在答复或配套说明里逐项给出可定位的出处（Lyra 或 UE 5.6、相对路径、类名和方法名，能定位时附行号）。说明 Myra 简化或调整了什么。找不到依据就明确标出缺口，先做能核实的部分，不写猜测性调用。
4. 每次按需检查引擎的 `Build/Build.version`、所需源码和 `Build/BatchFiles/Build.bat`。下载未完成时可先查 Lyra。改动 C++ 后，环境就绪时构建 `MyraEditor Win64 Development`。分别报告源码核对、编译、编辑器实测结果，未做的明确说明。

用中文讲解。备课遵循进度表里的模板，一课一份 Markdown，工程说明按相对路径放在课程的 `md` 下。操作编辑器前通过 MCP 核实 Myra 项目路径和当前关卡。
