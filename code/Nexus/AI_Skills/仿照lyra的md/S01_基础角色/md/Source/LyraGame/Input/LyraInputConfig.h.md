# LyraInputConfig.h · 定义输入动作和标签的配对

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Input/LyraInputConfig.h](../../../../../../../Source/LyraGame/Input/LyraInputConfig.h)。Lyra 对照路径为 `Source/LyraGame/Input/LyraInputConfig.h`。

## 它在角色中负责什么

FLyraInputAction 表示一个动作与一个标签的对应关系。ULyraInputConfig 包含多行配对。

## 数据从哪里来

InputAction 是现有增强输入资产，InputTag 是动作含义。FindNativeInputActionForTag 输入一个标签，返回匹配的动作或空。

## 从这里接着看

打开 InputData_Hero 的 Native Input Actions，逐行对照标签与动作。

[LyraGameplayTags.h](../LyraGameplayTags.h.md) · [LyraInputConfig.cpp](LyraInputConfig.cpp.md) · [InputData_Hero.uasset](../../../Content/Input/InputData_Hero.uasset.md)

