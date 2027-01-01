# S02 · 第 05 课 · 组装 GameMode，让角色从出生点自动出现

[上一课 · 世界设置选中体验](04_世界设置选中体验.md) · [学习路线](../../从零重学Lyra_每步一个UE5案例/md/05_每一步都有UE5案例.md) · [进度表](../../从零重学Lyra_每步一个UE5案例/md/07_上课模板与进度.md) · [课堂目录](../../从零重学Lyra_每步一个UE5案例/md/课堂记录/00_课堂目录.md)

**对应路线第 26 课。**　**目标**　把 GameState、体验组件、控制器、玩家状态和 GameMode 成套配齐，建一份模式蓝图只给 `L_Practice` 设模式覆盖。播放前关卡里没有手摆英雄，点播放后从 `PlayerStart` 自动出现 `B_TallHeroPawn`（高个子白色方块），并能按 W 走、转视角、碰墙。这是「自动出生」链路第一次真正跑通。

**开始条件**　第 03、04 课已完成：`LyraExperienceDefinition`、`LyraAssetManager`、`ALyraWorldSettings` 已编译并配置；`B_PracticeExperience` 在 `/Game/System/Experiences` 下，`Default Pawn Data = TallPawnData`；`L_Practice` 世界设置类为 `LyraWorldSettings`，默认体验选中 `B_PracticeExperience`。`PracticeHero` 已退出自动接管，`PlayerStart` 在 `(0,0,92)`。

> 本课为**预写讲义**：编辑器操作与预期画面按 Lyra 5.6.1 源码推演，实机结果以你跟做时为准。源码随本课[配套源码包](配套/05_源码.zip)提供，解压进 Myra 工程编译后即可用。按路线说明，本课底层文件较多，**一次成套准备、分四次演示**，每次只展示一个结果，不要一次改完就指望全通。

## 1　需要一次配齐的 C++ 依赖（五份）

本课把自动出生链路的最后一截补齐。Myra 沿 Lyra 5.6.1 的类名与职责，但去掉技能系统、复制、GameFeatures 等无关部分，只保留「读体验 → 取 PawnData → 生成 Pawn → 交数据」这条线。

| 类 | 继承 | 关键成员 / 方法 | Lyra 依据 |
| --- | --- | --- | --- |
| `ULyraExperienceManagerComponent` | `UGameStateComponent` | `SetCurrentExperience(FPrimaryAssetId)`、`IsExperienceLoaded()`、`GetCurrentExperienceChecked()`、`CallOrRegister_OnExperienceLoaded` | `GameModes/LyraExperienceManagerComponent.h:30,47,56,64,67`；`.cpp:56,82,123,214` |
| `ALyraGameState` | `AGameStateBase` | 构造中创建 `ExperienceManagerComponent` | `GameModes/LyraGameState.h:27,81-82`；`.cpp:30` |
| `ALyraPlayerController` | `APlayerController` | 空壳占位即可 | `Player/LyraPlayerController.h:33` |
| `ALyraPlayerState` | `APlayerState` | `PawnData` 字段 + `SetPawnData` / `GetPawnData` | `Player/LyraPlayerState.h:66,68,147`；`.cpp:185` |
| `ALyraGameMode` | `AGameModeBase` | 构造函数指定各类默认值 + 读体验、选 PawnClass、生成并交 PawnData | `GameModes/LyraGameMode.h:37`；`.cpp:33-43,45-78,80-86,88-165,289-298,305-319,328-375,452-457` |

几个必须对准的细节：

1. **GameMode 构造函数指定五个默认类**（`LyraGameMode.cpp:33-43`）：

   ```cpp
   GameStateClass = ALyraGameState::StaticClass();
   PlayerControllerClass = ALyraPlayerController::StaticClass();
   PlayerStateClass = ALyraPlayerState::StaticClass();
   DefaultPawnClass = ALyraCharacter::StaticClass();
   ```

   Myra 的 `ALyraCharacter` 就是 S01 第 06 课写的那个角色类（`B_SimpleHeroPawn`、`B_TallHeroPawn` 的共同祖先），`DefaultPawnClass` 指向它；具体生成哪一具身体由 PawnData 决定，见第 4 点。Lyra 另外设了 `GameSessionClass`、`HUDClass`、`ReplaySpectatorPlayerControllerClass`，Myra 可省略，用引擎默认。

2. **启动下一帧读体验**（`LyraGameMode.cpp:80-86, 88-165`）：`InitGame` 用 `SetTimerForNextTick` 调 `HandleMatchAssignmentIfNotExpectingOne`，按优先级确定体验 ID；无覆盖时经 `Cast<ALyraWorldSettings>(GetWorldSettings())->GetDefaultGameplayExperience()` 拿到第 04 课选的 `B_PracticeExperience`（`:133-139`），再 `OnMatchAssignmentGiven`（`:289-298`）调 `ExperienceComponent->SetCurrentExperience(ExperienceId)`。

   **后备名提醒**：`LyraGameMode.cpp:160` 的最终后备是 `FPrimaryAssetId("LyraExperienceDefinition", "B_LyraDefaultExperience")`。Myra 若照抄这行，**必须现场从自己的 `LyraExperienceDefinition` 类建出同名体验蓝图**，不能指望写个名字就凭空变成资产；本课已用世界设置显式指向 `B_PracticeExperience`，不依赖这个后备名。

3. **体验组件加载完成后才生成玩家**（`LyraGameMode.cpp:452-457, 305-319`）：`InitGameState` 注册 `OnExperienceLoaded` 回调；体验加载完，`OnExperienceLoaded` 遍历尚无 Pawn 的 `PlayerController`，调 `RestartPlayer(PC)`。这样保证生成角色时体验已就绪。

4. **选 PawnClass 并交 PawnData**（`LyraGameMode.cpp:45-78, 328-337, 345-375`）：

   ```cpp
   // GetDefaultPawnClassForController_Implementation
   if (const ULyraPawnData* PawnData = GetPawnDataForController(InController))
   {
       if (PawnData->PawnClass) return PawnData->PawnClass;
   }
   return Super::GetDefaultPawnClassForController_Implementation(InController);
   ```

   `GetPawnDataForController` 先查 PlayerState 上的 PawnData，没有就查体验的 `DefaultPawnData`（`TallPawnData`），再退回资产管理器的后备 `DefaultPawnData`（`LyraGameMode.cpp:64-73`）。`SpawnDefaultPawnAtTransform_Implementation` 生成 `PawnData->PawnClass` 后，找到 `ULyraPawnExtensionComponent` 调 `SetPawnData(PawnData)`（`:358-360`），于是 Myra 的 `S01 PawnData=` 日志会打印出 `TallPawnData`。

   **Myra 的简化**：`ALyraExperienceManagerComponent` 去掉 GameFeatures 插件加载、Action 执行和加载屏委托，只保留「加载体验资产 → 标记已加载 → 广播」；`ALyraPlayerState` 去掉 `AbilitySets` 与复制（Lyra `LyraPlayerState.cpp:203` 遍历 `PawnData->AbilitySets`，Myra 的 `ULyraPawnData` 没有这项）；`ULyraExperienceDefinition` 同样没有 AbilitySets。新增 C++ 后照[统一编译方法](../../从零重学Lyra_每步一个UE5案例/md/课堂记录/S01_从空白到角色移动/00_明天从这里开始.md#build)编译 `MyraEditor Win64 Development`，编译通过再重开工程。

## 2　建模式蓝图，只给练习图设模式覆盖

1. 按 **Ctrl + 空格**，在 `System` 下新建 `GameModes` 文件夹（也可放内容根目录，路径自定但要一致）。右键空白处 → **蓝图类** → 「所有类」搜 `LyraGameMode`，命名 `B_PracticeGameMode`。
2. 双击 `B_PracticeGameMode` → **类默认值**，确认四项默认值（这是**第一次演示：在模式默认值选到控制器**）：
   - **游戏状态类（Game State Class）** = `LyraGameState`
   - **玩家控制器类（Player Controller Class）** = `LyraPlayerController`
   - **玩家状态类（Player State Class）** = `LyraPlayerState`
   - **默认 Pawn 类（Default Pawn Class）** = `LyraCharacter`
   若某格为空，说明第 1 节的 C++ 未编译或类未选对，先回头补。
3. 按 **Ctrl + S** 保存。
4. **只给 `L_Practice` 设模式覆盖**：打开 `L_Practice` → 世界设置面板 → 「游戏模式重载（Game Mode Override）」选 `B_PracticeGameMode`，Ctrl + S 保存地图。不要改 `Config/DefaultEngine.ini` 的 `GlobalDefaultGameMode`，也不要动 `MainMap`——路线第 29 课才决定全项目默认玩法，本阶段只在练习图覆盖。

## 3　分四次演示，每次只看一个结果

路线要求「必要依赖先成套准备，一次只展示其中一个结果」。按下面四步依次核对，不要跳。

**演示一 · 在模式默认值选到控制器**：打开 `B_PracticeGameMode` 的类默认值，逐格点开上面的四个类下拉，能指出 `LyraPlayerController`。此时不改地图、不播放。

**演示二 · 选到玩家状态**：同一面板，指出 `Player State Class = LyraPlayerState`、`Default Pawn Class = LyraCharacter`。仍不播放。

**演示三 · 看到 GameState 和组件**：类默认值指出 `Game State Class = LyraGameState`。再打开 `ALyraGameState` 或它的蓝图子类，在组件树确认 `ExperienceManagerComponent`（`UGameStateComponent` 的子类，由构造函数创建，不是手动「＋ 添加」）。仍不播放。

**演示四 · 播放生成**：切回 `L_Practice`，确认大纲里**没有**手摆英雄占用玩家 0（第 02 课已撤），`PlayerStart` 在 `(0,0,92)`，世界设置「默认游戏玩法体验」是 `B_PracticeExperience`、「游戏模式重载」是 `B_PracticeGameMode`。在绿色「运行」旁菜单勾「默认玩家出生点」、点「选中的视口」播放。

| 观察点 | 预期现象 | 说明 |
| --- | --- | --- |
| 视口 | 从 `PlayerStart` 出现**高个子**白色方块（240 厘米），镜头在后方 | `B_PracticeExperience` → `TallPawnData` → `B_TallHeroPawn` |
| 大纲搜 `Pawn` | 运行中出现 `B_TallHeroPawn_C_0` 一类实例；停止后消失 | 由 GameMode 临时生成，不保存进地图 |
| 输出日志搜 `S01` | 出现 `S01 PawnData=TallPawnData` 和 `S01 Hero Config=InputData_Hero ...` | 自动出生时 GameMode 把 PawnData 交给了扩展组件 |
| 操作 | W 前进、A/D 横移、鼠标转向后 W 沿新方向、正面被 `StopBlock` 挡住 | 与 S01 第 18～20 课同一套输入 |
| 停止再播放 | 角色消失后重新从出生点出现，仍能控制 | 每次播放重新走一遍体验加载与生成 |

按 **Esc** 停止，运行时角色消失，手摆的 `PracticeHero` 也不回来（它已退出自动接管）。

## 4　读代码：从点播放到方块出现的完整调用链

把前四课的源码串成一条线，每一步都已在前面核对过行号：

1. `AGameModeBase::InitGame`（`Engine/.../GameModeBase.cpp`）→ Myra `ALyraGameMode::InitGame` 设下一 tick（`LyraGameMode.cpp:80-86`）。
2. `HandleMatchAssignmentIfNotExpectingOne` 读 `ALyraWorldSettings::GetDefaultGameplayExperience()`（`LyraGameMode.cpp:133-139`，`LyraWorldSettings.cpp:18-32`）→ 得到 `B_PracticeExperience` 的主资产 ID → `OnMatchAssignmentGiven` → `ULyraExperienceManagerComponent::SetCurrentExperience`（`:289-298`，`LyraExperienceManagerComponent.cpp:56`）。
3. 体验加载完成触发 `OnExperienceLoaded`（`LyraGameMode.cpp:305-319`）→ `RestartPlayer(PC)` → 引擎 `RestartPlayerAtPlayerStart` 从 `PlayerStart` 取位置（`GameModeBase.cpp:1225`）→ `SpawnDefaultPawnAtTransform`。
4. `ALyraGameMode::SpawnDefaultPawnAtTransform_Implementation` 用 `GetDefaultPawnClassForController`（`:328-337`）取 `PawnData->PawnClass`，生成 `B_TallHeroPawn`，再 `PawnExtComp->SetPawnData(PawnData)`（`:345-360`），`SetPawnData` 打印 `S01 PawnData=TallPawnData`（`LyraPawnExtensionComponent.cpp:46`）。
5. `ULyraHeroComponent` 随后按 PawnData 的 `InputConfig` 绑定 W/A/S/D 与鼠标（`LyraHeroComponent.cpp:111`），角色就能被控制。

一方块如何变得 controllable：`ALyraCharacter::PostInitializeComponents` 里原有的 `PracticePawnData` 分支（`Source/Myra/Character/LyraCharacter.cpp:35-41`）此刻不冲突——手摆实例已不在关卡里，而自动生成的角色 PawnData 由 GameMode 直接调用 `SetPawnData` 提供。路线第 27 课会再检查这套自动出生并清除临时预设。

## 5　本课代码清单

[本课增量源码包](配套/05_源码.zip) · [统一编译方法](../../从零重学Lyra_每步一个UE5案例/md/课堂记录/S01_从空白到角色移动/00_明天从这里开始.md#build)

解压到 Myra 根目录，包内路径从 Myra 根目录算起：

- `Source/Myra/GameModes/LyraExperienceManagerComponent.h` / `.cpp`
- `Source/Myra/GameModes/LyraGameState.h` / `.cpp`
- `Source/Myra/GameModes/LyraGameMode.h` / `.cpp`
- `Source/Myra/Player/LyraPlayerController.h` / `.cpp`
- `Source/Myra/Player/LyraPlayerState.h` / `.cpp`

## 6　保存与核对

- [ ] 五份 C++ 类已加入并编译通过，工程已重开。
- [ ] `B_PracticeGameMode` 的类默认值四项指到 `LyraGameState`、`LyraPlayerController`、`LyraPlayerState`、`LyraCharacter`，已保存。
- [ ] 只有 `L_Practice` 的世界设置「游戏模式重载」设为 `B_PracticeGameMode`；`MainMap` 与 `GlobalDefaultGameMode` 未改。
- [ ] `B_PracticeExperience` 的 `Default Pawn Data = TallPawnData`，地图世界设置「默认游戏玩法体验」仍选中它。
- [ ] 播放前大纲无手摆英雄占用玩家 0；播放后从 `PlayerStart` 出现高个子方块，日志有 `S01 PawnData=TallPawnData` 和 `S01 Hero ...`，能走、转向、碰墙。
- [ ] Esc 停止后运行时角色消失，再播放重新出现。

**排查顺序**（播放没出高个子时按顺序查）：① 世界设置「游戏模式重载」是否真设成 `B_PracticeGameMode`、模式是否已保存；② 世界设置「默认游戏玩法体验」是否仍是 `B_PracticeExperience`，以及启动参数 / PIE 开发者设置有没有 `Experience=` 覆盖（`LyraGameMode.cpp:93-130`）；③ `B_PracticeExperience` 的 `Default Pawn Data` 是否指向 `TallPawnData`；④ `TallPawnData` 的 `Pawn Class` 是否是 `B_TallHeroPawn`；⑤ 日志搜 `Identified experience` 与 `S01 PawnData` 看断点在哪一环；⑥ 若仍出生 `DefaultPawn` 或白球，说明 `ALyraGameMode` 没生效，回查第 1 节构造函数和模式覆盖。

**过关**　你能从点播放到方块出现，逐环说出「世界设置点名体验 → GameMode 加载体验 → 取 DefaultPawnData → 取 PawnClass 生成 → 交 PawnData 给扩展组件」，并亲手用日志验证。下一课（路线第 27 课）保持自动出生，专查新角色能否 W 走、转视角、碰墙，并清除临时预设。
