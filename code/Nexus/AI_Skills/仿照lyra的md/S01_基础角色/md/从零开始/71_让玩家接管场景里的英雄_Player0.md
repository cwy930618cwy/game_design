# 第 71 课 · 怎么确定开局控制的是刚放下的英雄？

> **S02 更新**　本课演示 S01 的手动接管。主工程的 MainMap 已改成 S02 自动出生，平时无需设置 Player 0。要单独练习本课，建议使用自己的练习关卡。 [查看 S02](../../../S02_游戏模式与Experience/md/00_从体验到角色出生.md)

[上一课 · 70](./70_把两条配置接到角色_B_Hero_Default.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 72](./72_从开局到按W_S01完整调用图.md)

主工程的 [DefaultEngine.ini](../../../../../Config/DefaultEngine.ini#L12) 仍指定 `BP_ThirdPersonGameMode`。**直接点运行，能够移动并不能证明用上了自己写的 Hero。** 这节用场景里明确选中的实例接管玩家 0，不修改全局游戏模式。

## 1. 从父蓝图创建可以操作的角色

1. 打开完整项目。进入 **内容 → Characters → Heroes**，找到 `B_Hero_Default`。
2. 只想试现有英雄，可以直接把它拖进有地面的关卡。要做自己的角色，就右键它，选 **创建子蓝图类**，自己命名，再拖入这个子蓝图。二选一即可。
3. 在关卡里让胶囊底端靠近地面。为了便于识别，把角色放在离 `PlayerStart` 明显不同的位置，例如某一面墙旁。
4. 打开 **世界大纲（World Outliner）**，选中刚放下的那个角色实例。这里选的是关卡里的对象，先退出蓝图编辑器里的组件选择。

## 2. 把本机的第一个玩家交给它

在关卡的 **详情（Details）** 搜索 `Auto Possess Player`，将 **自动接收玩家控制** 对应的下拉值设为 **Player 0**。同一关卡只让一个实例使用玩家 0。名称相近的 `Auto Receive Input` 只牵涉接收输入，不能替代接管 Pawn。

```text
Player 0
   ↓ 接管场景里的英雄实例
ALyraCharacter::PossessedBy               通知控制器到达
   ⋮ 本地输入准备时
APawn::PawnClientRestart                 创建输入组件（如果尚未创建）
   ↓
ALyraCharacter::SetupPlayerInputComponent 通知输入组件到达
   ↓
PawnExtension 协调各功能继续检查
```

## 3. 想亲手操作时看这三件事

- 用 **运行（Play）** 进入游戏，点一下游戏画面。先确认视角跟随的是墙边那名英雄。若从原来的出生点出现，先检查是否选中了正确的实例和玩家编号。
- 按 W，再按 D。前者沿当前水平朝向移动，后者向右。移动鼠标，观察视角。按 Esc 退出。
- 子蓝图事件图表可以留空。按键绑定在[主工程的英雄组件](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L166)里，蓝图提供的是两组配置。

以上是可选的动手步骤，阅读这一课无需改动主地图。`MainMap` 是 Nexus 保留的关卡，原版没有同名关卡。这里借用现有游戏模式演示手动接管，完整 Lyra 按 Experience 选择默认 Pawn 的流程留到后续阶段。

**本课不以空格跳跃或蹲下为完成条件。** 当前三条绑定只覆盖移动和两种视角。虽然角色已有跳跃条件和蹲伏方法，英雄组件仍缺少触发这些行为的输入路径。

**对照源码**　[Nexus · LyraCharacter.cpp 第 64 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L64) · [Lyra 原版第 212 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L212) · [按文件查说明](../Source/LyraGame/Character/LyraCharacter.cpp.md)

---

[下一课 · 72　从开局到按下 W，哪些方法先后接手？](./72_从开局到按W_S01完整调用图.md)
