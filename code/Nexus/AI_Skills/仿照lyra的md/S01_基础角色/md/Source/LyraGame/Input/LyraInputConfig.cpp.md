# LyraInputConfig.cpp · 根据标签查输入动作

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Input/LyraInputConfig.cpp](../../../../../../../Source/LyraGame/Input/LyraInputConfig.cpp)。Lyra 对照路径为 `Source/LyraGame/Input/LyraInputConfig.cpp`。

## 它在角色中负责什么

英雄组件绑定输入时，按标签查表。鼠标和摇杆用不同的标签。

## 数据从哪里来

遍历 NativeInputActions，找到 InputTag 完全匹配且动作存在的第一项就返回。没有匹配时返回空。

## 从这里接着看

如果能转动视角却不能走，先检查 InputTag.Move 那一行是否引用 IA_Move。

[LyraInputConfig.h](LyraInputConfig.h.md) · [LyraInputComponent.h](LyraInputComponent.h.md) · [InputData_Hero.uasset](../../../Content/Input/InputData_Hero.uasset.md)

