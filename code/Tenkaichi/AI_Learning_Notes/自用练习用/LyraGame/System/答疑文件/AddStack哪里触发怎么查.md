# `AddStack` 哪里触发、怎么查

> 承接 `StatTags怎么赋值的.md`：那份讲"赋值机制"，这份专门回答两个问题——
> ① **C++ 层**：`AddStack` 被谁调用（已查清，3 处）② **蓝图层**：怎么查哪个蓝图调用了 `AddStatTagStack`（uasset 搜不动，用编辑器功能）。
> 一句话：**`AddStack` 只被 3 个"包装函数"调（PlayerState / ItemInstance / TeamSubsystem），而包装函数大部分由蓝图触发——查蓝图调用要用 Find in Blueprints。**

---

## 一、C++ 层：`AddStack` 的 3 个调用点（已查清）

全权威源 5.6 里搜 `.AddStack(`，只有 3 处：

| # | 调用点 | 代码 | 谁触发 |
|---|---|---|---|
| 1 | `LyraPlayerState.cpp:274` | `StatTags.AddStack(Tag, StackCount)` | `AddStatTagStack()` ← **蓝图** |
| 2 | `LyraInventoryItemInstance.cpp:41` | `StatTags.AddStack(Tag, StackCount)` | `AddStatTagStack()` ← C++ `InventoryFragment_SetStats` + 蓝图 |
| 3 | `LyraTeamSubsystem.cpp:263` | `TeamTags.AddStack(Tag, StackCount)` | `AddTeamTagStack()` ← **蓝图** |

### 调用点 1：PlayerState

```cpp
void ALyraPlayerState::AddStatTagStack(FGameplayTag Tag, int32 StackCount)
{
    StatTags.AddStack(Tag, StackCount);   // ← AddStack 调用点 1
}
```

**逐行解释**：`AddStatTagStack` 是 PlayerState 对外的"加层数"入口，函数体就一句——直接转给容器的 `AddStack`。C++ 里搜 `AddStatTagStack` **只有这个定义、没有调用者**，说明触发方在蓝图。

### 调用点 2：InventoryItemInstance

```cpp
void ULyraInventoryItemInstance::AddStatTagStack(FGameplayTag Tag, int32 StackCount)
{
    StatTags.AddStack(Tag, StackCount);   // ← AddStack 调用点 2
}
```

**逐行解释**：和上面一样是包装函数。但它的触发方有明确 C++ 来源——`InventoryFragment_SetStats.cpp:13`：

```cpp
for (const auto& KVP : InitialItemStats)
{
    Instance->AddStatTagStack(KVP.Key, KVP.Value);   // 物品创建时灌初值
}
```

**解释**：物品一创建，遍历 `InitialItemStats` 配置表（标签→层数），逐个调 `AddStatTagStack` 灌进去。这是 C++ 里唯一确定的赋值触发点。

### 调用点 3：TeamSubsystem

```cpp
void ULyraTeamSubsystem::AddTeamTagStack(int32 TeamId, FGameplayTag Tag, int32 StackCount)
{
    ...
    if (Entry->PublicInfo->HasAuthority())
    {
        Entry->PublicInfo->TeamTags.AddStack(Tag, StackCount);   // ← AddStack 调用点 3
    }
    ...
}
```

**逐行解释**：队伍加层数，先检查 `HasAuthority()`（只有服务器能改），通过后才调 `AddStack`。触发方同样是蓝图（函数标了 `BlueprintCallable`）。

---

## 二、触发链全景

```
【C++ 确定的触发】
物品 Definition 的 InitialItemStats 配置
  → InventoryFragment_SetStats::OnAddItemInstance
  → ItemInstance.AddStatTagStack
  → StatTags.AddStack                              (调用点 2)

【蓝图触发（C++ 搜不到）】
某蓝图调 "Add Stat Tag Stack" (PlayerState)
  → PlayerState.AddStatTagStack → StatTags.AddStack (调用点 1)

某蓝图调 "Add Team Tag Stack" (TeamSubsystem)
  → TeamSubsystem.AddTeamTagStack → TeamTags.AddStack (调用点 3)
```

**关键**：`AddStack` 本身（容器方法）只被 3 个包装函数调；真正"谁触发包装函数"分两类——
- 物品那份有 C++ 触发（`InventoryFragment_SetStats`）
- PlayerState 和 Team 那份**只能靠蓝图**，C++ 里搜不到调用者

---

## 三、怎么查蓝图里谁调用了（重点）

uasset 是二进制，文本搜索工具搜不动（之前试过 strings 扫 Content，慢且不可靠）。**用编辑器自带功能**：

### 方法①：Find in Blueprints（最直接）

1. 打开 **内容浏览器（Content Browser）**
2. 点顶部搜索框，在下拉里切到 **Find in Blueprints**（或搜索框右侧的下拉菜单选它）
3. 输入函数名：`AddStatTagStack`（或 `AddTeamTagStack`）
4. 结果会列出**所有引用了这个函数的蓝图**，以及具体在哪个图（Graph）的哪个节点

这是查"哪个蓝图用了某函数"的标准方法。**搜函数名，不要搜中文显示名**——蓝图节点显示的是 "Add Stat Tag Stack"，但底层函数名是 `AddStatTagStack`。

### 方法②：从 C++ 函数跳转反查

在 `LyraPlayerState.h:112` 的 `AddStatTagStack` 声明上：
- 右键 → **Find References**（只找 C++ 引用，你会发现是空的——正说明触发方在蓝图）
- 再用方法①查蓝图

### 方法③：Reference Viewer（查资产引用，不查函数调用）

注意区分：Reference Viewer 查的是**资产引用关系**（谁引用了这个资产），不是"谁调用了这个函数"。查函数调用还是得用方法①。

---

## 四、为什么 C++ 里搜不到 PlayerState 的调用者

`AddStatTagStack` 声明时带了 `UFUNCTION(BlueprintCallable)`（`LyraPlayerState.h:111`）：

```cpp
UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Teams)
UE_API void AddStatTagStack(FGameplayTag Tag, int32 StackCount);
```

这个标记的含义：**函数暴露给蓝图，蓝图节点可以直接调**。所以调用发生在蓝图的图表数据里（uasset），C++ 源码里自然搜不到。

**这是 Lyra 的设计惯例**：C++ 提供"能力"（包装函数），蓝图决定"什么时候用"。所以你查这类问题要有意识——**C++ 搜不到 ≠ 没用，很可能是在蓝图里用的**。

---

## 五、实操建议（按你的目标）

| 你想知道 | 用哪个方法 |
|---|---|
| AddStack 被哪些 C++ 函数调用 | 本文第一节，3 处，已列全 |
| 物品弹药初值从哪来 | `InventoryFragment_SetStats.cpp:13`，C++ 确定 |
| 哪个蓝图给玩家加层数 | **Find in Blueprints 搜 `AddStatTagStack`** |
| 哪个蓝图给队伍加层数 | **Find in Blueprints 搜 `AddTeamTagStack`** |
| 某个具体标签的层数是谁加的 | 先找到标签名，再在蓝图里搜 `AddStatTagStack` 看参数 |

---

## 六、一句话记住

> `AddStack` 的 C++ 调用点只有 3 个（PlayerState / ItemInstance / TeamSubsystem 的包装函数）。
> 触发方分两类：**物品初值有 C++ 来源**（`InventoryFragment_SetStats`），**PlayerState 和 Team 靠蓝图**（C++ 搜不到调用者）。
> 查蓝图调用用 **内容浏览器 → Find in Blueprints → 搜函数名 `AddStatTagStack`**，别搜中文节点名。

---

## 依据清单

- 权威源 5.6 `System\GameplayTagStack.cpp:20-46` —— `AddStack` 本体
- 权威源 5.6 `Player\LyraPlayerState.cpp:272-275` —— 调用点 1
- 权威源 5.6 `Inventory\LyraInventoryItemInstance.cpp:39-42` —— 调用点 2
- 权威源 5.6 `Teams\LyraTeamSubsystem.cpp:250-278` —— 调用点 3（`:263` 是 AddStack）
- 权威源 5.6 `Inventory\InventoryFragment_SetStats.cpp:10-14` —— 物品初值的 C++ 触发
- 权威源 5.6 `Player\LyraPlayerState.h:111-112`、`Teams\LyraTeamSubsystem.h:105-106` —— `BlueprintCallable` 标记（说明靠蓝图触发）

**相关**：`StatTags怎么赋值的.md`（赋值机制）、`怎么查谁配置了属性.md`（编辑器查法汇总）、`FindTagByString在哪用到.md`（同类"全项目只有几处调用"的查法）
