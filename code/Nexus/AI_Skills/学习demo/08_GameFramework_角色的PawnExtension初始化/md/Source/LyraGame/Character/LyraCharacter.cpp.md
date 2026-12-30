# LyraCharacter.cpp · 角色什么时候告诉组件再试一次

[打开示例代码](../../../../Source/LyraGame/Character/LyraCharacter.cpp) · [你的手写版第 82 行](../../../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L82) · [原版 Lyra 第 64 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L64)

[第 10 行](../../../../Source/LyraGame/Character/LyraCharacter.cpp#L10) 对应你手写的组件创建。`CreateDefaultSubobject` 接收子对象名 `PawnExtensionComponent`，返回一个 `ULyraPawnExtensionComponent*`。每个角色各有一个实例。为集中看初始化，构造函数向父类传递原始初始化器，省略了手写版里指定移动组件类型、相机和碰撞的代码。

[第 14～20 行](../../../../Source/LyraGame/Character/LyraCharacter.cpp#L14) 来自[原版 Lyra 接管流程](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L212)。先让 `Super::PossessedBy(NewController)` 完成接管，再调用 [HandleControllerChanged](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L134)。后者无需传入控制器，扩展组件能通过自己所属的 Pawn 查询它。

如果控制器在开局前就位，开局时一次检查就能读到它。若接管晚于开局，接管回调就能唤起第二次检查。这里不需要写 Tick 或预估等待秒数。

[回到入口和调用图](../../../00_从灯到角色_先看这里.md) · [跟角色 A 走一遍](../../../01_角色什么时候能进GameplayReady.md)
