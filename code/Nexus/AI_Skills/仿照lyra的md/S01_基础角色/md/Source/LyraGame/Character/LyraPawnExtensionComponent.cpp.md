# LyraPawnExtensionComponent.cpp · 角色扩展怎样等齐其他组件

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Character/LyraPawnExtensionComponent.cpp](../../../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)。Lyra 对照路径为 `Source/LyraGame/Character/LyraPawnExtensionComponent.cpp`。

## 它在角色中负责什么

注册时登记 PawnExtension，开局进入 Spawned。控制器、玩家状态或输入发生变化时继续检查。

## 数据从哪里来

获得 PawnData 和所需控制器后进入 DataAvailable。HaveAllFeaturesReachedInitState 的参数是角色及要等待的状态，所有参与者都到了才能继续。OnRep_PawnData 接收同步完成通知。

## 从这里接着看

英雄组件准备好数据后，扩展组件进入 DataInitialized，再通知英雄完成绑定。离场时注销功能。

[LyraGameInstance.cpp](../System/LyraGameInstance.cpp.md) · [LyraCharacter.cpp](LyraCharacter.cpp.md) · [LyraPawnExtensionComponent.h](LyraPawnExtensionComponent.h.md) · [LyraHeroComponent.cpp](LyraHeroComponent.cpp.md)

