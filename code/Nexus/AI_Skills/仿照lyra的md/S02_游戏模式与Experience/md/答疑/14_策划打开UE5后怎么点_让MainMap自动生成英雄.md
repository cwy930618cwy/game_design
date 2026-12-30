# 我是策划，打开 UE5 以后，怎么给 MainMap 选开局英雄？

**今天的任务**　玩家进入 `MainMap`，从出生点自动生成 `B_SimpleHeroPawn`，按 W 能走。关卡里不用提前摆一个英雄。

项目里这套玩法已经做好了。我只需要在地图上选一次。**先跟我点完前 3 步，看到英雄就算完成。**

## 第 1 步　我先打开地图

1. 打开主工程 [Nexus.uproject](../../../../../Nexus.uproject)。手写练习目录里的 7 个文件先放一边。
2. 看编辑器左上方的关卡标签。如果已经写着 **MainMap**，直接去第 2 步。
3. 如果是别的地图，点左下角 **内容抽屉**，依次双击 **内容 → self → maps → MainMap**。

现在我眼前应该是关卡场景。先别把角色从内容抽屉拖进去。

## 第 2 步　我在这张地图上只选一格

1. 在关卡编辑器顶部点 **窗口 → 世界设置（World Settings）**。
2. 在刚打开的 **世界设置** 面板顶部搜索 `Experience`。注意看面板标题，别搜到旁边的「世界大纲」里。
3. 找到 **Default Gameplay Experience**。点这一行右侧的 **下拉箭头**，输入 `B_LyraDefaultExperience`，点选同名结果。

```text
世界设置
GameMode Override            [ None                    ▾ ]  保持原样
Default Gameplay Experience  [ B_LyraDefaultExperience ▾ ]  ← 点这格
```

搜索后只显示第二行也正常。清空搜索框就能再看到其他设置。

**这里搜不到 `B_SimpleHeroPawn` 很正常。** 这一格问的是「这张地图用哪套玩法？」我选 `B_LyraDefaultExperience`。这套玩法里面已经选好了英雄，下面带你点进去看。

## 第 3 步　我点运行，看出生的是谁

1. 点顶部 ▶ **运行** 旁边的下拉菜单。选择 **选定的视口（Selected Viewport）**，出生位置选 **默认玩家出生点（Default Player Start）**。
2. 点 ▶ **运行**，再点一下游戏画面，按住 **W**。英雄应该能向前走。
3. **先别停止。** 按 **Shift + F1** 放开鼠标，在右侧 **世界大纲（Outliner）** 搜 `B_SimpleHeroPawn`。找到这个名字开头的角色，就是这次生成的英雄。
4. 按 **Esc** 结束运行。刚才生成的那名英雄会从大纲里消失。

**我原来留着 None，怎么也能跑出同一个英雄？** 因为项目已经把 `B_LyraDefaultExperience` 设成了后备玩法。留空时游戏替你选它，刚才是你亲手选它。两次出生的英雄相同，正好符合预期。

如果是交付这张地图，确定要固定使用这套玩法，就回到关卡按 **Ctrl + S** 保存。如果只是跟着练习，记得把第 2 步那一格恢复到你打开时的值。原来是 `None` 就清空这一格。

---

## 我刚才只选了玩法，谁在里面选了英雄？

我会再开两个窗口，**只看，不改**。每打开一个窗口，就照着上一格读到的名字找。

### 第一个窗口　打开刚才选的玩法

1. 按 **Ctrl + 空格**，打开内容抽屉。进入 **内容 → System → Experiences**。
2. 双击 `B_LyraDefaultExperience`。在蓝图编辑器上方点 **类默认值（Class Defaults）**。如果打开后已经是默认值面板，直接看这页。
3. 在右侧 **详情** 搜 `Default Pawn Data`。

```text
B_LyraDefaultExperience
    Default Pawn Data    [ SimplePawnData ▾ ]
                            ↑ 记住这个名字，下一步打开它
```

我读到的是「这套玩法用 `SimplePawnData` 这份角色数据」。

### 第二个窗口　打开这份角色数据

1. 回到 `MainMap` 标签，打开内容抽屉，进入 **内容 → Characters → Heroes → SimplePawnData**。
2. 这里的文件夹和里面的资产同名。进入文件夹后，再双击里面的 `SimplePawnData` 资产。
3. 找到 **Pawn Class** 这一行。

```text
SimplePawnData
    Pawn Class      [ B_SimpleHeroPawn ▾ ]  ← 真正选英雄的地方
    Input Config    [ InputData_Hero   ▾ ]  ← 按键配置，今天不动
```

现在知道刚才大纲里的英雄从哪来了。想看英雄长什么样，回到上一级 **Heroes** 文件夹，双击 `B_SimpleHeroPawn`，点 **视口（Viewport）**。如果只看到默认值，先点 **打开完整蓝图编辑器**。

**以后只想给一张地图换玩法，我会回到第 2 步。** 直接改这里的 `Pawn Class` 会影响所有共用这份角色数据的玩法。

## 回头看手写的 7 个文件，哪些地方要我点？

```text
我在编辑器里能点到的                         手写课

MainMap → 世界设置
    Default Gameplay Experience             第 06 课  LyraWorldSettings
                ↓ 打开 B_LyraDefaultExperience
    Default Pawn Data                       第 04 课  LyraExperienceDefinition
                ↓ 打开 SimplePawnData
    Pawn Class → B_SimpleHeroPawn           S01 的角色数据

我点 ▶ 运行以后，程序自动做的

    LyraGameState                           第 14 课  创建下面的组件
                ↓
    LyraExperienceManagerComponent           第 07～13 课  加载体验，准备好后通知游戏模式
```

想在 UE 里确认 **GameState** 用的是谁，可以打开 **内容根目录 → B_LyraGameMode → 类默认值**，搜索 `Game State Class`，项目里用的是 `LyraGameState`。体验管理组件由它创建，**不用给英雄手动添加这个组件**。

[回到第 14 课](../从零开始/14_整局共用一个组件_LyraGameState.md) · [7 个文件怎么连起来](./14_GameModes手写目录_7个文件怎么连起来.md) · [进阶练习 · 只让这张地图的英雄跑得更快](./06_策划实操_只让MainMap里的英雄跑得更快.md)
