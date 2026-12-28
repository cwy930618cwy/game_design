# LyraExperienceDefinition.h · 这局要启用谁？

[查看代码](../../../../Source/LyraGame/GameModes/LyraExperienceDefinition.h)。`GameFeaturesToEnable` 是字符串数组，里面只填插件名 `ShooterTests`。名字来自 `ShooterTests.uplugin`，模块名 `ShooterTestsRuntime` 用于编译。[游戏模式](LyraGameMode.cpp.md) 读取这个类的默认对象，交给管理组件。
