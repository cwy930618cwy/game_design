# LyraGameplayTags.cpp · 从变量名找到真实标签

[打开示例代码](../../../Source/LyraGame/LyraGameplayTags.cpp) · [你的手写版第 10 行](../../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.cpp#L10) · [原版 Lyra 第 27 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/LyraGameplayTags.cpp#L27)

以第一个定义为例。`UE_DEFINE_GAMEPLAY_TAG_COMMENT` 依次接收 C++ 变量名 `InitState_Spawned`、标签字符串 `InitState.Spawned` 和中文说明。宏在这里定义标签，无函数返回值。

游戏实例登记顺序时、组件发起切换时、规则判断目标时，引用的都是[头文件声明](./LyraGameplayTags.h.md)的同一个变量。

看这三处就够了。先打开[第 8 行](../../../Source/LyraGame/LyraGameplayTags.cpp#L8)，再打开[游戏实例第 21 行](../../../Source/LyraGame/System/LyraGameInstance.cpp#L21)，最后看[组件第 78 行](../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L78)。定义一个标签本身不会改变任何角色的阶段。

[回到入口和调用图](../../00_从灯到角色_先看这里.md) · [跟角色 A 走一遍](../../01_角色什么时候能进GameplayReady.md)
