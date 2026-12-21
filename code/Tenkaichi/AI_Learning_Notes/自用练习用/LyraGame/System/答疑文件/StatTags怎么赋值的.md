# `StatTags` 怎么赋值的

> 承接 `PlayerState的StatTags在哪看.md`：那份讲"怎么看"，这份讲"值怎么进去的"。
> 一句话：**赋值 = 调 `AddStatTagStack(Tag, Count)` → 转给容器的 `AddStack()` → 已存在就累加、不存在就新建条目**。C++ 里 PlayerState 的 `AddStatTagStack` 只有定义没人调，**实际赋值靠蓝图/GameFeature**；物品那份靠 `InventoryFragment_SetStats` 从配置灌。

---

## 一、赋值的总入口（三层转发）

```
调用方（蓝图 / GameFeature / 配置 Fragment）
  → PlayerState.AddStatTagStack(Tag, Count)      [.cpp:272]  ← 对外入口
  → StatTags.AddStack(Tag, Count)                [GameplayTagStack.cpp:20]  ← 容器写入口
  → 改 Stacks 数组 + TagToCountMap
```

每一层都很薄：

### 第 1 层：PlayerState 的包装（`LyraPlayerState.cpp:272-275`）

```cpp
void ALyraPlayerState::AddStatTagStack(FGameplayTag Tag, int32 StackCount)
{
    StatTags.AddStack(Tag, StackCount);   // 直接转发，无额外逻辑
}
```

### 第 2 层：容器的 `AddStack`（`GameplayTagStack.cpp:20-46`）—— 真正干活的地方

```cpp
void FGameplayTagStackContainer::AddStack(FGameplayTag Tag, int32 StackCount)
{
    if (!Tag.IsValid())                                    // ① 标签无效 → 警告并退出
    {
        FFrame::KismetExecutionMessage(TEXT("An invalid tag was passed to AddStack"), Warning);
        return;
    }

    if (StackCount > 0)                                    // ② 层数必须 > 0，否则什么都不做
    {
        for (FGameplayTagStack& Stack : Stacks)            // ③ 先找这个标签是否已存在
        {
            if (Stack.Tag == Tag)
            {
                const int32 NewCount = Stack.StackCount + StackCount;   // 已存在 → 累加
                Stack.StackCount = NewCount;
                TagToCountMap[Tag] = NewCount;                          // 同步更新查询表
                MarkItemDirty(Stack);                                   // 标记"这条变了，要同步"
                return;
            }
        }

        // ④ 不存在 → 新建一个条目
        FGameplayTagStack& NewStack = Stacks.Emplace_GetRef(Tag, StackCount);
        MarkItemDirty(NewStack);
        TagToCountMap.Add(Tag, StackCount);
    }
}
```

**逐段拆解**：

| 段 | 代码 | 解释 |
|---|---|---|
| ① | `if (!Tag.IsValid())` | 传进来的标签必须是已注册的有效标签，否则打警告并拒绝写入 |
| ② | `if (StackCount > 0)` | **加的层数必须大于 0**；传 0 或负数直接忽略（减层数要走 `RemoveStack`） |
| ③ | for 循环找 `Stack.Tag == Tag` | 这个标签已经在数组里 → 层数累加，更新 `TagToCountMap`，`MarkItemDirty` 标记变化 |
| ④ | `Stacks.Emplace_GetRef(...)` | 数组里没有 → 新建一条 `FGameplayTagStack(Tag, Count)`，同样更新 map + 标记 |

**两个关键细节**：

1. **`TagToCountMap` 必须同步更新**（`:36,44`）——它是 `GetStackCount` 查数据的地方，忘了更新就会出现"数组里有但查不到"。
2. **`MarkItemDirty` 必须调**（`:37,43`）——这是 FastArray 增量复制的标记，不调客户端就收不到这次变化（值改了但不同步）。

---

## 二、谁调用了 `AddStatTagStack`（真正的赋值来源）

### 情况 A：PlayerState 的 StatTags —— C++ 里没有调用点，靠蓝图

全权威源 5.6 里搜 `AddStatTagStack`，`ALyraPlayerState::AddStatTagStack` **只有定义（`.h:112` 声明 + `.cpp:272` 实现），没有任何 C++ 调用点**。

但它标了 `UFUNCTION(BlueprintCallable)`（`.h:111`），所以答案是：**由蓝图或 GameFeature 插件调用**。谁想给玩家加层数（比如某个活动系统、某个 GameFeature Action），就在蓝图里拖 "Add Stat Tag Stack" 节点。

所以你在 C++ 里搜不到"谁给 PlayerState 加层数"——**这是设计如此，入口留给蓝图**。

### 情况 B：InventoryItemInstance 的 StatTags —— 靠配置 Fragment 灌初值

物品那份有明确的 C++ 赋值来源，`InventoryFragment_SetStats.cpp:10-14`：

```cpp
void UInventoryFragment_SetStats::OnAddItemInstance(ULyraInventoryItemInstance* Instance) const
{
    for (const auto& KVP : InitialItemStats)        // 遍历配置表里的初始属性
    {
        Instance->AddStatTagStack(KVP.Key, KVP.Value);   // 标签 → 层数，灌进去
    }
}
```

`InitialItemStats` 是物品 Definition 上配的 `TMap<FGameplayTag, int32>`——**物品一创建，就把配置里的初始属性（如弹药数）灌进 StatTags**。

这也是为什么之前讲 `AbilityCost_ItemTagStack` 能查到弹药数——值就是这里灌进去的。

### 情况 C：TeamInfoBase 的 TeamTags —— 靠 TeamSubsystem

队伍那份走 `ULyraTeamSubsystem::AddTeamTagStack`（`LyraTeamSubsystem.cpp:250-278`），内部有 `HasAuthority()` 检查（只能在服务器改），然后调 `TeamTags.AddStack(Tag, StackCount)`（`:263`）。调用方同样是蓝图（`BlueprintCallable`）。

---

## 三、三种"赋值"对比

| 容器持有者 | 谁赋值 | 值从哪来 |
|---|---|---|
| `PlayerState.StatTags` | 蓝图 / GameFeature（C++ 无调用点） | 游戏逻辑运行时决定 |
| `InventoryItemInstance.StatTags` | `InventoryFragment_SetStats.cpp:13` | 物品 Definition 的 `InitialItemStats` 配置 |
| `TeamInfoBase.TeamTags` | `TeamSubsystem::AddTeamTagStack`（蓝图调，服务器执行） | 游戏逻辑运行时决定 |

---

## 四、减值和清零（顺便说）

`RemoveStack`（`GameplayTagStack.cpp:48-81`）是反向操作：

```cpp
if (Stack.StackCount <= StackCount)   // 要减的 >= 现有的
{
    It.RemoveCurrent();                // 直接从数组删掉这条
    TagToCountMap.Remove(Tag);
    MarkArrayDirty();                  // 删条目用 MarkArrayDirty（不是 MarkItemDirty）
}
else                                   // 只减一部分
{
    const int32 NewCount = Stack.StackCount - StackCount;
    Stack.StackCount = NewCount;
    TagToCountMap[Tag] = NewCount;
    MarkItemDirty(Stack);              // 改数值用 MarkItemDirty
}
```

**两个标记的区别**（容易混）：

| 操作 | 标记 | 原因 |
|---|---|---|
| 改某条的值 | `MarkItemDirty(Stack)` | 数组结构没变，只是某条内容变了 |
| 删掉整条 | `MarkArrayDirty()` | 数组结构变了（少了一个元素），要通知客户端重建 |

---

## 五、赋值的完整闭环（以弹药为例）

```
物品 Definition 配置 InitialItemStats = { Ammo.InMagazine: 30 }
  → 物品创建时 InventoryFragment_SetStats::OnAddItemInstance
  → Instance.AddStatTagStack(Ammo.InMagazine, 30)
  → StatTags.AddStack → Stacks 里新建 { Tag=Ammo.InMagazine, StackCount=30 }
  → MarkItemDirty → 复制到客户端

开一枪 → AbilityCost_ItemTagStack::ApplyCost
  → ItemInstance.RemoveStatTagStack(Ammo.InMagazine, 1)
  → StatTags.RemoveStack → StackCount 变 29
  → MarkItemDirty → 复制到客户端

弹药打光 → StackCount 减到 0 → RemoveCurrent 删条目 → MarkArrayDirty
  → 下次 CheckCost 查 GetStatTagStackCount 返回 0 → 塞 Ability_ActivateFail_Cost → 提示"没子弹"
```

---

## 六、一句话记住

> `StatTags` 赋值 = **`AddStatTagStack(Tag, Count)` → `AddStack()`**：标签有效、层数 > 0，已存在就累加、不存在就新建；同时更新 `TagToCountMap` 并 `MarkItemDirty` 触发同步。
> **PlayerState 那份在 C++ 里没人调，靠蓝图/GameFeature 赋值**；物品那份靠 `InventoryFragment_SetStats` 从 Definition 配置灌初值；队伍那份靠 TeamSubsystem（服务器）。
> 减值时改数值用 `MarkItemDirty`、删条目用 `MarkArrayDirty`。

---

## 依据清单

- 权威源 5.6 `Player\LyraPlayerState.cpp:272-275` —— 包装函数（转发给 AddStack）
- 权威源 5.6 `System\GameplayTagStack.cpp:20-46` —— `AddStack()` 完整实现
- 权威源 5.6 `System\GameplayTagStack.cpp:48-81` —— `RemoveStack()` 实现
- 权威源 5.6 `Inventory\InventoryFragment_SetStats.cpp:10-14` —— 物品初值注入
- 权威源 5.6 `Teams\LyraTeamSubsystem.cpp:250-278` —— 队伍赋值（含 HasAuthority 检查）
- 权威源 5.6 `Player\LyraPlayerState.h:111-112` —— `UFUNCTION(BlueprintCallable)` 标记（说明靠蓝图调）
- 权威源 5.6 `AbilitySystem\Abilities\LyraAbilityCost_ItemTagStack.cpp:29,55` —— 消费方（查/扣）

**相关**：`GameplayTagStack哪里用到.md`（容器机制）、`PlayerState的StatTags在哪看.md`（怎么看）、`AbilityActivateFail_Cost哪里调用哪里监听.md`（弹药消耗的提示链路）
