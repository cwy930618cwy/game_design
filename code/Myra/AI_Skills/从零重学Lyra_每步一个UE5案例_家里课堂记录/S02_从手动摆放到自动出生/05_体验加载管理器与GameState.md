# S02 · 第 05 课 · 体验加载管理器与 GameState

[上一课 · 世界设置选中体验](04_世界设置选中体验.md) · [下一课 · 组装
GameMode](06_组装GameMode.md)

**对应路线第 26 课（上）**　**目标**：先搭好体验加载的承载层：创建
`ULyraExperienceManagerComponent`，再由 `ALyraGameState`
持有它。本课只验证 GameState 中确实存在体验管理组件，不创建玩家、不生成
Pawn。

## 1. 本课完成后应该理解什么

第 04 课已经让 `L_Practice` 的 `LyraWorldSettings` 指向
`B_PracticeExperience`。但「地图点名体验」不等于「体验已经加载」。

本课建立中间环节：

``` text
L_Practice 的 WorldSettings
        │ 提供 Experience ID
        ▼
ALyraGameMode（下一课接入）
        │ 设置当前体验
        ▼
ALyraGameState
        └── ULyraExperienceManagerComponent
                └── 加载体验资产、记录加载状态、通知监听者
```

本课先实现组件与 GameState。GameMode 如何调用它，留到第 06 课。

## 2. 开始条件

-   第 03 课的 `LyraExperienceDefinition`、`LyraAssetManager`
    已编译并配置。
-   `B_PracticeExperience` 位于 `/Game/System/Experiences`，其
    `Default Pawn Data = TallPawnData`。
-   第 04 课已完成：`ALyraWorldSettings` 已编译，`L_Practice`
    的默认体验选中 `B_PracticeExperience`。
-   继续只使用 `L_Practice`；不要修改 `MainMap`，不要改项目全局默认
    GameMode。

> 本讲义按 Lyra 5.6.1 源码职责拆解。实际编译与编辑器结果以本机工程为准。

## 3. 新增第一个类：ULyraExperienceManagerComponent

文件位置：

-   `Source/Myra/GameModes/LyraExperienceManagerComponent.h`
-   `Source/Myra/GameModes/LyraExperienceManagerComponent.cpp`

继承关系：

``` cpp
UGameStateComponent
    └── ULyraExperienceManagerComponent
```

它负责把体验加载过程集中管理。Myra 采用简化实现：去掉 GameFeatures
插件加载、Action 执行和加载屏委托，只保留：

1.  接收当前体验的 `FPrimaryAssetId`。
2.  通过 AssetManager 加载体验资产。
3.  加载完成后保存当前体验并标记已加载。
4.  对外提供加载状态和当前体验访问接口。
5.  通知已经注册的监听者：体验加载完成。

需要保留的接口（与原始课程源码保持一致）：

-   `SetCurrentExperience(FPrimaryAssetId)`
-   `IsExperienceLoaded()`
-   `GetCurrentExperienceChecked()`
-   `CallOrRegister_OnExperienceLoaded(...)`

Lyra
参考位置：`GameModes/LyraExperienceManagerComponent.h:30,47,56,64,67`；`.cpp:56,82,123,214`。

**本课不要自行改接口名称或参数类型。** 第 06 课的 GameMode
会调用这些接口。

## 4. 新增第二个类：ALyraGameState

文件位置：

-   `Source/Myra/GameModes/LyraGameState.h`
-   `Source/Myra/GameModes/LyraGameState.cpp`

继承关系：

``` cpp
AGameStateBase
    └── ALyraGameState
```

`ALyraGameState` 的职责很简单：在构造函数中创建一个
`ULyraExperienceManagerComponent`，让当前游戏状态对象拥有体验管理器。

关键点：

-   组件由 C++ 构造函数创建。
-   不需要在蓝图组件面板里手动点击「添加」。
-   第 06 课会让 `ALyraGameMode` 的 `GameStateClass` 指向
    `ALyraGameState`。

Lyra 参考位置：`GameModes/LyraGameState.h:27,81-82`；`.cpp:30`。

## 5. 编译与编辑器验证

按项目统一编译方法编译
`MyraEditor Win64 Development`。编译成功后重新打开工程。

本课只做以下检查：

1.  C++ 类 `ULyraExperienceManagerComponent` 与 `ALyraGameState`
    能被编辑器识别。
2.  打开 `ALyraGameState`（或后续创建的蓝图子类），在组件树中能看到
    `ExperienceManagerComponent`。
3.  确认它是构造函数创建的组件，不是手动添加的普通组件。

此时还没有把 `ALyraGameState` 配给任何
GameMode，所以播放时不要求自动出生，也不要求出现高个子方块。

## 6. 本课代码清单

-   `Source/Myra/GameModes/LyraExperienceManagerComponent.h`
-   `Source/Myra/GameModes/LyraExperienceManagerComponent.cpp`
-   `Source/Myra/GameModes/LyraGameState.h`
-   `Source/Myra/GameModes/LyraGameState.cpp`

原第 05
课的配套源码包包含本课及后续课程所需文件。若使用整包，请按本课清单识别本阶段新增的两个类；不要因此提前配置地图。

## 7. 保存与验收

-   [ ] 两个 C++ 类已加入工程并编译通过。
-   [ ] 重开编辑器后能识别两个类。
-   [ ] `ALyraGameState` 的组件树中存在 `ExperienceManagerComponent`。
-   [ ] 没有修改 `MainMap`。
-   [ ] 没有修改 `GlobalDefaultGameMode`，也没有要求本课播放时生成角色。

**过关标准**：能说明 `GameState` 为什么需要持有
`ExperienceManagerComponent`，并能在组件树中指出它。

下一课：创建 Controller、PlayerState 和
GameMode，把体验加载管理器接入真正的游戏模式。
