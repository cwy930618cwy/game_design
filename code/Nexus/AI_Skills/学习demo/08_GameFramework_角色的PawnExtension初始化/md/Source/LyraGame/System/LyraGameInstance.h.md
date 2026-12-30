# LyraGameInstance.h · 谁在角色创建前登记顺序

[打开示例代码](../../../../Source/LyraGame/System/LyraGameInstance.h) · [你的手写版第 14 行](../../../../../../学习仿照lyra项目/Source/LyraGame/System/LyraGameInstance.h#L14) · [原版 Lyra 第 33 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraGameInstance.h#L33)

`ULyraGameInstance` 继承项目已有的 `UCommonGameInstance`。UE 初始化游戏实例时调用 `Init()`，无入参、无出参、无返回值。实现放在 [LyraGameInstance.cpp](./LyraGameInstance.cpp.md)。

[主工程的 DefaultEngine.ini 第 5 行](../../../../../../../Config/DefaultEngine.ini#L5) 把 `GameInstanceClass` 指向 `/Script/LyraGame.LyraGameInstance`。手写学习目录当前只保存了输入配置，查看游戏实例选择请看主工程配置。

打开[手写版的模块规则](../../../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L20)，其中 `CommonGame` 提供父类，`ModularGameplay` 提供管理器和初始化接口，`GameplayTags` 提供阶段标签，`ModularGameplayActors` 提供角色父类。

[回到入口和调用图](../../../00_从灯到角色_先看这里.md) · [跟角色 A 走一遍](../../../01_角色什么时候能进GameplayReady.md)
