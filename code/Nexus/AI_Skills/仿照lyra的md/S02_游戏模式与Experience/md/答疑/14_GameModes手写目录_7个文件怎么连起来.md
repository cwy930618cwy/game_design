# S02 第 14 课 · GameModes 里这 7 个文件，怎么连起来？

[先跟策划在 UE5 里点一遍 · 让 MainMap 自动生成英雄](./14_策划打开UE5后怎么点_让MainMap自动生成英雄.md)

[打开手写目录](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/) · [回到第 14 课](../从零开始/14_整局共用一个组件_LyraGameState.md) · [S02 目录](../00_从体验到角色出生.md)

**先把同名的 `.h` 和 `.cpp` 合起来看。** 你写了 4 个类。两组各管一件事。

## 图一　先看你已经写出来的两组关系

```text
第一组　策划在编辑器里选什么？

  LyraWorldSettings（第 06 课，地图设置）
    │  DefaultGameplayExperience 这一格，选一份体验蓝图
    ▼
  LyraExperienceDefinition（第 04 课，规定体验蓝图里能填什么）
    └─ DefaultPawnData 这一格，选一份角色数据


第二组　按运行以后，谁负责加载？

  LyraGameState（第 14 课，本局的游戏状态）
    │  构造时用 CreateDefaultSubobject 创建
    ▼
  LyraExperienceManagerComponent（第 07～13 课，体验管理组件）
    ├─ CurrentExperience   这局用的是哪份体验？
    └─ LoadState           这份体验加载好了吗？
```

**第 14 课这一行，只把第二组连起来了。** 在 [LyraGameState.cpp 第 9 行](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraGameState.cpp#L9)，你创建了组件。它刚创建时，`CurrentExperience` 还空着，`LoadState` 是 `Unloaded`。

那第一组选好的体验，怎么交给第二组？你现在翻遍这 7 个文件，也找不到负责交接的那一行。它写在后面的 **`LyraGameMode.cpp`** 里。

## 图二　把两组连起来，只跟一次 MainMap 开局

假设策划在 `MainMap` 里明确选了项目已有的 `B_LyraDefaultExperience`，没有额外的启动参数。下面每个箭头都写了谁做什么。标着「后面写」的部分，先知道位置就行。

```text
① UE 创建 LyraGameState
   └─ 它先创建体验管理组件，组件等着接收体验。          第 14 课

② LyraGameMode（后面写）问 LyraWorldSettings
   │  调用 GetDefaultGameplayExperience()              第 20 课调用第 06 课
   │  得到这张地图选的体验 ID
   ▼
③ LyraGameMode（后面写）去 GameState 找到①的组件
   │  调用 SetCurrentExperience(ExperienceId)          第 21 课调用第 10 课
   ▼
④ LyraExperienceManagerComponent
   │  按 ID 找到 B_LyraDefaultExperience
   │  把蓝图的默认对象记在 CurrentExperience 里
   │  等资源准备好，改为 Loaded，通知 GameMode          第 11～12 课
   ▼
⑤ LyraGameMode（后面写）要给玩家选角色
   │  这名玩家还没有自己的角色数据，就读体验里的
   │  DefaultPawnData                                 第 24 课读第 04 课的字段
   ▼
   SimplePawnData → B_SimpleHeroPawn
```

如果你打开原来的 `MainMap`，看到地图的体验一栏是空的，也能走到同一个结果。第 ② 步拿不到有效 ID 时，游戏模式会[选用默认体验](../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L77)。

### 最关键的两行，放在一起看

下面摘自**完整主工程**的两个方法。先看等号左边的 `ExperienceId`，再看下一行括号里传的是什么。

```cpp
// 第 20 课，GameMode 问地图，拿到体验 ID。
ExperienceId = TypedWorldSettings->GetDefaultGameplayExperience();

// 第 21 课，GameMode 把选定的 ID 传给 GameState 身上的组件。
ExperienceComponent->SetCurrentExperience(ExperienceId);
```

[第一行在主工程第 69 行](../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L69) · [第二行在主工程第 95 行](../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L95)

所以，**地图保存的是策划选的蓝图类，组件保存的是运行时读到的那份配置。** 两边都写着 `ULyraExperienceDefinition`，因为它们说的是同一种体验。

## 对着 Rider 找文件时，看这 7 行就够了

| 手写文件，点开能到对应代码 | 哪一课写 | 先看这一处 |
| --- | --- | --- |
| [LyraExperienceDefinition.h](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraExperienceDefinition.h#L19) | [04](../从零开始/04_配置放在哪_LyraExperienceDefinition.md) | `DefaultPawnData`，体验里选哪份角色数据。这一版只声明字段，一个头文件就够了 |
| [LyraWorldSettings.h](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraWorldSettings.h#L23) | [06](../从零开始/06_每张地图选什么_LyraWorldSettings.md) | `DefaultGameplayExperience`，地图上让策划选体验的格子 |
| [LyraWorldSettings.cpp](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraWorldSettings.cpp#L7) | 06 | `GetDefaultGameplayExperience()`，把地图的选择转换成 ID 返回 |
| [LyraExperienceManagerComponent.h](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L62) | [07](../从零开始/07_先定义就绪通知_FOnLyraExperienceLoaded.md)～[08](../从零开始/08_让体验组件记住进度_LoadState.md) | `CurrentExperience` 和 `LoadState`，记住选了谁、加载到哪了 |
| [LyraExperienceManagerComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L25) | 07 建文件，08～13 写实现 | 先看第 [10](../从零开始/10_拿到体验蓝图_SetCurrentExperience.md) 课的 `SetCurrentExperience`，ID 从这里进来 |
| [LyraGameState.h](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraGameState.h#L23) | [14](../从零开始/14_整局共用一个组件_LyraGameState.md) | `ExperienceManagerComponent`，留一个成员变量保存组件指针 |
| [LyraGameState.cpp](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraGameState.cpp#L9) | 14 | `CreateDefaultSubobject`，创建组件，把返回的指针存进上面那个变量 |

**现在只记一句话就够了。地图选体验，体验里选角色数据。GameState 创建组件，GameMode 把选好的体验交给组件加载。**

---

### 手写时顺便留意两处

- [LyraExperienceDefinition.h 第 21 行](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraExperienceDefinition.h#L21)和 [LyraWorldSettings.h 第 25 行](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraWorldSettings.h#L25)末尾各多了一行三个反引号。那是 Markdown 代码块的结束标记，C++ 文件写到 `};` 就结束。
- [体验组件的 .cpp](../../../../学习仿照lyra项目/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L95) 目前写到了登记通知的方法。第 13 课还有[两个查询方法](../从零开始/13_早到和晚到_CallOrRegister.md#再写两个只读查询)要补上，分别用来问「加载好了吗」和「当前是哪份体验」。
