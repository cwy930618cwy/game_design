# Source · 从屏幕上的现象找 Lyra 源码

[返回首页](../00_新项目先读我.md) · [插件](02_Plugins_先分清谁提供能力.md) · [配置](03_Config_什么时候填哪一项.md)

下面的链接指向本机 [Lyra 的 Source](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source)，游戏模块名为 `LyraGame`。对照 [Myra 的 Source](../../../Source/Myra) 时，先确认本课已有的类和组件。表中同名的 `.h` 和 `.cpp` 合起来看，前者声明能做什么，后者写具体怎么做。

## 最容易混淆的两件事

```text
先解决「我控制的是谁」
    本关采用的 GameMode → 本局 Experience → PawnData → PawnClass → 生成角色

再解决「我按 W，为什么它会动」
    W → 输入映射 → 移动动作 → 已绑定的 Input_Move → 给这个角色前进方向
```

能看见一个角色，只说明它被摆放或生成了。要能控制它，还要有控制器接管、输入映射生效、动作绑定到这个角色。

## 从 UE 中的一个操作找入口

| 看到的现象 | 在 Lyra 找哪里 | 这一处做什么 |
| --- | --- | --- |
| 创建蓝图时能搜到角色父类 | [LyraCharacter.h](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L98) | `ALyraCharacter` 继承 `AModularCharacter`，由 UE 反射系统识别 |
| 角色已经有移动、相机、扩展组件 | [LyraCharacter.cpp](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L30) | 父类本来会建移动组件，构造前替换其类型。相机和扩展组件由本类创建 |
| 查移动条件和相机视角 | [LyraCharacterMovementComponent.cpp](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacterMovementComponent.cpp#L42) 和 [LyraCameraComponent.cpp](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraComponent.cpp#L32) | `CanAttemptJump` 判断能否尝试跳跃。原版 `GetCameraView` 使用相机模式栈，Myra 第 10 课的[简化版](../../../Source/Myra/Camera/LyraCameraComponent.cpp)用角色视角和相对偏移计算镜头 |
| 在数据资产里选角色和输入配置 | [LyraPawnData.h](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnData.h#L37) | `PawnClass` 选类，`InputConfig` 选一份动作与标签对应表 |
| 给玩家角色添加 Hero | [LyraHeroComponent.cpp](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L225) | 本地玩家准备好后，加输入映射、绑动作、处理移动和视角。Myra 计划在第 18 课给子蓝图加 Hero |
| 按 W 前进 | [ULyraHeroComponent::Input_Move](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L374) 与 [LyraGameplayTags.cpp](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/LyraGameplayTags.cpp#L21) | `InputTag.Move` 找到动作，`BindNativeAction` 绑定回调，`Input_Move` 将向量 Y 用于前进、X 用于横移 |
| 新角色要等数据到齐才接输入 | [LyraPawnExtensionComponent.cpp](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L213) | 角色被接管、收到角色数据或输入组件到位时，重新检查初始化条件 |
| 角色和控制器是分开的 | [LyraPlayerState.h](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Player/LyraPlayerState.h#L66) | `ALyraPlayerController` 控制当前身体。`ALyraPlayerState` 保存该玩家的 PawnData，角色重新生成时能再用 |

**按键的两个时刻要分开。** 角色准备好时，Hero 用标签查到动作并绑定一次。玩家按住 W 时，增强输入触发已绑定的回调。无需每帧重新查标签。见[第 15 课的声明、实现和调用点](课堂记录/S01_从空白到角色移动/15_用标签找到输入动作.md#source)。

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
| [LyraWorldSettings](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraWorldSettings.cpp#L18) | 地图选哪套体验。没选时返回无效 ID |
| [LyraExperienceDefinition](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceDefinition.h#L43) | 体验里给 `DefaultPawnData` 选哪份角色数据 |
| [LyraGameState](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameState.cpp#L32) | 让这局的 GameState 拥有体验管理组件 |
| [LyraExperienceManagerComponent](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L56) | 记住当前体验和加载进度。早到的回调先登记，晚到的直接执行 |
| [LyraGameMode](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L297) | 决定本局玩法、何时出生、选哪个类、如何把数据交给角色 |

**角色数据从哪里来？** 先找 PlayerState 已有的 PawnData。没有时，等体验就绪后读它的 DefaultPawnData，再考虑项目后备数据。取得有效 PawnClass 才用它选角色，否则走父类的默认角色选择。具体见 [ALyraGameMode::GetPawnDataForController](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L45)。Myra 讲到体验时，要实际创建并选择自己的数据。

**为什么要先创建、再交数据、最后完成生成？** [ALyraGameMode::SpawnDefaultPawnAtTransform_Implementation](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L345) 延迟完成生成，拿到新角色后给它的 PawnExtension 调用 [SetPawnData](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L360)，再调用 [FinishSpawning](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L368)。这样初始化能读到本次选好的数据。只有把角色拖进关卡，看不到这次自动传值。

## 屏幕后面还有两组基础设施

- **初始化。** [LyraGameInstance.cpp](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraGameInstance.cpp#L97) 向组件管理器注册 `Spawned → DataAvailable → DataInitialized → GameplayReady`。[PawnExtension](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L221) 通过 `ContinueInitStateChain` 尝试前进，框架调用组件自己的 `CanChangeInitState`。条件没齐就停，数据变化时再检查。整局体验的加载步骤由体验管理组件单独维护。
- **资产。** [LyraAssetManager.cpp](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraAssetManager.cpp#L40) 从引擎取得项目管理器。它要和配置中的管理器类型、扫描目录配套。体验蓝图文件存在和能通过 ID 找到它，是两件事。

## 构建部分集中查一次

| Lyra 文件 | 解决的问题 |
| --- | --- |
| `Source/LyraGame.Target.cs`、`Source/LyraEditor.Target.cs` | 构建游戏或编辑器目标。两者共享版本设置，编辑器目标包含游戏与编辑器模块 |
| `Source/LyraGame/LyraGame.Build.cs` | 模块能引用哪些依赖。包含 GameplayTags、ModularGameplay、EnhancedInput 等 |
| `LyraGameModule.cpp` | `IMPLEMENT_PRIMARY_GAME_MODULE` 注册主游戏模块 |
| `Source/LyraEditor/LyraEditor.Build.cs`、`LyraEditor.cpp` | 编辑器模块依赖 UnrealEd 与游戏模块，用 `IMPLEMENT_MODULE` 注册 |

Myra 对应 `Source/Myra.Target.cs`、`Source/MyraEditor.Target.cs` 和 `Source/Myra/Myra.Build.cs`。现场例子是「新建蓝图类 → 所有类」里找到刚写的原生父类。构建目标、模块加载、原生类注册共同支撑这个结果。不要让学生连续学四节只有空模块的课。
