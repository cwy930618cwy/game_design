# LyraPawnExtensionComponent.h · 角色扩展组件的声明

[S01 操作首页](../../../00_从蓝图新建角色.md)

[第 32 课 · 角色把 SimplePawnData 存在哪儿？](../../../从零开始/32_角色把SimplePawnData存在哪儿_LyraPawnExtensionComponent.h.md)

[第 34 课 · 英雄组件怎么找到角色身上的扩展组件？](../../../从零开始/34_英雄组件怎么找到角色身上的扩展组件_FindPawnExtensionComponent.md)

[第 35 课 · 创建扩展组件时，谁调用构造函数？](../../../从零开始/35_创建扩展组件时谁调用构造函数_LyraPawnExtensionComponent.cpp.md)

[第 36 课 · 初始化系统怎么认出扩展组件？](../../../从零开始/36_初始化系统怎么认出扩展组件_GetFeatureName.md)

[答疑 · 为什么把 "PawnExtension" 写死？换个角色要改名吗？](../../../答疑/36_为什么把PawnExtension写死_角色不同要改名吗.md)

[第 37 课 · 谁调用 OnRegister？怎么登记 PawnExtension？](../../../从零开始/37_谁调用OnRegister_怎么登记PawnExtension.md)

[第 38 课 · BeginPlay 怎么让扩展组件进入 Spawned？](../../../从零开始/38_BeginPlay怎么让扩展组件进入Spawned.md)

[答疑 · BeginPlay 里的三个方法为什么分开写？能合成一个吗？](../../../答疑/38_BeginPlay里的三个方法为什么分开写_能合成一个吗.md)

[第 39 课 · 谁决定能不能进入 Spawned？](../../../从零开始/39_谁决定能不能进入Spawned_CanChangeInitState.md)

[答疑 · CanChangeInitState 返回 true 或 false 后，谁接着处理？](../../../答疑/39_CanChangeInitState返回true和false之后谁接着处理.md)

项目文件为 [Source/LyraGame/Character/LyraPawnExtensionComponent.h](../../../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h)。Lyra 对照路径为 `Source/LyraGame/Character/LyraPawnExtensionComponent.h`。

## 它在角色中负责什么

ULyraPawnExtensionComponent 负责协调组件初始化。它继承 UPawnComponent，并实现 IGameFrameworkInitStateInterface。

## 数据从哪里来

FindPawnExtensionComponent 传入 Actor，返回它的扩展组件。GetPawnData 按指定类型读取配置。SetPawnData 接收配置指针。CanChangeInitState 接收管理器、当前状态、目标状态并返回能否继续。

## 从这里接着看

同一个角色只需一个扩展组件。S01 允许蓝图默认值携带 PawnData，方便子类直接继承。

[LyraCharacter.h](LyraCharacter.h.md) · [LyraPawnData.h](LyraPawnData.h.md) · [LyraPawnExtensionComponent.cpp](LyraPawnExtensionComponent.cpp.md)

