# S02 · 第 01 课 · 做第二个练习角色和它的 PawnData

[S01 收尾 · 对比步行速度](../../从零重学Lyra_每步一个UE5案例/md/课堂记录/S01_从空白到角色移动/21_对比步行速度.md) · [学习路线](../../从零重学Lyra_每步一个UE5案例/md/05_每一步都有UE5案例.md) · [进度表](../../从零重学Lyra_每步一个UE5案例/md/07_上课模板与进度.md) · [课堂目录](../../从零重学Lyra_每步一个UE5案例/md/课堂记录/00_课堂目录.md)

**目标**　再做一个高个子练习角色和一份属于它的 PawnData，在蓝图预览里跟原来的角色一高一矮地并排比较，原来的角色和共同父类一点都不变。今天还不动 `L_Practice` 里的手摆角色，也不碰游戏模式。

**开始条件**　S01 已收尾：`Character_Default`、`B_SimpleHeroPawn`、`SimplePawnData` 都在，`L_Practice` 里 `PracticeHero` 仍手放并「自动控制玩家 → 玩家0」。`BodyMarker` 缩放为 `0.6, 0.6, 1.6`。本课不写新 C++，只建两份资产。

> 本课为**预写讲义**：下面的起始值是照现有资产只读核对的，预期画面按操作推演，尚未在编辑器实机演示。实际结果以你跟做时看到为准。

## 1　先记住两个名字

S01 只有一套候选身体。本课新建第二套，命名沿用 S01 的习惯，方便后面第 07 课在两份体验之间切换。这两个名字是本课新起的练习名，你可以改成自己好记的，但全季要一致。

| 用途 | S01 已有 | 本课新建 |
| --- | --- | --- |
| 角色子蓝图 | `B_SimpleHeroPawn`（矮） | `B_TallHeroPawn`（高） |
| PawnData 数据资产 | `SimplePawnData` | `TallPawnData` |

两者的共同父类都是 `Character_Default`，`Input Config` 都用 `InputData_Hero`。**不要去改 `Character_Default`**，改了会同时影响两个子蓝图。

## 2　建第二个角色子蓝图

1. 按 **Ctrl + 空格**打开内容浏览器，进入「内容 → Characters → Heroes」。右键 `Character_Default` → **创建子蓝图类（Create Child Blueprint Class）**，命名 `B_TallHeroPawn`。若生成在 `Characters` 根下，拖进 `Heroes` 文件夹并选「移动到这里（Move Here）」。已有同名就直接打开，别建第二份。
2. 双击 `B_TallHeroPawn` → 类设置 → 细节 → 父类，应是 `Character_Default`。左侧组件树应继承 `BodyMarker`、`Camera Component (CameraComponent)` 和 `PawnExtensionComponent`。资源路径是 `/Game/Characters/Heroes/B_TallHeroPawn`。
3. 在左侧「组件」点 **BodyMarker**。右侧「细节 → 变换 → 缩放」先解开比例锁，把 **Z** 从 `1.6` 改为 `2.4`，X、Y 仍为 `0.6`。点 **编译**，按 **Ctrl + S**。

对照一下（和 S01 第 11 课第 4 步同一个机制）：方块以胶囊中心为原点，`BodyMarker` 用 `/Engine/BasicShapes/Cube`，高 100 厘米。缩放 Z 为 `1.6` 时方块高 160 厘米，`2.4` 时高 240 厘米，差 80 厘米，预览里一眼能分出高矮。只改 Z 这一格，X/Y 和胶囊半高 90 都不动。

| 状态 | BodyMarker 缩放 Z | 方块高度 |
| --- | ---: | ---: |
| `B_SimpleHeroPawn`（原值，不动） | 1.6 | 160 厘米 |
| `B_TallHeroPawn`（本课练习值） | 2.4 | 240 厘米 |

**恢复方法**：若误把 `Character_Default` 或 `B_SimpleHeroPawn` 的缩放改了，点该格右侧的重置箭头恢复继承值，或填回 `1.6`，编译保存。

## 3　在蓝图预览里比一高一矮

依次双击打开三份蓝图，切到 **视口** 看白色方块（选中 `BodyMarker` 按 **F** 聚焦）：

- `B_SimpleHeroPawn`：矮，160 厘米。
- `Character_Default`：中间，160 厘米（和 `B_SimpleHeroPawn` 默认一样高）。
- `B_TallHeroPawn`：高，240 厘米。

这里只比较**蓝图预览**，不改关卡。想看两具身体并排，可分别打开两份子蓝图的视口对照记在心里，不必往 `L_Practice` 里摆第二个角色，免得两个手放实例抢玩家。

## 4　建第二份 PawnData

参照 S01 第 16 课的做法，建一份指向高个子的 PawnData：

1. 按 **Ctrl + 空格**，进入「内容 → Characters → Heroes」，新建文件夹 `TallPawnData`。在文件夹内右键空白处 → **其他 → 数据资产**，在类选择窗口搜 `Lyra`，选 `LyraPawnData`（可能显示 `Lyra Pawn Data`），资产命名 `TallPawnData`。
2. 双击 `TallPawnData`，在「细节」填两行：
   - **Pawn Class**（源码 `PawnClass`）选 `B_TallHeroPawn`。
   - **Input Config**（源码 `InputConfig`）选 `InputData_Hero`。
3. 按 **Ctrl + S** 保存。资源路径是 `/Game/Characters/Heroes/TallPawnData/TallPawnData`。
4. 回头打开 `SimplePawnData` 核对：**Pawn Class** 仍是 `B_SimpleHeroPawn`，**Input Config** 仍是 `InputData_Hero`，没被本课动过。

## 5　读代码：为什么改子蓝图不动父类，PawnData 又选了什么

本课没有新 C++，只追当前现象对应的两处声明：

1. **子蓝图各自持有相对缩放。** `BodyMarker` 的「相对缩放」对应 `USceneComponent::SetRelativeScale3D(FVector)`（UE 5.6 `Engine/Source/Runtime/Engine/Classes/Components/SceneComponent.h:455`；Lyra 的实际调用见 `Source/LyraGame/Weapons/LyraWeaponSpawner.cpp:100`）。这是组件自己的相对属性，子蓝图各自保存一份，所以在 `B_TallHeroPawn` 改 Z 不会回写 `Character_Default` 或兄弟蓝图 `B_SimpleHeroPawn`——这正是 S01 第 11 课第 4 步用过的机制。网格体那一格对应 `UStaticMeshComponent::StaticMesh`（`Engine/Source/Runtime/Engine/Classes/Components/StaticMeshComponent.h:128`）。
2. **PawnData 选的是「类」，不是「实例」。** `ULyraPawnData::PawnClass` 的类型是 `TSubclassOf<APawn>`：Lyra 在 `Source/LyraGame/Character/LyraPawnData.h:37`，Myra 简化版在 `Source/Myra/Character/LyraPawnData.h:15`；`InputConfig` 是 `TObjectPtr<ULyraInputConfig>`（Lyra `LyraPawnData.h:49`、Myra `LyraPawnData.h:18`）。所以 `TallPawnData` 里填 `B_TallHeroPawn` 只是登记「将来要用哪一类身体」，**此刻画面不会变**；要等 S02 后面第 03～06 课把 PawnData 交给自动出生流程，这个高个子才会真正从出生点出现。这也是本课只在蓝图预览里比高矮的原因。

**Myra 的简化**：Myra 的 `ULyraPawnData` 只保留 `PawnClass` 和 `InputConfig` 两项。Lyra 原版另有 `AbilitySets`、`TagRelationshipMapping`、`DefaultCameraMode`（Lyra `LyraPawnData.h:41, 45, 53`），本课不涉及，后面学技能与相机时再按需加回。字段说明见 [LyraPawnData.h 的工程说明](../../从零重学Lyra_每步一个UE5案例/md/Source/Myra/Character/LyraPawnData.h.md)。

## 6　保存与核对

- [ ] `B_TallHeroPawn` 父类是 `Character_Default`，`BodyMarker` 缩放 `0.6, 0.6, 2.4`，编译、保存。
- [ ] `Character_Default` 与 `B_SimpleHeroPawn` 的 `BodyMarker` 缩放仍是 `0.6, 0.6, 1.6`，没被误改。
- [ ] `TallPawnData` 的 Pawn Class 是 `B_TallHeroPawn`、Input Config 是 `InputData_Hero`；`SimplePawnData` 仍指向 `B_SimpleHeroPawn`。
- [ ] `L_Practice` 未改，`PracticeHero` 的「自动控制玩家」仍为「玩家0」，`Practice Pawn Data` 仍为 `SimplePawnData`，`PlayerStart` 保留。

若两份蓝图预览看起来一样高，先查是不是把 `2.4` 填到了 `Character_Default` 上（那样两份会一起变高），或 `B_TallHeroPawn` 的 `BodyMarker` 是否覆盖了该值；再查预览视口选中的是不是 `BodyMarker` 而不是整个角色。

**过关**　你能说清：高矮差别来自子蓝图 `BodyMarker` 的缩放 Z，两个 PawnData 各自登记了一具候选身体，而此刻它们都还没参与出生。下一课就把手摆角色撤掉，看谁来出生。
