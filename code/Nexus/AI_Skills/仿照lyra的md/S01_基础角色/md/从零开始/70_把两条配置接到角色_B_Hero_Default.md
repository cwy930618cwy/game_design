# 第 70 课 · 在蓝图里，Pawn Data 和按键映射分别填在哪？

> **S02 更新**　下面描述的是 S01。当前主工程的 SimplePawnData 里 Pawn Class 已指向 B_SimpleHeroPawn，手动放置的 B_Hero_Default 仍可读取原有输入配置。 [查看 S02](../../../S02_游戏模式与Experience/md/00_从体验到角色出生.md)

[上一课 · 69](./69_在UE里找到三份输入动作_InputData_Hero.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 71](./71_让玩家接管场景里的英雄_Player0.md)

**在同一张蓝图里点两个不同的组件。** 如果在同一个详情面板里同时找 Pawn Data 和 Default Input Mappings，很容易以为自己少写了一个字段。

## 1. 找到角色和继承来的外观

1. 打开完整 Nexus 的内容浏览器，进入 **内容 → Characters → Heroes**，双击 `B_Hero_Default`。如果只显示数据默认值，点 **打开完整蓝图编辑器**。
2. 在 **类设置（Class Settings）** 查看父类 `Character_Default`。回到 **内容 → Characters**，打开这个父蓝图。它的原生父类是 `LyraCharacter`。
3. 在父蓝图组件树点 **Mesh**，详情里查看 `SKM_Quinn_Simple` 和 `ABP_Unarmed`。点 **CameraComponent**，搜索 `Use Pawn Control Rotation`。这些共用设置由子蓝图继承，见[外观层说明](../Content/Characters/Character_Default.uasset.md)。

## 2. 第一次单击，选 PawnExtensionComponent

回到 `B_Hero_Default`，在左侧组件树选 **PawnExtensionComponent**。在右侧详情的搜索框输入 `Pawn Data`，看到的资产应是 `SimplePawnData`。点字段旁的放大镜，在内容浏览器中打开它。

| SimplePawnData 里的字段 | 本项目的值 | 这一局怎么用 |
| --- | --- | --- |
| Pawn Class | `Character_Default` | 记录基础角色类型。手动拖进地图的实例由你选的蓝图决定 |
| Input Config | `InputData_Hero` | Hero 在[第 62 课](./62_从玩家找到输入配置_InitializePlayerInput.md)从这份数据读输入配置 |

**这里传的是整份 SimplePawnData。** 不要把 `IA_Move` 直接填进 Pawn Data。它在更里面的 `InputData_Hero` 里。

## 3. 第二次单击，选 Hero 组件

返回英雄蓝图，清空详情搜索框，选组件树中类型为 **Lyra Hero Component** 的组件，再搜 `Default Input Mappings`。展开数组。每一行就是[第 53 课](./53_一行映射存什么_FInputMappingContextAndPriority.md)定义的结构体。

| 这一行 | Input Mapping | Priority | Register With Settings |
| --- | --- | --- | --- |
| 默认移动和手柄 | `IMC_Default` | 0 | 新行默认勾选 |
| 鼠标视角 | `IMC_MouseLook` | 0 | 新行默认勾选 |

如果从 `Character_Default` 的空白子蓝图开始练，先点左上角 **添加组件**，搜索 **Lyra Hero**，只添加一次，再给数组加两行。若从 `B_Hero_Default` 创建子类，这个组件和数据都已继承，直接看现有值。只有自己新建并修改了练习蓝图才需要编译、保存它。

## 4. 用一张图记住两个选择位置

```text
B_Hero_Default（同一个蓝图）
├─ PawnExtensionComponent  ← C++ 构造函数创建
│  └─ Pawn Data = SimplePawnData
│     └─ Input Config = InputData_Hero
│        └─ InputTag.Move ↔ IA_Move
└─ LyraHeroComponent       ← 英雄蓝图添加
   └─ Default Input Mappings
      ├─ IMC_Default   → W 等按键产生 IA_Move
      └─ IMC_MouseLook → 鼠标产生 IA_MouseLook
```

[角色配置说明](../Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset.md) · [英雄蓝图说明](../Content/Characters/Heroes/B_Hero_Default.uasset.md)。当前 S01 把数据预设在英雄蓝图里。原版还有由游戏模式分配数据的路径，见[第 46 课](./46_谁给角色传入配置_SetPawnData.md)。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 138 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L138) · [Lyra 原版第 246 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L246) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 71　怎么确定开局控制的是刚放下的英雄？](./71_让玩家接管场景里的英雄_Player0.md)
