# ModularCharacter.cpp · 角色何时接收插件扩展

[S01 操作首页](../../../../../00_从蓝图新建角色.md)

项目文件为 [Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp)。Lyra 对照路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp`。

## 它在角色中负责什么

组件初始化前登记角色，游戏开始时发送 GameActorReady，离场时撤销登记。

## 数据从哪里来

AddGameFrameworkComponentReceiver 接收当前角色。SendGameFrameworkComponentExtensionEvent 还接收事件名。EndPlay 将引擎传来的原因交还父类。

## 从这里接着看

GameActorReady 是扩展通知。角色输入可用要继续看英雄组件的 GameplayReady。

[ModularCharacter.h](../Public/ModularCharacter.h.md) · [LyraPawnExtensionComponent.cpp](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md) · [LyraHeroComponent.cpp](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

