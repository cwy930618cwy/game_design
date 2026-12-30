# LyraPawnExtensionComponent.cpp · 角色扩展怎样等齐其他组件

[S01 操作首页](../../../00_从蓝图新建角色.md)

[第 35 课 · 创建扩展组件时，谁调用构造函数？](../../../从零开始/35_创建扩展组件时谁调用构造函数_LyraPawnExtensionComponent.cpp.md)

[第 36 课 · 初始化系统怎么认出扩展组件？](../../../从零开始/36_初始化系统怎么认出扩展组件_GetFeatureName.md)

[答疑 · 为什么把 "PawnExtension" 写死？换个角色要改名吗？](../../../答疑/36_为什么把PawnExtension写死_角色不同要改名吗.md)

[第 37 课 · 谁调用 OnRegister？怎么登记 PawnExtension？](../../../从零开始/37_谁调用OnRegister_怎么登记PawnExtension.md)

[第 38 课 · BeginPlay 怎么让扩展组件进入 Spawned？](../../../从零开始/38_BeginPlay怎么让扩展组件进入Spawned.md)

[答疑 · BeginPlay 里的三个方法为什么分开写？能合成一个吗？](../../../答疑/38_BeginPlay里的三个方法为什么分开写_能合成一个吗.md)

[第 39 课 · 谁决定能不能进入 Spawned？](../../../从零开始/39_谁决定能不能进入Spawned_CanChangeInitState.md)

[答疑 · CanChangeInitState 返回 true 或 false 后，谁接着处理？](../../../答疑/39_CanChangeInitState返回true和false之后谁接着处理.md)

项目文件为 [Source/LyraGame/Character/LyraPawnExtensionComponent.cpp](../../../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)。Lyra 对照路径为 `Source/LyraGame/Character/LyraPawnExtensionComponent.cpp`。

## 它在角色中负责什么

注册时登记 PawnExtension，开局进入 Spawned。控制器、玩家状态或输入发生变化时继续检查。

## 数据从哪里来

获得 PawnData 和所需控制器后进入 DataAvailable。HaveAllFeaturesReachedInitState 的参数是角色及要等待的状态，所有参与者都到了才能继续。OnRep_PawnData 接收同步完成通知。

## 从这里接着看

英雄组件准备好数据后，扩展组件进入 DataInitialized，再通知英雄完成绑定。离场时注销功能。

[LyraGameInstance.cpp](../System/LyraGameInstance.cpp.md) · [LyraCharacter.cpp](LyraCharacter.cpp.md) · [LyraPawnExtensionComponent.h](LyraPawnExtensionComponent.h.md) · [LyraHeroComponent.cpp](LyraHeroComponent.cpp.md)

