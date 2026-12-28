# InputData_Hero.uasset · 角色输入对照表

[S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 `Content/Input/InputData_Hero.uasset`。Lyra 对照路径为 `Content/Input/InputData_Hero.uasset`。

## 它在角色中负责什么

这份 ULyraInputConfig 数据资产将项目已有的增强输入动作连接到 Lyra 输入标签。

## 数据从哪里来

InputTag.Move 对应 IA_Move，InputTag.Look.Mouse 对应 IA_MouseLook，InputTag.Look.Stick 对应 IA_Look。按键和轴值修饰由 IMC 资产提供。

## 从这里接着看

想换按键，先看 IMC_Default。想换动作资产，检查这张表是否和映射中的动作一致。

[LyraInputConfig.h](../../Source/LyraGame/Input/LyraInputConfig.h.md) · [LyraInputConfig.cpp](../../Source/LyraGame/Input/LyraInputConfig.cpp.md) · [LyraHeroComponent.cpp](../../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

