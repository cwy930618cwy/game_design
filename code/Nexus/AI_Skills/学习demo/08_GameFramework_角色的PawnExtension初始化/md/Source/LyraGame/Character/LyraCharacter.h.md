# LyraCharacter.h · 谁拥有 PawnExtComponent

[打开示例代码](../../../../Source/LyraGame/Character/LyraCharacter.h) · [你的手写版第 40 行](../../../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h#L40) · [原版 Lyra 第 195 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L195)

`ALyraCharacter` 继承 `AModularCharacter`。它持有扩展组件指针。真正继承初始化接口的是 [ULyraPawnExtensionComponent](./LyraPawnExtensionComponent.h.md)。

| 声明 | 谁提供参数 | 做什么 |
|---|---|---|
| 构造函数 | UE 传入对象初始化器 | 创建当前角色自己的扩展组件，无返回值。 |
| `PossessedBy` | UE 传入刚接管角色的 `AController*` | 调父类后通知组件重查，无出参、无返回值。 |
| `PawnExtComponent` | [构造函数第 10 行](../../../../Source/LyraGame/Character/LyraCharacter.cpp#L10) 赋值 | 让角色随时找到自己的同一个组件。 |

`PossessedBy` 对照[原版声明第 156 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L156)。这是为了演示重试从原版补上的入口。

[回到入口和调用图](../../../00_从灯到角色_先看这里.md) · [跟角色 A 走一遍](../../../01_角色什么时候能进GameplayReady.md)
