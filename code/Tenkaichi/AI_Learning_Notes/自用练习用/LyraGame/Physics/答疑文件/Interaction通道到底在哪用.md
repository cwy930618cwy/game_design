# `Lyra_TraceChannel_Interaction` 到底在哪用

> 疑问：`S06逐文件_01碰撞通道.md:112` 注册了这个通道，但感觉"没地方用"。
>
> **答案**：全权威源只用了**一处**——交互系统里"扫描身边可交互物"的球形检测。而且你的还原工程**还没复刻到那一步**，所以在你的 `Source` 里搜当然只有定义、没有使用。

---

## 唯一的使用点

`AbilityTask_GrantNearbyInteraction.cpp:59`（你之前问过 `OverlapMultiByChannel` 那段）：

```cpp
World->OverlapMultiByChannel(
    OUT OverlapResults,
    ActorOwner->GetActorLocation(),
    FQuat::Identity,
    Lyra_TraceChannel_Interaction,              // ← 就是它
    FCollisionShape::MakeSphere(InteractionScanRange),  // 画个球
    Params);
```

**干嘛的**：以玩家为中心画一个球，找出球里所有"可交互"的东西（门、箱子、拾取物），然后提前把交互需要的技能授予玩家。

---

## 全工程搜索结果（我查过）

**权威源 5.6** —— 只有 2 处出现：

| 位置 | 是什么 |
|---|---|
| `LyraCollisionChannels.h:12` | `#define` 定义（名字） |
| `AbilityTask_GrantNearbyInteraction.cpp:59` | **唯一真正使用的地方** |

**你的还原工程** —— 只有 1 处：

| 位置 | 是什么 |
|---|---|
| `LyraCollisionChannels.h:12` | `#define` 定义（名字） |

**没有使用点**——因为 `AbilityTask_GrantNearbyInteraction.cpp` 属于 S16 交互系统，还没复刻到你工程里。

---

## 为什么"通道定义了却没用"不奇怪

这正好说明 S06 的性质：**提前铺好管道，后面才接**。

```
S06：定义 Interaction 通道 + CollisionChannels.h
       ↓（隔了很多阶段）
S16：交互系统复刻时，才写那行 OverlapMultiByChannel 用它
```

Lyra 源码里也是这个结构——通道定义在 `Physics/`，使用者在 `Interaction/`，**跨模块、跨阶段**。你现在只看到定义，是因为还没走到使用它的阶段。

---

## 那个"可交互物"在哪配合它

光有通道不够，还得有东西"响应"这个通道。ini 里（`DefaultEngine.ini:209-210`）：

```ini
+Profiles=(Name="Interactable_OverlapDynamic",
    CustomResponses=((Channel="Lyra_TraceChannel_Interaction", Response=ECR_Overlap), ...))
+Profiles=(Name="Interactable_BlockDynamic",
    CustomResponses=((Channel="Lyra_TraceChannel_Interaction", Response=ECR_Overlap), ...))
```

**意思是**：可交互物把自己的碰撞档案设成这两个之一 → 对 `Interaction` 通道返回 `Overlap` → 玩家的球形扫描就能扫到它。

链路：

```
玩家画球（Interaction 通道）
  → 球碰到可交互物（它的 Profile 对 Interaction = Overlap）
  → OverlapResults 拿到它
  → AppendInteractableTargetsFromOverlapResults 挑出实现 IInteractableTarget 的
  → 问它"能提供什么交互" → 提前授予交互技能
```

---

## 一句话记住

> **`Interaction` 通道全 Lyra 只用一处：`AbilityTask_GrantNearbyInteraction.cpp:59` 的球形扫描，扫身边可交互物。** 你工程里搜不到使用点，是因为那是 S16 的内容，还没复刻到。

---

## 依据清单

- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Physics\LyraCollisionChannels.h:12` —— 定义（唯一）
- 同文件 `Interaction\Tasks\AbilityTask_GrantNearbyInteraction.cpp:49-94` —— 唯一使用点（画球找交互物）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Config\DefaultEngine.ini:209-210` —— 可交互物的 Profile 响应这个通道
- `e:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Physics\LyraCollisionChannels.h:12` —— 你的工程只有定义（S16 未复刻）

**相关**：`OverlapMultiByChannel是干嘛的_顺便讲这个文件.md`（那行代码和这个文件的完整讲解）
