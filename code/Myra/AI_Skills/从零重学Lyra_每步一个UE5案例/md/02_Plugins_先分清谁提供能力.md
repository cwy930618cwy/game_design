# Plugins · 先分清谁提供能力

[返回首页](../00_新项目先读我.md) · [Lyra 插件目录](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins) · [Myra 插件目录](../../../Plugins) · [Myra 项目描述](../../../Myra.uproject)

## 先看插件属于哪个项目

| 名字 | 在哪里核对 | Myra 怎么用 |
| --- | --- | --- |
| ModularGameplayActors | Lyra 的 [ModularCharacter.h](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h#L15) 声明 `AModularCharacter` 继承 `ACharacter` | Myra 已有[教学版插件](../../../Plugins/ModularGameplayActors)。第 06 课让 `ALyraCharacter` 继承其中的 `AModularCharacter` |
| CommonGame | Lyra 的 [CommonGameInstance.h](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/CommonGameInstance.h#L25) 和 [CommonPlayerController.h](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/CommonPlayerController.h#L15) | 第 17 课计划接入游戏实例。迁移时 Myra 的 Plugins 里还没有 CommonGame |
| UEBridgeMCP | Myra 的[编辑器插件](../../../Plugins/UEBridgeMCP)与[连接说明](.codex/config.toml.md) | 仅用于编辑器协作。操作前先核实项目路径和当前地图。也可以按讲义手动练习 |

## 一个角色和一盏灯，把名称分清

```text
引擎 ModularGameplay
    提供 GameFrameworkComponentManager、初始化接口和组件请求
                ↑
项目 ModularGameplayActors
    提供能接入这些机制的角色等父类
                ↑
游戏模块 LyraGame（Myra 中为 Myra）
    ALyraCharacter 继承 AModularCharacter
                ↑
练习蓝图
    玩家 A 与练习角色 B 可以来自同一个父类
```

将来做小实验时，先让 A 和 B 并排站好。把添加灯的请求发给一个共同的、已经注册为接收者的类，两个匹配实例都会受到影响。再把目标缩小到 A 所属的专用子类，只看 A 亮。**按键由谁按，和请求的目标类覆盖谁，是两个问题。** 若目标只是切换 A 身上的灯，直接控制 A 自己的组件即可。

## 哪些能力由引擎提供

| 功能 | 在练习中的可见案例 |
| --- | --- |
| Enhanced Input | 在映射里改一个键，玩家控制方向随映射变化 |
| GameplayTags 模块 | 在输入配置的标签下拉框选 `InputTag.Move`，通过同一动作连接键盘和角色 |
| ModularGameplay | 同一类两个角色一起响应组件请求，收回请求后观察组件的变化 |
| GameFeatures | 当场景已能正常启动，再让一个功能随玩法进入和退出。用灯亮和熄灭表示效果 |
| GameplayAbilities | 后续单独做一个按键技能。启用插件只代表模块可用，还需要组件、授予和激活 |

Lyra 的 [GameFeatureAction_AddInputContextMapping.h](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameFeatures/GameFeatureAction_AddInputContextMapping.h#L16) 同时定义了映射与优先级结构、功能动作类。对照 [LyraHeroComponent.cpp](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L266) 里的 `AddMappingContext` 调用，区分角色初始化时加映射与功能激活时加映射。Myra 第 18 课只讲前一种。

## 给 Myra 加功能的顺序

1. 基础关卡与形状练习无需 Lyra 游戏插件。先让学生在编辑器里有东西可看。
2. 用到某个 Lyra 父类时，再对照原版构建该部分。分清 `.uplugin` 的模块声明、`.uproject` 的启用项、`Build.cs` 的编译依赖。三处各有用途。
3. 引擎自带插件在 Myra 的「编辑 → 插件」里检查。依赖以本机 Lyra 和 UE 5.6 的源码、描述文件为准。不要从其他项目搬入 DLL、Binaries 或 Intermediate。
4. MCP 的本机端口为 8096。若返回的工程路径不对应 Myra，先停止编辑器操作，核对连接。
