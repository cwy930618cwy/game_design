# ShooterTests.uplugin · 为什么不需要蓝图？

[插件描述文件](../../../../Plugins/GameFeatures/ShooterTests/ShooterTests.uplugin) 决定 UE 怎样发现和加载这个插件。

- `CanContainContent = false` 表明它只含代码。UE 5.6 [注册插件时](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/GameFeatures/Source/GameFeatures/Private/GameFeaturePluginStateMachine.cpp#L3218) 会创建临时的 `GameFeatureData`，不用手建资产。
- `EnabledByDefault = true` 让教学工程默认把插件纳入构建。`ExplicitlyLoaded = true` 让 Game Features 管理加载时机。
- `BuiltInInitialFeatureState = Registered` 让插件先注册，开局才由 [LyraExperienceManagerComponent](../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md) 请求激活。

沿用 Lyra 的 `Plugins/GameFeatures/ShooterTests` 路径和模块名，内容是独立教学例子。请放进 Nexus，避免覆盖原版 Lyra 的同名插件。
