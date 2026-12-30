# LyraInputConfig.h · 定义输入动作和标签的配对

[S01 操作首页](../../../00_从蓝图新建角色.md)

[第 27 课 · 按 W 移动时，IA_Move 和 InputTag.Move 怎么连起来？](../../../从零开始/27_按W移动时IA_Move和InputTag.Move怎么连起来_LyraInputConfig.h.md)

[编辑器实操 · 在 UE 里怎么配移动输入？从空白配置开始填一行](../../../答疑/27补充_在UE里一步步配置移动输入_LyraInputConfig.md)

[使用例子 · LyraInputConfig.h 怎么用？从角色配置找到 IA_Move](../../../答疑/27_LyraInputConfig怎么用_从角色配置找到IA_Move.md)

项目文件为 [Source/LyraGame/Input/LyraInputConfig.h](../../../../../../../Source/LyraGame/Input/LyraInputConfig.h)。Lyra 对照路径为 `Source/LyraGame/Input/LyraInputConfig.h`。

## 它在角色中负责什么

FLyraInputAction 表示一个动作与一个标签的对应关系。ULyraInputConfig 包含多行配对。

## 数据从哪里来

InputAction 是现有增强输入资产，InputTag 是动作含义。FindNativeInputActionForTag 输入一个标签，返回匹配的动作或空。

## 从这里接着看

打开 InputData_Hero 的 Native Input Actions，逐行对照标签与动作。

[LyraGameplayTags.h](../LyraGameplayTags.h.md) · [LyraInputConfig.cpp](LyraInputConfig.cpp.md) · [InputData_Hero.uasset](../../../Content/Input/InputData_Hero.uasset.md)

