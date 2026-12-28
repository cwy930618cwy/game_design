# LyraHeroComponent.h · 玩家角色专属的组件

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Character/LyraHeroComponent.h](../../../../../../../Source/LyraGame/Character/LyraHeroComponent.h)。Lyra 对照路径为 `Source/LyraGame/Character/LyraHeroComponent.h`。

## 它在角色中负责什么

ULyraHeroComponent 由 B_Hero_Default 提供，通用角色不直接依赖玩家按键。

## 数据从哪里来

DefaultInputMappings 存按键映射。InitializePlayerInput 接收引擎输入组件。三个 Input 方法接收增强输入的 FInputActionValue，IsReadyToBindInputs 返回绑定状态。

## 从这里接着看

在英雄蓝图中选中 HeroComponent。新增子角色时不要再加第二个。

[GameFeatureAction_AddInputContextMapping.h](../GameFeatures/GameFeatureAction_AddInputContextMapping.h.md) · [LyraPawnExtensionComponent.cpp](LyraPawnExtensionComponent.cpp.md) · [LyraHeroComponent.cpp](LyraHeroComponent.cpp.md) · [B_Hero_Default.uasset](../../../Content/Characters/Heroes/B_Hero_Default.uasset.md)

