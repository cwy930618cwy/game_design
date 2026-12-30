# S02 第 06 课 · 我是关卡策划，怎么只让 MainMap 里的英雄跑得更快？

[回到第 06 课](../从零开始/06_每张地图选什么_LyraWorldSettings.md) · [S02 目录](../00_从体验到角色出生.md)

> **今天接到的需求**
>
> 把 `MainMap` 当作竞速训练场。玩家进去以后，站立时按住 W，地面最高移动速度要达到 **900 厘米/秒**。模型、按键不变。其他地图继续用原来的英雄和速度。

## 先演一次我作为关卡策划会怎么操作

假设同事已经做好了一套叫 `B_RaceExperience` 的竞速玩法，我只做三件事。

1. 打开 `MainMap`，点顶部菜单 **窗口 → 世界设置（World Settings）**。
2. 在世界设置里搜 `Experience`，把 **Default Gameplay Experience** 从空改成 `B_RaceExperience`。
3. 保存地图，点运行。按住 W，确认出生的是竞速英雄。

```text
MainMap 的世界设置

GameMode Override             [ None              ▾ ]  保持原样
Default Gameplay Experience   [ B_RaceExperience  ▾ ]  我只改这一格
```

**你第 06 课写的 `DefaultGameplayExperience` 就是第二个格子。** 以后同事再做好一套玩法，我也在这里选。速度 900 填在英雄身上，地图只选用哪套玩法。

## 自己从头配一遍

现在回到你的项目。主工程里只有默认体验，直接搜 `B_RaceExperience` 还找不到。下面带 `Race` 的三个名字是这次练习要新建的示例名。**如果只想理解第 06 课，读完上面三步就可以了。** 想自己做出效果，就在完整的 [Nexus.uproject](../../../../../Nexus.uproject) 里按下面的顺序准备。

### 第一步　做一个跑得快的英雄

1. 按 **Ctrl + 空格** 打开内容浏览器，进入 **内容 → Characters → Heroes**。
2. 右键现有的 `B_SimpleHeroPawn`，选 **创建子蓝图类**，命名为 `B_RaceHero`。双击打开新蓝图。如果只看到默认值，点 **打开完整蓝图编辑器**。
3. 在左侧组件树点 **Character Movement（角色移动）**。在右侧详情里搜 `Max Walk Speed`，记下原值。
4. 把 **Max Walk Speed** 改为 `900`。名字里带 `Crouched` 的那一项管蹲下速度，保持原值。点 **编译 → 保存**。

```text
B_RaceHero → Character Movement
    Max Walk Speed           [ 900 ]  ← 数字填在这里
    Max Walk Speed Crouched  [ 原值 ]
```

我选子蓝图，是为了继承原有模型、相机和按键，只改速度。比如原值是 600，达到上限后，普通英雄每秒走 6 米，竞速英雄每秒走 9 米。刚起步还要加速，两个角色不会在按键瞬间就达到最高速度。

**此时点运行，MainMap 仍用原来的英雄。** 因为我刚做好一个新角色，还没让这张地图选到它。

### 第二步　告诉游戏“这次出生用哪个英雄”

1. 进入 **内容 → Characters → Heroes → SimplePawnData**。
2. 选中里面的 `SimplePawnData` 数据资产，按 **Ctrl + D** 复制一份，命名为 `RacePawnData`。
3. 双击打开 **新副本**。在 `Pawn Class` 下拉框里搜 `B_RaceHero` 并选中。另一行沿用原值。保存。

```text
RacePawnData
    Pawn Class     [ B_RaceHero     ▾ ]  ← 第一步做的英雄
    Input Config   [ InputData_Hero ▾ ]  ← 继续用原来的按键
```

为什么复制一份？如果直接改原来的 `SimplePawnData`，其他使用这份数据的玩法也会换英雄。需求只允许训练场变快。

### 第三步　做一套地图可以选择的玩法

1. 进入 **内容 → System → Experiences**。在这个目录里选中 `B_LyraDefaultExperience`。
2. 按 **Ctrl + D** 复制，命名为 `B_RaceExperience`。放在原目录，这个目录已经配好了[体验扫描规则](../../../../../Config/DefaultGame.ini#L6)。
3. 双击新蓝图，点上方 **类默认值（Class Defaults）**，搜索 `Default Pawn Data`，选第二步的 `RacePawnData`。点 **编译 → 保存**。

```text
B_RaceExperience → 类默认值
    Default Pawn Data   [ RacePawnData ▾ ]  ← 选第二步的数据资产
```

这里搜不到 `B_RaceHero` 很正常。这一格接收的是一份角色数据，英雄本身已经在那份数据里选好了。

### 第四步　回到地图，选刚做好的玩法

打开 **内容 → self → maps → MainMap**。执行开头那三步，在世界设置的 **Default Gameplay Experience** 里选 `B_RaceExperience`，保存地图。保留 `GameMode Override = None`。不用拖角色进关卡，也不用再指定 Player 0。

## 按运行后，游戏怎么找到 900？

**做配置时从下往上准备，游戏运行时从上往下读取。**

```text
                 原来的默认路线                 这次训练场的路线

地图选什么？      没单独指定玩法                  MainMap 选 B_RaceExperience
                       ↓                                  ↓
这局读哪套玩法？  B_LyraDefaultExperience         B_RaceExperience
                       ↓ Default Pawn Data                ↓ Default Pawn Data
用哪份角色数据？  SimplePawnData                  RacePawnData
                       ↓ Pawn Class                       ↓ Pawn Class
实际生成谁？      B_SimpleHeroPawn                B_RaceHero
                       ↓                                  ↓
站立移动上限？    保留原值                        900 厘米/秒
```

现在反过来想。**明天策划把训练场速度从 900 改成 800，我只打开 `B_RaceHero` 改一个数字。** 地图、玩法、角色数据全都继续用原来的选择。

## 我会怎样验收和恢复？

1. 在 `MainMap` 里点 **运行**。保持站立，在平地按住 W。打开 **世界大纲**，搜索 `B_RaceHero`，选中运行时生成的角色。在角色移动组件里看 `Max Walk Speed` 是否为 900。
2. 按 **Esc** 退出。回到世界设置，把 **Default Gameplay Experience** 清空为 `None`，保存后再运行。现在应该回到 `B_SimpleHeroPawn` 和它原来的速度。做完练习想恢复原项目，就把地图保留在这一步。
3. 如果角色还是原来的，先确认修改的是 **MainMap 的世界设置**。如果角色已经是 `B_RaceHero`，速度却不对，再去检查 **Character Movement**。这两处各管一件事。

### 第 04、05、06 课在刚才哪里用上了？

| 课程 | 作为策划，我实际做了什么 |
| --- | --- |
| [第 04 课 · ExperienceDefinition](../从零开始/04_配置放在哪_LyraExperienceDefinition.md) | 第三步，在竞速玩法里给 `Default Pawn Data` 选 `RacePawnData` |
| [第 05 课 · AssetManager](../从零开始/05_找资产的人_LyraAssetManager.md) | 把新玩法放在已扫描的目录。管理器负责找到它，这次无需改项目的后备角色配置 |
| [第 06 课 · WorldSettings](../从零开始/06_每张地图选什么_LyraWorldSettings.md) | 第四步，在 `MainMap` 的世界设置里选择 `B_RaceExperience` |

[再看原项目的配置关系图](./06_地图体验角色和输入_这些配置谁选谁.md) · [继续第 07 课](../从零开始/07_先定义就绪通知_FOnLyraExperienceLoaded.md)
