# LyraExperienceManagerComponent.h · 为什么要存地址？

[查看声明](../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h)。`SetCurrentExperience` 接收本局玩法配置指针，`EndPlay` 接收 UE 提供的结束原因。两个方法没有返回值。成员数组 `GameFeaturePluginURLs` 把开局查到的地址留到结束时使用。[看实现](LyraExperienceManagerComponent.cpp.md)。
