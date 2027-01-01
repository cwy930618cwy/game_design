# S02 · 第 06 课 · 组装 LyraGameMode

[上一课 · 体验加载管理器与 GameState](05_体验加载管理器与GameState.md) ·
[下一课 · 自动出生与实机验证](07_自动出生与实机验证.md)

**对应路线第 26 课（中）**　**目标**：补齐玩家控制器、玩家状态和
GameMode；创建 `B_PracticeGameMode`，把四个默认类配好，并且只在
`L_Practice` 上覆盖游戏模式。本课重点是「模式配置正确、能找到体验与
PawnData」，完整出生验证留到第 07 课。

## 1. 开始条件

-   第 03、04 课已完成，`B_PracticeExperience` 已设置
    `Default Pawn Data = TallPawnData`。
-   第 04 课的 `L_Practice` 世界设置类为
    `LyraWorldSettings`，默认体验选中 `B_PracticeExperience`。
-   第 05 课已完成：`ULyraExperienceManagerComponent`、`ALyraGameState`
    已编译，GameState 中有体验管理组件。
-   `PracticeHero` 已退出自动接管；`PlayerStart` 位于 `(0,0,92)`。
-   不修改 `MainMap`，不修改项目全局 `GlobalDefaultGameMode`。

## 2. 新增两个玩家框架类

### 2.1 ALyraPlayerController

文件位置：

-   `Source/Myra/Player/LyraPlayerController.h`
-   `Source/Myra/Player/LyraPlayerController.cpp`

继承 `APlayerController`。本阶段只作为 Lyra
风格的控制器类型占位，不需要额外增加复杂逻辑。

Lyra 参考：`Player/LyraPlayerController.h:33`。

### 2.2 ALyraPlayerState

文件位置：

-   `Source/Myra/Player/LyraPlayerState.h`
-   `Source/Myra/Player/LyraPlayerState.cpp`

继承 `APlayerState`。增加 `PawnData` 字段，以及：

-   `SetPawnData(...)`
-   `GetPawnData()`

Myra 版本去掉 Lyra 的 `AbilitySets` 与复制逻辑，因为当前 `ULyraPawnData`
没有 `AbilitySets` 字段。

Lyra 参考：`Player/LyraPlayerState.h:66,68,147`；`.cpp:185`。

## 3. 新增 ALyraGameMode

文件位置：

-   `Source/Myra/GameModes/LyraGameMode.h`
-   `Source/Myra/GameModes/LyraGameMode.cpp`

继承 `AGameModeBase`。它负责把
WorldSettings、ExperienceManager、PawnData 和 Pawn 生成流程连接起来。

### 3.1 构造函数指定默认类

构造函数需要设置：

``` cpp
GameStateClass = ALyraGameState::StaticClass();
PlayerControllerClass = ALyraPlayerController::StaticClass();
PlayerStateClass = ALyraPlayerState::StaticClass();
DefaultPawnClass = ALyraCharacter::StaticClass();
```

`ALyraCharacter` 是 S01 中 `B_SimpleHeroPawn`、`B_TallHeroPawn`
的共同祖先。这里的 `DefaultPawnClass` 是基础类型；实际生成哪一种身体由
PawnData 的 `PawnClass` 决定。

Lyra 参考：`LyraGameMode.cpp:33-43`。Lyra 另外设置的
`GameSessionClass`、`HUDClass`、`ReplaySpectatorPlayerControllerClass`，Myra
当前可以省略，使用引擎默认值。

### 3.2 读取地图指定的体验

`InitGame` 安排下一帧调用
`HandleMatchAssignmentIfNotExpectingOne`。该函数按优先级确定体验
ID；没有更高优先级覆盖时，通过：

``` cpp
Cast<ALyraWorldSettings>(GetWorldSettings())
```

读取第 04 课设置的 `B_PracticeExperience`，再调用
`OnMatchAssignmentGiven`，最终交给：

``` cpp
ExperienceComponent->SetCurrentExperience(ExperienceId);
```

Lyra 参考：`LyraGameMode.cpp:80-86, 88-165, 133-139, 289-298`。

**后备名提醒**：Lyra 的最终后备体验名是
`FPrimaryAssetId("LyraExperienceDefinition", "B_LyraDefaultExperience")`。如果
Myra
代码照用这个后备名，必须真的创建同名体验蓝图资产；名字本身不会自动创建资产。本练习明确指定
`B_PracticeExperience`，不依赖该后备名。

### 3.3 根据 PawnData 决定 PawnClass

GameMode 获取 PawnData 的顺序：

1.  先查 PlayerState 上是否已有 PawnData。
2.  没有时，查当前 Experience 的 `DefaultPawnData`（本练习是
    `TallPawnData`）。
3.  再没有时，才查 AssetManager 的后备 `DefaultPawnData`。

`GetDefaultPawnClassForController_Implementation` 使用
`PawnData->PawnClass`；若没有有效 PawnData，则回退到父类实现。

Lyra 参考：`LyraGameMode.cpp:45-78, 328-337`。

### 3.4 体验加载完成后再重生玩家

`InitGameState` 注册体验加载完成回调。体验加载完成后，GameMode 遍历尚无
Pawn 的 PlayerController，并调用 `RestartPlayer(PC)`。

这样可以保证体验加载完成后才开始生成玩家。具体出生结果在第 07 课验证。

Lyra 参考：`LyraGameMode.cpp:305-319, 452-457`。

## 4. 编译并创建模式蓝图

新增三个类后，编译 `MyraEditor Win64 Development`，成功后重开工程。

在内容浏览器中：

1.  按 **Ctrl + 空格** 打开内容抽屉。
2.  在 `System` 下创建 `GameModes`
    文件夹（也可以放在其他位置，但路径保持一致）。
3.  右键空白处 → **蓝图类** →「所有类」搜索 `LyraGameMode`。
4.  创建蓝图并命名为 `B_PracticeGameMode`。
5.  打开蓝图，进入「类默认值」，确认四项：

  属性                                      应选择
  ----------------------------------------- ------------------------
  游戏状态类（Game State Class）            `LyraGameState`
  玩家控制器类（Player Controller Class）   `LyraPlayerController`
  玩家状态类（Player State Class）          `LyraPlayerState`
  默认 Pawn 类（Default Pawn Class）        `LyraCharacter`

如果某项找不到对应类，先不要继续配置地图：检查对应 C++
类是否编译成功、蓝图父类是否选对。

保存 `B_PracticeGameMode`。

## 5. 只给 L_Practice 设置模式覆盖

1.  打开 `L_Practice`。
2.  打开「世界设置」面板。
3.  找到「游戏模式重载（Game Mode Override）」。
4.  选择 `B_PracticeGameMode`。
5.  按 **Ctrl + S** 保存地图。

**不要**修改 `Config/DefaultEngine.ini` 中的
`GlobalDefaultGameMode`，也不要修改
`MainMap`。本阶段只让练习地图使用新模式；全项目默认玩法留到路线第 29
课再决定。

## 6. 本课验收

-   [ ] `ALyraPlayerController`、`ALyraPlayerState`、`ALyraGameMode`
    已加入并编译通过。
-   [ ] `B_PracticeGameMode` 的父类是 `LyraGameMode`。
-   [ ] 四项类默认值分别指向
    `LyraGameState`、`LyraPlayerController`、`LyraPlayerState`、`LyraCharacter`。
-   [ ] `L_Practice` 的「游戏模式重载」是 `B_PracticeGameMode`。
-   [ ] `L_Practice` 的「默认游戏玩法体验」仍是 `B_PracticeExperience`。
-   [ ] `MainMap` 和 `GlobalDefaultGameMode` 均未修改。

本课暂时不以「已经出现高个子方块」作为验收要求；完整自动出生在下一课检查。

**过关标准**：能在 `B_PracticeGameMode` 类默认值中指出四个类，并能说明
GameMode 如何从 WorldSettings 取得 Experience、再从 Experience 取得
PawnData。
