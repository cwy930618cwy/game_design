# Source · 从屏幕上的现象找旧工程里的代码

[返回首页](../00_新项目先读我.md) · [插件](02_Plugins_先分清谁提供能力.md) · [配置](03_Config_什么时候填哪一项.md)

这是对 [旧工程 Source](E:/ue5/game_design/code/Nexus/Source) 的总结。**新工程不需要先有这些文件。** 等轮到某个现象，再打开对应一行。表中同名的 `.h` 和 `.cpp` 合起来看，前者声明能做什么，后者写具体怎么做。

## 最容易混淆的两件事

```text
先解决「我控制的是谁」
    本关采用的 GameMode → 本局 Experience → PawnData → PawnClass → 生成角色

再解决「我按 W，为什么它会动」
    W → 输入映射 → 移动动作 → 已绑定的 Input_Move → 给这个角色前进方向
```

能看见一个角色，只说明它被摆放或生成了。要能控制它，还要有控制器接管、输入映射生效、动作绑定到这个角色。

## 从 UE 中的一个操作找入口

| 看到的现象 | 在旧工程找哪里 | 这一处做什么 |
| --- | --- | --- |
| 创建蓝图时能搜到角色父类 | [LyraCharacter.h](E:/ue5/game_design/code/Nexus/Source/LyraGame/Character/LyraCharacter.h) | `ALyraCharacter` 继承 `AModularCharacter`，由 UE 反射系统识别 |
| 角色已经有移动、相机、扩展组件 | [LyraCharacter.cpp](E:/ue5/game_design/code/Nexus/Source/LyraGame/Character/LyraCharacter.cpp) | 父类本来会建移动组件，构造前替换其类型。相机和扩展组件由本类创建 |
| 调整移动上限或镜头偏移 | [Character](E:/ue5/game_design/code/Nexus/Source/LyraGame/Character) 和 [Camera](E:/ue5/game_design/code/Nexus/Source/LyraGame/Camera) | 移动组件负责移动条件，`CanAttemptJump` 只判断是否能尝试。`FindCameraComponent` 用来查找相机，镜头随谁走要看组件挂接 |
| 在数据资产里选角色和输入配置 | [LyraPawnData.h](E:/ue5/game_design/code/Nexus/Source/LyraGame/Character/LyraPawnData.h) | `PawnClass` 选类，`InputConfig` 选一份动作与标签对应表 |
| 给玩家角色添加 Hero | [LyraHeroComponent.cpp](E:/ue5/game_design/code/Nexus/Source/LyraGame/Character/LyraHeroComponent.cpp) | 本地玩家准备好后，加输入映射、绑动作、处理移动和视角。旧版由角色蓝图加 Hero |
| 按 W 前进 | [Input](E:/ue5/game_design/code/Nexus/Source/LyraGame/Input) 与 [LyraGameplayTags.cpp](E:/ue5/game_design/code/Nexus/Source/LyraGame/LyraGameplayTags.cpp) | `InputTag.Move` 找到动作，`BindNativeAction` 绑定回调，`Input_Move` 将向量 Y 用于前进、X 用于横移 |
| 新角色要等数据到齐才接输入 | [LyraPawnExtensionComponent.cpp](E:/ue5/game_design/code/Nexus/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp) | 角色被接管、收到角色数据或输入组件到位时，重新检查初始化条件 |
| 角色和控制器是分开的 | [Player](E:/ue5/game_design/code/Nexus/Source/LyraGame/Player) | `LyraPlayerController` 控制当前身体。`LyraPlayerState` 保存该玩家的 PawnData，角色重新生成时能再用 |

**按键的两个时刻要分开。** 角色准备好时，Hero 用标签查到动作并绑定一次。玩家按住 W 时，增强输入触发已绑定的回调。无需每帧重新查标签。

## GameModes · 用一次开局把五个类串起来

只在该局实际采用 `ALyraGameMode` 或它的子类时看这张图。使用引擎默认 GameModeBase 的新关卡还没接到这里。

```text
UE 创建 GameState → GameState 创建 ExperienceManagerComponent
                                ↑
GameMode 先登记加载完成时要调用的方法
    ↓
读取开局参数或 WorldSettings 里的体验选择
    ↓
GameMode 将体验 ID 交给组件的 SetCurrentExperience
    ↓
组件读取 ExperienceDefinition 的默认对象，等待资源准备好
    ↓
进度变为 Loaded → 广播当前体验
    ├─ GameMode 处理正在等待出生的玩家
    └─ PlayerState 取得该玩家的 PawnData
```

| 文件组 | 只记一件事 |
| --- | --- |
| [LyraWorldSettings](E:/ue5/game_design/code/Nexus/Source/LyraGame/GameModes/LyraWorldSettings.cpp) | 地图选哪套体验。没选时返回无效 ID |
| [LyraExperienceDefinition](E:/ue5/game_design/code/Nexus/Source/LyraGame/GameModes/LyraExperienceDefinition.h) | 体验里给 `DefaultPawnData` 选哪份角色数据 |
| [LyraGameState](E:/ue5/game_design/code/Nexus/Source/LyraGame/GameModes/LyraGameState.cpp) | 让这局的 GameState 拥有体验管理组件 |
| [LyraExperienceManagerComponent](E:/ue5/game_design/code/Nexus/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp) | 记住当前体验和加载进度。早到的回调先登记，晚到的直接执行 |
| [LyraGameMode](E:/ue5/game_design/code/Nexus/Source/LyraGame/GameModes/LyraGameMode.cpp) | 决定本局玩法、何时出生、选哪个类、如何把数据交给角色 |

**角色数据从哪里来？** 先找 PlayerState 已有的 PawnData。没有时，等体验就绪后读它的 DefaultPawnData，再考虑项目后备数据。取得有效 PawnClass 才用它选角色，否则走父类的默认角色选择。当前旧项目的后备数据留空，教学必须明确配上前面的数据。

**为什么要先创建、再交数据、最后完成生成？** `SpawnDefaultPawnAtTransform_Implementation` 延迟完成生成，拿到新角色后给它的 PawnExtension 调用 `SetPawnData`，再 `FinishSpawning`。这样初始化能读到本次选好的数据。只有把角色拖进关卡，看不到这次自动传值。

## 屏幕后面还有两组基础设施

- **初始化。** [LyraGameInstance.cpp](E:/ue5/game_design/code/Nexus/Source/LyraGame/System/LyraGameInstance.cpp) 向组件管理器注册 `Spawned → DataAvailable → DataInitialized → GameplayReady`。组件通过 `ContinueInitStateChain` 尝试前进，框架调用组件自己的 `CanChangeInitState`。条件没齐就停，数据变化时再检查。它和整局体验的 `Unloaded → Loading → Loaded` 分属两个对象。
- **资产。** [LyraAssetManager.cpp](E:/ue5/game_design/code/Nexus/Source/LyraGame/System/LyraAssetManager.cpp) 从引擎取得项目管理器。它要和配置中的管理器类型、扫描目录配套。体验蓝图文件存在和能通过 ID 找到它，是两件事。

## 构建部分集中查一次

| 旧文件 | 解决的问题 |
| --- | --- |
| `Source/LyraGame.Target.cs`、`LyraEditor.Target.cs` | 构建游戏或编辑器目标。两者共享版本设置，编辑器目标包含游戏与编辑器模块 |
| `Source/LyraGame/LyraGame.Build.cs` | 模块能引用哪些依赖。包含 GameplayTags、ModularGameplay、EnhancedInput 等 |
| `LyraGameModule.cpp` | `IMPLEMENT_PRIMARY_GAME_MODULE` 注册主游戏模块 |
| `Source/LyraEditor/LyraEditor.Build.cs`、`LyraEditor.cpp` | 编辑器模块依赖 UnrealEd 与游戏模块，用 `IMPLEMENT_MODULE` 注册 |

新工程建到这里，现场例子是「新建蓝图类 → 所有类」里找到刚写的原生父类。构建目标、模块加载、原生类注册共同支撑这个结果。不要让学生连续学四节只有空模块的课。
