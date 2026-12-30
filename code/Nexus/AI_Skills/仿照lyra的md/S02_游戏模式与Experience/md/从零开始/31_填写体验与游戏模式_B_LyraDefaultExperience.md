# S02 第 31 课 · 怎样把默认体验、游戏模式和关卡接起来？

[上一课 · 30](./30_新角色与角色数据_B_SimpleHeroPawn.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 32](./32_一步步跟完一次开局_总复习.md)

**这一步**　打开主工程的两个蓝图和一张地图。目标是直接点运行，不需要控制台选玩法。

## 1. 找到体验蓝图

在 **内容 → System → Experiences** 双击 `B_LyraDefaultExperience`，点工具栏的 **类默认值**，搜索 `Default Pawn Data`。选中的对象是 `SimplePawnData`。

从零建时，右键内容空白处 → **蓝图类 → 所有类**，搜索 `LyraExperienceDefinition` 作为父类。名字必须和第 20 课的默认资产名匹配。这里创建的是蓝图类，第 10 课会取它的类默认对象。

## 2. 打开游戏模式蓝图

返回 **内容** 根目录，打开 `B_LyraGameMode`。从零建时它的父类选择 `LyraGameMode`。为便于对照，在类默认值中找到以下项。

| GameState Class | Player Controller Class | Player State Class | Default Pawn Class |
| --- | --- | --- | --- |
| LyraGameState | LyraPlayerController | LyraPlayerState | LyraCharacter |

为什么最后一格仍是 LyraCharacter？那是后备类。实际玩家优先使用 [SimplePawnData 的 Pawn Class](./30_新角色与角色数据_B_SimpleHeroPawn.md)。不用把简易英雄再写进模式蓝图的事件图表。

## 3. 核对两层模式选择

1. **编辑 → 项目设置 → 地图和模式**，默认游戏模式为 `B_LyraGameMode`。
2. 打开 **内容 → self → maps → MainMap**。在 **窗口 → 世界设置** 查 **GameMode Override**。这张地图让它用项目默认模式。如果仍然显示 `BP_ThirdPersonGameMode`，说明地图在覆盖项目值。
3. 世界大纲里找到 **PlayerStart**。把运行选项里的出生位置选为 **默认玩家出生点**，用 **运行** 而非 **模拟**。不用再把英雄拖入场景，也不需要给任何实例选 Player 0。
4. 有自己的 S01 练习场景时，先确认没有其他已摆放的角色自动占用玩家 0。可以只在该练习场景将实例的 **Auto Possess Player** 改回 **Disabled**。

## 4. 观察运行时才出现的对象

运行时看世界大纲，搜索 `B_SimpleHeroPawn`。这是本局在运行中生成的实例，停止后它会消失。点一下游戏画面，按 W 并移动鼠标。输入部分仍是 S01 的三个绑定。若出现原来的模板人物，优先检查本页第 3 步，再去看输入。

**按文件查说明**　[B_LyraDefaultExperience.uasset](../Content/System/Experiences/B_LyraDefaultExperience.uasset.md) · [B_LyraGameMode.uasset](../Content/B_LyraGameMode.uasset.md) · [MainMap.umap](../Content/self/maps/MainMap.umap.md)

---

[下一课 · 32　从点击运行到按 W，完整调用图和按现象排查](./32_一步步跟完一次开局_总复习.md)
