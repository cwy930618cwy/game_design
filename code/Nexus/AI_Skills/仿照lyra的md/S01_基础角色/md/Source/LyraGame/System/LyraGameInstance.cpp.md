# LyraGameInstance.cpp · 定义四个准备阶段

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/System/LyraGameInstance.cpp](../../../../../../../Source/LyraGame/System/LyraGameInstance.cpp)。Lyra 对照路径为 `Source/LyraGame/System/LyraGameInstance.cpp`。

## 它在角色中负责什么

角色和英雄要按同一个顺序推进，先在游戏实例的组件管理器中登记这个顺序。

## 数据从哪里来

RegisterInitState 的三个参数依次表示新状态、是否插到前面、相邻状态。这里传 false，依次排在前一个状态之后。

## 从这里接着看

按 Spawned、DataAvailable、DataInitialized、GameplayReady 阅读。这里只定义先后，各组件自行检查条件。

[LyraGameplayTags.cpp](../LyraGameplayTags.cpp.md) · [LyraPawnExtensionComponent.cpp](../Character/LyraPawnExtensionComponent.cpp.md) · [LyraHeroComponent.cpp](../Character/LyraHeroComponent.cpp.md)

