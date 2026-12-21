# `GameplayTagStack.h` 哪里用到

> 这个文件定义了两个结构：`FGameplayTagStack`（单个标签+层数）和 `FGameplayTagStackContainer`（容器）。
> 一句话：**它是一个"标签→计数"的网络增量同步容器**，被用在 3 个地方存"带数量的标签"——玩家状态、物品实例、队伍信息。
> 之前讲过的 `AbilityCost_PlayerTagStack` / `ItemTagStack`（弹药/层数消耗），底层就是它。

---

## 一、文件本身是什么（快速过）

| 结构 | 作用 |
|---|---|
| `FGameplayTagStack`（`:23-56`） | 一条记录：`Tag`（标签）+ `StackCount`（层数），继承 `FFastArraySerializerItem` 才能进快速数组 |
| `FGameplayTagStackContainer`（`:61-111`） | 容器：内部 `TArray<FGameplayTagStack> Stacks`（被复制）+ `TMap<FGameplayTag,int32> TagToCountMap`（加速查询，不复制） |

核心 API（`Container`）：

| 函数 | 作用 |
|---|---|
| `AddStack(Tag, Count)` | 加层数（已存在就累加，不存在就新建） |
| `RemoveStack(Tag, Count)` | 减层数（减到 0 就删掉条目） |
| `GetStackCount(Tag)` | 查层数（查不到返回 0） |
| `ContainsTag(Tag)` | 有没有至少一层 |
| `NetDeltaSerialize`（`:99`） | 走 `FastArrayDeltaSerialize` 做**增量网络复制** |
| 三个回调 `PreReplicatedRemove` / `PostReplicatedAdd` / `PostReplicatedChange` | 客户端收到增量后，同步维护 `TagToCountMap` |

`TStructOpsTypeTraits` 特化（`:115-122`）打开 `WithNetDeltaSerializer = true`，否则引擎走全量序列化，FastArray 白写。

---

## 二、哪里用到（3 个持有者）

### ① `ALyraPlayerState` —— 玩家身上的"状态标签计数"

`LyraPlayerState.h:174-175`：

```cpp
UPROPERTY(Replicated)
FGameplayTagStackContainer StatTags;
```

对外包装了三个函数（`LyraPlayerState.cpp:272-284`）：

```cpp
void ALyraPlayerState::AddStatTagStack(FGameplayTag Tag, int32 StackCount)    { StatTags.AddStack(Tag, StackCount); }
void ALyraPlayerState::RemoveStatTagStack(FGameplayTag Tag, int32 StackCount) { StatTags.RemoveStack(Tag, StackCount); }
int32 ALyraPlayerState::GetStatTagStackCount(FGameplayTag Tag) const           { return StatTags.GetStackCount(Tag); }
```

**用途**：玩家身上的"带数量的状态"。比如某种 token、货币、可消耗次数。

消费方之前讲过：`AbilityCost_PlayerTagStack.cpp:27,46` 用 `GetStatTagStackCount` / `RemoveStatTagStack` 检查并扣除玩家层数——**这就是"技能消耗玩家层数"的底层**。

### ② `ULyraInventoryItemInstance` —— 物品实例上的"属性标签计数"

`LyraInventoryItemInstance.h:73-74`：

```cpp
UPROPERTY(Replicated)
FGameplayTagStackContainer StatTags;
```

同样包装了 `AddStatTagStack` / `RemoveStatTagStack` / `GetStatTagStackCount`（`.cpp:39-51`）。

**用途**：每个物品实例自己的属性——比如弹匣里的子弹数（`Ammo.InMagazine` 标签的层数）。

初始化来源：`InventoryFragment_SetStats.cpp:11-14` 从物品的初始属性配置里 `AddStatTagStack` 灌进去。

消费方：`AbilityCost_ItemTagStack.cpp:29,55` 用 `GetStatTagStackCount(Tag)` 检查弹药够不够、`RemoveStatTagStack` 扣弹药——**这就是之前讲的"枪没子弹了"提示的底层数据**。

### ③ `ALyraTeamInfoBase` —— 队伍的"标签计数"

`LyraTeamInfoBase.h:45-46`：

```cpp
UPROPERTY(Replicated)
FGameplayTagStackContainer TeamTags;
```

对外通过 `ULyraTeamSubsystem` 的 `AddTeamTagStack` / `RemoveTeamTagStack` / `GetTeamTagStackCount` / `TeamHasTag`（`LyraTeamSubsystem.h:104-118`）。

实现（`LyraTeamSubsystem.cpp:250-330`）：

```cpp
Entry->PublicInfo->TeamTags.AddStack(Tag, StackCount);     // :263
Entry->PublicInfo->TeamTags.RemoveStack(Tag, StackCount);  // :294
const int32 PublicStackCount = Entry->PublicInfo->TeamTags.GetStackCount(Tag);  // :316
```

**用途**：队伍级别的共享计数，比如团队积分、buff 层数。注意加了 `HasAuthority()` 检查（`:261,292`）——**只能在服务器改**。

---

## 三、完整使用版图

```
FGameplayTagStackContainer
  ├─ PlayerState.StatTags          → 玩家状态层数（AbilityCost_PlayerTagStack 消费）
  ├─ InventoryItemInstance.StatTags → 物品属性层数/弹药（AbilityCost_ItemTagStack 消费）
  └─ TeamInfoBase.TeamTags          → 队伍共享计数（TeamSubsystem 管理）
```

**为什么这三处都用它**：它们都需要"标签 + 数量"，而且**要在网络上同步**（`UPROPERTY(Replicated)`）。普通 `FGameplayTagContainer` 只有标签有无、没有数量；普通 `TMap` 又不能增量复制。这个容器正好补上这个空缺。

---

## 四、为什么用 FastArray（增量复制的价值）

假设玩家有 30 种标签层数，客户端只需要改其中 1 个：

- **普通 Replicated TArray**：整个数组全部重发（30 条）
- **FastArray**：只发变化的那 1 条（`MarkItemDirty` / `MarkArrayDirty` 标记）

所以 `AddStack` / `RemoveStack` 里调 `MarkItemDirty(Stack)`（`:37,43,75`）或 `MarkArrayDirty()`（`:68`）非常关键——**不调就不同步**。

客户端收到增量后，三个回调负责把变化写回 `TagToCountMap`（`:83-108`），保证 `GetStackCount` 查到的始终是最新值。这个 map 是**非 UPROPERTY、不复制**的（`.h:109-110`），纯本地加速查询。

---

## 五、一句话记住

> `FGameplayTagStackContainer` = **可网络同步的"标签→层数"容器**。
> 用在 3 处：PlayerState（玩家状态层数）、InventoryItemInstance（物品属性/弹药）、TeamInfoBase（队伍计数）。
> 之前讲的两个 AbilityCost（扣玩家层数 / 扣弹药）底层就是它。用 FastArray 做增量复制，改一条只发一条。

---

## 依据清单

- 还原工程 `System\GameplayTagStack.h:1-122` —— 两个结构定义 + API + FastArray 特化
- 权威源 5.6 `System\GameplayTagStack.cpp:20-108` —— `AddStack` / `RemoveStack` / 三个复制回调
- 权威源 5.6 `Player\LyraPlayerState.h:174-175` + `.cpp:272-284` —— 持有者① + 包装函数
- 权威源 5.6 `Inventory\LyraInventoryItemInstance.h:73-74` + `.cpp:39-51` —— 持有者② + 包装函数
- 权威源 5.6 `Teams\LyraTeamInfoBase.h:45-46` —— 持有者③
- 权威源 5.6 `Teams\LyraTeamSubsystem.cpp:250-330` —— 队伍标签的增删改查
- 权威源 5.6 `Inventory\InventoryFragment_SetStats.cpp:11-14` —— 物品初始属性注入
- 权威源 5.6 `AbilitySystem\Abilities\LyraAbilityCost_PlayerTagStack.cpp:27,46` 和 `..._ItemTagStack.cpp:29,55` —— 两个消费方

**相关**：`AbilityActivateFail_Cost哪里调用哪里监听.md`（两个 Cost 子类的消耗逻辑）、`怎么查谁配置了属性.md`（怎么找这些容器在哪配）
