# `OverlapMultiByChannel` 是干嘛的（顺便说这个文件干嘛）

> 疑问：`AbilityTask_GrantNearbyInteraction.cpp:58-60`
> ```cpp
> TArray<FOverlapResult> OverlapResults;
> World->OverlapMultiByChannel(OUT OverlapResults, ActorOwner->GetActorLocation(),
>     FQuat::Identity, Lyra_TraceChannel_Interaction,
>     FCollisionShape::MakeSphere(InteractionScanRange), Params);
> ```

---

## 那行代码就干一件事

**以角色为中心，画一个球，找出球里所有"可交互"的东西。**

大白话：**"我周围一圈有什么能按 E 的？"**——把答案塞进 `OverlapResults` 数组。

---

## 参数逐个说（就 6 个）

```cpp
World->OverlapMultiByChannel(
    OUT OverlapResults,                    // ① 结果存哪（输出参数）
    ActorOwner->GetActorLocation(),        // ② 球心 = 角色位置
    FQuat::Identity,                       // ③ 球的旋转（球不用转，填单位四元数）
    Lyra_TraceChannel_Interaction,         // ④ 只找"交互通道"上的东西（01 号文件定义的别名）
    FCollisionShape::MakeSphere(范围),      // ⑤ 形状 = 球，半径 = 扫描范围
    Params                                 // ⑥ 额外参数（忽略自己、统计标签等）
);
```

**为什么用球不用射线**：射线是"一条线戳一个点"，球是"一片区域全包住"。**交互要检测身边一圈的所有物体**，所以用球。

---

## 最简单的例子

```cpp
// 角色站在一个箱子和一把椅子旁边，按 E 交互
角色位置 (0,0,0)，扫描范围 100

调用 OverlapMultiByChannel(球心=角色, 半径=100, 通道=Interaction)

→ OverlapResults = [箱子, 椅子]   // 球里的可交互物全找到
→ 后面代码把它们变成"按 E 提示"
```

**没这行你得自己遍历全场景每个 Actor 算距离**——又慢又啰嗦。

---

## 顺便：这个文件（`AbilityTask_GrantNearbyInteraction`）是干嘛的

**一句话：定时扫描身边可交互物，把交互需要的技能提前授予角色。**

流程（整个文件就这条链）：

```
Activate()（31-37）
  └─ 设一个定时器，每 0.1 秒调一次 QueryInteractables
       ↓
QueryInteractables()（49-94）  ← 你圈的在这
  ├─ ① OverlapMultiByChannel：画球找交互物
  ├─ ② 从结果里挑出实现了 IInteractableTarget 的（64）
  ├─ ③ 问每个对象"你能提供什么交互"（GatherInteractionOptions，74）
  ├─ ④ 如果某个交互需要技能 → GiveAbility 授予角色（87）
  └─ 完事
OnDestroy()（39-47）→ 技能结束时清掉定时器
```

**为什么这么做**：玩家靠近一个门，门说"开门需要一个技能"——这个文件**提前把那个技能塞给玩家**，否则玩家按 E 时技能还没授予，交互就失败了。

---

## 这个文件教的知识点

| 知识点 | 在哪 |
|---|---|
| `OverlapMultiByChannel` 球形重叠检测 | 第 59 行（你圈的） |
| `FCollisionShape::MakeSphere` | 第 59 行——碰撞形状用球 |
| 定时器周期调用 | `Activate():36` 的 `SetTimer(... true)` 循环 |
| AbilityTask 生命周期 | `Activate` / `OnDestroy` |
| `GiveAbility` 授予技能 | 第 87 行 |

---

## 一句话记住

> **`OverlapMultiByChannel` = "以我为中心画个圈，圈里的可交互物全报上来"。** 这个文件靠它定时扫描，提前把交互要用的技能发给玩家。

---

## 依据清单

- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Interaction\Tasks\AbilityTask_GrantNearbyInteraction.cpp:31-94`（全文，疑问处 58-60）
- 同目录 `.h:14-37`（类结构、定时器、缓存）
- 01 号文件 `LyraCollisionChannels.h:12` —— `Lyra_TraceChannel_Interaction` 别名的定义
