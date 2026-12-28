# GameFeatureAction_AddInputContextMapping.h · 输入映射的三个设置

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/GameFeatures/GameFeatureAction_AddInputContextMapping.h](../../../../../../../Source/LyraGame/GameFeatures/GameFeatureAction_AddInputContextMapping.h)。Lyra 对照路径为 `Source/LyraGame/GameFeatures/GameFeatureAction_AddInputContextMapping.h`。

## 它在角色中负责什么

S01 只抽取 Lyra 该文件里的 FInputMappingContextAndPriority。后续 Game Feature 动作可复用同一结构。

## 数据从哪里来

InputMapping 指向映射资产。Priority 默认 0，数值越高优先级越高。bRegisterWithSettings 表示是否在玩家输入设置中登记。

## 从这里接着看

选择 B_Hero_Default 的 HeroComponent，展开 Default Input Mappings 查看每项。这里尚未加入完整的 Game Feature 动作类。

[LyraHeroComponent.h](../Character/LyraHeroComponent.h.md) · [LyraHeroComponent.cpp](../Character/LyraHeroComponent.cpp.md) · [B_Hero_Default.uasset](../../../Content/Characters/Heroes/B_Hero_Default.uasset.md)

