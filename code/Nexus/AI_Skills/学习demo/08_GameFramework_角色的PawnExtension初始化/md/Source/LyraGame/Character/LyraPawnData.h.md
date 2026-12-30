# LyraPawnData.h · 第 88 行为什么会停住

[打开示例代码](../../../../Source/LyraGame/Character/LyraPawnData.h) · [你的手写版第 19 行](../../../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnData.h#L19) · [原版 Lyra 第 37 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnData.h#L37)

`ULyraPawnData` 是数据资产类型。`PawnClass` 从资产配置取得，表示要生成的 Pawn 类。这份示例只保留这个字段，去掉了无关的 `InputConfig`。本例里的角色由外部创建，扩展组件只检查有没有获得数据资产引用。

注意有两个位置。

1. [LyraPawnData.h 第 20 行](../../../../Source/LyraGame/Character/LyraPawnData.h#L20) 的 `PawnClass` 保存在数据资产里面。
2. [扩展组件头文件第 54 行](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h#L54) 的 `PawnData` 指向这份资产。角色默认值或关卡实例的详情面板提供它。

[第 88 行的 if](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L88) 检查的是第 2 项。可以在 Nexus 的 `B_Hero_Default` 上找到 `PawnExtensionComponent → Pawn Data`，对照现有的 [SimplePawnData 资产目录](../../../../../../../Content/Characters/Heroes/SimplePawnData/)。

[回到入口和调用图](../../../00_从灯到角色_先看这里.md) · [跟角色 A 走一遍](../../../01_角色什么时候能进GameplayReady.md)
