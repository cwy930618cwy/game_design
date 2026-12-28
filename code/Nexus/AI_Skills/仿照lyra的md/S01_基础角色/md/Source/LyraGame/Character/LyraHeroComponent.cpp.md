# LyraHeroComponent.cpp · 一次移动怎样到达角色

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Character/LyraHeroComponent.cpp](../../../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp)。Lyra 对照路径为 `Source/LyraGame/Character/LyraHeroComponent.cpp`。

## 它在角色中负责什么

英雄组件等待玩家状态、控制器和本地输入组件。角色扩展完成数据初始化后，英雄读取 PawnData 并绑定输入。

## 数据从哪里来

Input_Move 读取二维值，X 为左右，Y 为前后。控制器偏航角决定平面方向，AddMovementInput 接收方向与力度。鼠标直接提供增量，摇杆按每秒角速度换算。

## 从这里接着看

沿 IMC_Default、IA_Move、InputTag.Move、Input_Move、AddMovementInput 阅读。S01 保留现有控制器的其他输入映射。

[LyraInputComponent.h](../Input/LyraInputComponent.h.md) · [GameFeatureAction_AddInputContextMapping.h](../GameFeatures/GameFeatureAction_AddInputContextMapping.h.md) · [LyraPawnExtensionComponent.cpp](LyraPawnExtensionComponent.cpp.md) · [LyraHeroComponent.h](LyraHeroComponent.h.md) · [InputData_Hero.uasset](../../../Content/Input/InputData_Hero.uasset.md)

