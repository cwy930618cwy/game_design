# Demo 04 · 从点运行到点停止，一张图看完 ShooterTests

**先读 01–04，再走绿色的 05。等你点了停止，才开始走橙色的 06–07。** 图里同名的 `.h` 声明类和方法，旁边的 `.cpp` 行号指向实现。

[打开高清总图](04_ShooterTests全流程总图.png)

![Demo 04 完整流程。插件先登记，UE 创建游戏状态和管理组件。游戏模式把玩法名单交给组件，组件请求激活或停用插件，UE 通知插件打印，退出时移除监听。](04_ShooterTests全流程总图.png)

## 只记住第 23 行

[LyraGameMode.cpp 第 23 行](../Source/LyraGame/GameModes/LyraGameMode.cpp#L23) 把两条线接在一起。

```cpp
// 左边是从 LyraGameState 找到的管理组件，括号里是玩法的默认配置。
ExperienceComponent->SetCurrentExperience(GetDefault<ULyraExperienceDefinition>());
```

- **谁来执行？** [LyraGameState](../Source/LyraGame/GameModes/LyraGameState.cpp#L8) 创建了管理组件。[LyraGameMode](../Source/LyraGame/GameModes/LyraGameMode.cpp#L20) 找到它，在这里叫它 `ExperienceComponent`。
- **给它什么？** [LyraExperienceDefinition](../Source/LyraGame/GameModes/LyraExperienceDefinition.h#L15) 里的默认名单 `GameFeaturesToEnable` 只有一项 `ShooterTests`。
- **下一步去哪？** 进入 [SetCurrentExperience](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L6)。传进来的配置在这里叫 `CurrentExperience`，第 12 行从它身上读出名单。

## 跟着图里的编号跳到源码

| 步骤 | 谁调用谁 | 这一步留下了什么 |
| --- | --- | --- |
| 01 登记 | UE 调用插件的 [Initialize](../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsSubsystem.cpp#L5)，插件调用 `AddObserver(this)` | UE 记住以后要通知的对象。 |
| 02 创建 | [游戏模式指定类型](../Source/LyraGame/GameModes/LyraGameMode.cpp#L10)，UE 在 [第 132 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L132) 调用 `SpawnActor` | `GameState` 指向本局的 `ALyraGameState`，它身上已经装好管理组件。 |
| 03 传配置 | UE 在 [第 143 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L143) 调用 [InitGameState](../Source/LyraGame/GameModes/LyraGameMode.cpp#L14)，随后执行上面的第 23 行 | 组件收到玩法的默认对象。 |
| 04 存地址 | [管理组件第 16–18 行](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L16) 查地址，再用 `AddUnique` 保存 | 同一个地址只存一次，关闭时还能用。 |
| 05 开启 | [管理组件请求激活](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L25) → [UE 通知监听者](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/GameFeatures/Source/GameFeatures/Private/GameFeaturesSubsystem.cpp#L3583) → [插件的 OnGameFeatureActivated](../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsSubsystem.cpp#L16) | 激活完成，地址匹配，打印「进入了」。 |
| 06 关闭 | 点停止 → [UE 调用组件的 EndPlay](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Actor.cpp#L3231) → [管理组件请求停用](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L37) → [UE 通知监听者](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/GameFeatures/Source/GameFeatures/Private/GameFeaturesSubsystem.cpp#L3599) → [插件的 OnGameFeatureDeactivating](../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsSubsystem.cpp#L25) | 开始停用，地址匹配，打印「取消了」。 |
| 07 清理 | UE 调用插件的 [Deinitialize](../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsSubsystem.cpp#L35)，插件调用 `RemoveObserver(this)` | 移除第 01 步登记的监听，打印已在上一步完成。 |

### 为什么图里查了两次插件地址？

第 01 步是**插件认出自己**。它保存 `ShooterTestsURL`，收到通知后才能判断这条消息跟自己有没有关系。

第 04 步是**管理组件找到要开关的插件**。它把名单里的名字逐个换成地址，存进 `GameFeaturePluginURLs`，开局和结束都用这份列表。

## 图最上面的三个文件只管准备工作

[插件描述](../Plugins/GameFeatures/ShooterTests/ShooterTests.uplugin) 指定初始状态为 `Registered`，这时插件已注册。[构建文件](../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/ShooterTestsRuntime.Build.cs) 引入模块依赖，[模块入口](../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsRuntimeModule.cpp) 注册运行时模块。两句打印都写在 [ShooterTestsSubsystem.cpp](../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsSubsystem.cpp) 里。

这张图对应 Demo 04 的单机 C++ 示例，直接读取默认配置。想看原版 Lyra 如何选择玩法资产，可以接着读[原版对照](01_Lyra原版是谁调用开关的.md)。
