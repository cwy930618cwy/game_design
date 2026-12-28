# 从零重建 Nexus · Lyra 对照规则

目标是从零开始，参照本机 LyraStarterGame，逐步搭出一套可复用的项目底座。**教学从简单到复杂，代码和目录始终与 Lyra 一一对应。**

本次只记录规则。下文的角色、技能、装备和插件都是后续教学的参考，不在这一步创建。

## 一、对照环境

| 项目 | 值 |
| --- | --- |
| 引擎版本 | UE 5.6（`EngineAssociation: 5.6`） |
| Lyra 项目目录 | `E:\ue5\LyraStarterGame5.6\LyraStarterGame` |
| UE 5.6 安装目录 | `D:\ue5\Epic Games\UE_5.6` |
| Nexus 项目目录 | `E:\ue5\game_design\code\Nexus` |

## 二、每次重建都遵守的十六条规则

1. **代码一比一对照 Lyra。** 写之前先打开本机对应文件。逐项对照父类、接口、成员、函数签名、调用顺序和初始化流程。工程名称以外的命名和路径遵守第 14 至 16 条。
2. **从简到难。** 每一课只讲清一个主问题。可以分几次读同一个文件，保留原有的职责划分和依赖关系。不能为了讲解方便，把 Lyra 中分开的系统合成自创组件。
3. **按入门顺序教学。** 先教怎么创建角色、让角色进入场景，再逐步讲技能和装备。每一步都说明要打开哪个文件、在编辑器里点哪里、参数从哪里来、完成后应看到什么。教学提纲不代表立即创建这些功能。
4. **每个引入的元素必须有出处。** 类、函数、插件、模块、配置、蓝图、数据资产和标签都要能在本机 Lyra 或 UE 5.6 找到对应定义或用法。写出真实路径。找不到时注明缺失的依据，先查清楚，禁止虚构接口、资源名和替代实现。
5. **每个文件都有对应的解释 MD。** 每个新建或修改的项目文件都要有单独对应的说明。`.h` 和 `.cpp` 分开记录，构建文件、配置、插件描述和资产也要覆盖。以后改文件时同步更新说明。
6. **解释 MD 和代码分开放。** 所有解释文档统一放进对应的 `md` 文件夹，按项目相对路径分层。代码目录、插件源码目录和内容目录里不夹放教学 MD。
7. **框架按 Lyra 设计。** 从第一步就保留 Lyra 的模块边界，以它的 Experience、Game Features、Pawn Data 等实际组织方式为准。功能由谁加载、由谁初始化、何时卸载，都要回到原项目核对。
8. **文件夹和文件一一对应。** 保留 Lyra 的相对层级和职责归属。主模块、功能插件、配置和资产分别对照原位置。不能把不同目录的文件搬到一起，也不能把插件功能改放进主模块。
9. **互相引用的文件在同一步建齐。** 先列出引用关系，再把双方及必需的配套文件一起建立，逐个写解释 MD。头文件前置声明、实现文件包含和模块依赖沿用 Lyra 的处理方式。讲解可以有先后，文件不能缺一半。
10. **教学只用最简单的例子。** 优先从 Lyra 源码中选出能讲清当前问题的最短调用流程。用一句话交代前提，保留关键步骤，不额外堆判断、校验、日志或屏幕打印。示例可以只摘录相关片段，项目实现仍保留 Lyra 原有的必要判断和调用顺序。
11. **每个代码元素和方法上方都写中文注释。** 类、结构体、枚举及枚举值、委托、属性、变量、函数声明和实现都要逐项说明。注释放在对应代码正上方，有 UE 反射宏时放在宏上方。变量要说明存什么、值从哪里来，方法要说明谁调用、做什么，并逐项解释入参、出参和返回值。教学示例也遵守这条规则。
12. **遇到的英文注释全部译成中文。** 从 Lyra 或 UE 源码引入项目、摘录到 MD 或讲解时，文件说明、块注释、行内注释、参数说明和注意事项都要译成中文，保留原意。类名、函数名、参数名等代码标识符保留原文，方便回查源码。
13. **严格沿用 Lyra 的封装和复用方式。** 动手前先查 Lyra 把这段逻辑写在哪里、由谁调用、差异在哪里配置。Lyra 用基类、组件、数据资产或 Game Feature 复用的地方，Nexus 就沿用相同的分工和调用方式。多个角色需要同一功能时，复用同一份实现，禁止把相同逻辑复制到各个角色里，也不另造一套封装。
14. **命名与 Lyra 完全一致。** 模块、类、结构体、枚举、函数、变量、标签、组件和资产都沿用 Lyra 原名。保留 `LyraGame`、`ALyraCharacter`、`ULyraPawnExtensionComponent`、`LYRAGAME_API` 等原有写法，禁止批量替换成 Nexus 前缀。
15. **目录结构和文件名与 Lyra 完全一致。** 从两个项目根目录往下对照，相对路径、层级、大小写、文件名和扩展名都要一致。例如角色头文件固定为 `Source/LyraGame/Character/LyraCharacter.h`。课程编号只用于教学文档目录，不插入源码或资产路径。
16. **仅工程名称使用 Nexus。** 工程根目录和项目描述文件保留 `Nexus` 和 `Nexus.uproject`。游戏目标、编辑器目标和主模块分别沿用 `LyraGame`、`LyraEditor` 和 `LyraGame`，脚本引用保留 `/Script/LyraGame`。教学文档也使用原名，方便直接搜索 Lyra 源码。

## 三、教学顺序和实际依赖怎么兼顾

| 教学顺序 | 这一课先回答什么 | 本机 Lyra 对照文件，路径相对项目根目录 |
| --- | --- | --- |
| 1. 角色 | 角色继承谁，移动组件和角色扩展组件在哪里装上去？ | `Source/LyraGame/Character/LyraCharacter.h`、`Source/LyraGame/Character/LyraCharacter.cpp` |
| 2. 角色进入游戏 | 这一局用哪种角色，哪些功能插件要启用？ | `Source/LyraGame/GameModes/LyraExperienceDefinition.h`、`Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp`、`Source/LyraGame/Character/LyraPawnData.h` |
| 3. 技能 | 角色的技能列表从哪里来，谁负责授予？ | `Source/LyraGame/Character/LyraPawnData.h`、`Source/LyraGame/AbilitySystem/LyraAbilitySet.cpp`、`Source/LyraGame/AbilitySystem/LyraAbilitySystemComponent.cpp` |
| 4. 装备 | 装备定义了什么，装备时怎么授予技能，卸下时怎么收回？ | `Source/LyraGame/Equipment/LyraEquipmentDefinition.h`、`Source/LyraGame/Equipment/LyraEquipmentManagerComponent.cpp` |

**教学顺序只决定先讲什么。** 如果第一课的角色已经引用后续课程的类型，就在第一课把必要文件建齐，先解释连接关系，后面再详细展开。

### Game Features 的真实对照

- `Source/LyraGame/GameModes/LyraExperienceDefinition.h` 声明了 `GameFeaturesToEnable` 和 `DefaultPawnData`。
- `Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp` 收集 Experience 和 Action Set 指定的插件，调用 `LoadAndActivateGameFeaturePlugin` 加载并激活。
- `Source/LyraGame/GameFeatures/GameFeatureAction_AddAbilities.cpp` 是主模块中添加技能的动作实现。`Plugins/GameFeatures/ShooterCore/ShooterCore.uplugin` 是具体功能插件的描述文件。重建时保留这两处各自的层级。

### 互相引用的真实对照

在 Lyra 的 `Source/LyraGame/AbilitySystem/` 目录下可以看到这组双向依赖。

| 文件 | 它怎么用到对方 |
| --- | --- |
| `LyraAbilitySystemComponent.cpp` | 引入 `Abilities/LyraGameplayAbility.h`，把技能实例转换成 `ULyraGameplayAbility` |
| `Abilities/LyraGameplayAbility.cpp` | 引入 `LyraAbilitySystemComponent.h`，通过 `GetLyraAbilitySystemComponentFromActorInfo()` 取得技能组件 |

讲到这一组时，两边的头文件和实现文件一起建，保留 `Abilities/` 子目录。四个文件各写一份说明。

## 四、解释 MD 如何归档

本规则放在 `AI_Skills/重建规则/`。后续每份解释文档放到对应的 `md/` 根目录下，完整保留项目文件的相对路径和扩展名，再加 `.md`。下面的路径与 Lyra 原文件逐字对应。

| 项目文件的相对路径 | 对应的说明路径 |
| --- | --- |
| `Source/LyraGame/Character/LyraCharacter.h` | `md/Source/LyraGame/Character/LyraCharacter.h.md` |
| `Source/LyraGame/Character/LyraCharacter.cpp` | `md/Source/LyraGame/Character/LyraCharacter.cpp.md` |
| `Plugins/GameFeatures/ShooterCore/ShooterCore.uplugin` | `md/Plugins/GameFeatures/ShooterCore/ShooterCore.uplugin.md` |

每份解释 MD 至少让初学者能回答下面五个问题。

1. **对应谁？** 写出两个工程共用的相对路径和 Lyra 原名，方便在两个项目间直接对照。
2. **负责什么？** 说明它在这一课解决的问题、由谁创建、什么时候运行。
3. **和谁连接？** 列出它引用谁、谁又调用它，并链接对应的解释 MD。
4. **值从哪里来？** 逐项说明关键成员、函数入参、出参、默认值和返回值。区分引擎传入、代码赋值、编辑器配置。
5. **实际怎么操作？** 按顺序写清编辑器入口、需要选择的真实资源和可观察结果。纯代码文件给出调用入口与阅读顺序。
