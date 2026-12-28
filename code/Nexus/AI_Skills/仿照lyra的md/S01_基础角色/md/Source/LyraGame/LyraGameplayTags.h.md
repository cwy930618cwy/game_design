# LyraGameplayTags.h · 声明角色和输入标签

[S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/LyraGameplayTags.h](../../../../../../Source/LyraGame/LyraGameplayTags.h)。Lyra 对照路径为 `Source/LyraGame/LyraGameplayTags.h`。

## 它在角色中负责什么

让角色、英雄和输入配置通过同一组名字交流。头文件只声明标签。

## 数据从哪里来

InitState 下的四个标签表示准备程度，InputTag 下的三个标签表示操作意图。UE_DECLARE_GAMEPLAY_TAG_EXTERN 声明可跨文件访问的变量。

## 从这里接着看

按 InputTag_Move 查找实现文件中的 InputTag.Move，再看输入配置如何引用它。

[LyraGameplayTags.cpp](LyraGameplayTags.cpp.md) · [LyraGameInstance.cpp](System/LyraGameInstance.cpp.md) · [InputData_Hero.uasset](../../Content/Input/InputData_Hero.uasset.md)

