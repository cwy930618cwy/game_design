# LyraGameplayTags.cpp · 登记原生标签

[S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/LyraGameplayTags.cpp](../../../../../../Source/LyraGame/LyraGameplayTags.cpp)。Lyra 对照路径为 `Source/LyraGame/LyraGameplayTags.cpp`。

## 它在角色中负责什么

LyraGame 加载时把标签字符串登记到 UE 的标签管理器。

## 数据从哪里来

UE_DEFINE_GAMEPLAY_TAG_COMMENT 依次接收 C++ 变量名、标签路径和中文说明，输入数据使用同一条路径。

## 从这里接着看

在项目设置的 Gameplay Tags 中搜索 InputTag.Look，能看到鼠标和摇杆两项。

[LyraGameplayTags.h](LyraGameplayTags.h.md) · [LyraGameInstance.cpp](System/LyraGameInstance.cpp.md) · [LyraInputConfig.cpp](Input/LyraInputConfig.cpp.md)

