# `PlayerState.StatTags` 在哪看

> 承接 `GameplayTagStack哪里用到.md` 的① `ALyraPlayerState`。
> 用户问题：这个 `StatTags` 容器在**哪里能看到里面的数据**？
> 先说结论：**它本身是 private + 只有 `Replicated`，蓝图里拿不到整个容器**；但有三条路可以看——蓝图函数查单个标签、PIE 运行时 Details 面板、C++ 调试字符串。

---

## 一、先看声明，就知道"直接看"为什么不行

`LyraPlayerState.h:149,174-175`：

```cpp
private:                                    // ← ① private 区
    ...
    UPROPERTY(Replicated)                   // ← ② 只有 Replicated，没有 BlueprintReadOnly / VisibleAnywhere
    FGameplayTagStackContainer StatTags;
```

**两个限制**：

| 限制 | 后果 |
|---|---|
| `private:` | C++ 里只有 PlayerState 自己（和友元）能直接访问 `StatTags` 成员，外部类不能 `PS->StatTags` |
| 没有 `BlueprintReadOnly` | **蓝图里没有 `StatTags` 这个变量**，拖不出 "Get StatTags" 节点 |

所以想"直接把整个容器读出来"是做不到的——Lyra 故意只暴露查询函数。

---

## 二、看的方法①：蓝图里用 `GetStatTagStackCount` / `HasStatTag`（最常用）

Lyra 在 `LyraPlayerState.h:110-124` 暴露了 4 个 `BlueprintCallable` 包装函数：

```cpp
// 加一层（Category=Teams，BlueprintAuthorityOnly 只能在服务器调）
UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Teams)
void AddStatTagStack(FGameplayTag Tag, int32 StackCount);

// 减一层
UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Teams)
void RemoveStatTagStack(FGameplayTag Tag, int32 StackCount);

// 查某个标签有几层（★ 这个就是"看"）
UFUNCTION(BlueprintCallable, Category=Teams)
int32 GetStatTagStackCount(FGameplayTag Tag) const;

// 有没有至少一层
UFUNCTION(BlueprintCallable, Category=Teams)
bool HasStatTag(FGameplayTag Tag) const;
```

**逐行解释**：

| 函数 | 谁能调 | 用途 |
|---|---|---|
| `AddStatTagStack` / `RemoveStatTagStack` | 仅服务器（`BlueprintAuthorityOnly`） | 改数据 |
| `GetStatTagStackCount` | 客户端也能调 | **查某个标签的层数**——这就是蓝图里"看" StatTags 的方式 |
| `HasStatTag` | 客户端也能调 | 判断有没有这个标签 |

实现（`LyraPlayerState.cpp:272-290`）：

```cpp
int32 ALyraPlayerState::GetStatTagStackCount(FGameplayTag Tag) const
{
    return StatTags.GetStackCount(Tag);   // 转发给容器的 GetStackCount
}
```

**局限**：只能"按标签查"，不能"列出容器里所有标签"。你得先知道要查哪个标签（比如 `Status.Death`），才能查它的层数。

---

## 三、看的方法②：PIE 运行时在 Details 面板看

因为 `StatTags` 有 `UPROPERTY(Replicated)`，反射系统认得它——**PIE 运行时可以选中 PlayerState 对象，在 Details 面板里展开看**。

操作步骤：

1. 运行 PIE
2. 打开 **Window → Developer Tools → World Outliner**（或大纲视图）
3. 找到运行中的 `ALyraPlayerState` 实例（名字类似 `LyraPlayerState_0`）
4. 选中它 → Details 面板
5. 展开 `StatTags` → 里面是 `Stacks` 数组，每一项有两个字段：
   - `Tag`（标签，如 `Status.Death`）
   - `StackCount`（层数）

**依据**：`.h:174-175` 的 `UPROPERTY(Replicated)` 让属性进反射；`GameplayTagStack.h:50-55` 的 `Tag` / `StackCount` 也是 `UPROPERTY()`，所以 Details 能看到。

> 注意：`FGameplayTagStackContainer` 里的 `TagToCountMap` 是**非 UPROPERTY**（`GameplayTagStack.h:109-110`），Details 里看不到——那是纯本地的加速查询表，不需要看。

---

## 四、看的方法③：C++ 里用 `GetDebugString()`（调试字符串）

`GameplayTagStack.cpp:12-15` 专门写了个调试函数：

```cpp
FString FGameplayTagStack::GetDebugString() const
{
    return FString::Printf(TEXT("%sx%d"), *Tag.ToString(), StackCount);
}
```

输出形如 `Status.Burningx3`——标签名 + `x` + 层数。

**但要注意**：搜遍权威源 5.6，`GetDebugString()` **只有定义、没有调用点**。也就是说 Lyra 自己没用它打印 StatTags，它更像是"预留的调试接口"。你想用的话得自己写：

```cpp
// 在某个调试函数里（比如你自己加的 CheatManager 命令）
for (const FGameplayTagStack& Stack : /* 需要访问 Stacks */)
{
    UE_LOG(LogLyra, Display, TEXT("%s"), *Stack.GetDebugString());
}
```

但 `Stacks` 是 `private`（`GameplayTagStack.h:105-107`），外部类拿不到——**所以这条路人并不顺**，除非给 Container 加个遍历接口或 friend。实际调试更推荐方法②（Details 面板）。

---

## 五、看的方法④：控制台作弊命令（改 + 间接验证）

之前讲过的 `AddTagToSelf`（`LyraCheatManager.cpp:241-255`）可以给玩家加标签：

```
AddTagToSelf Status.Death
```

它内部走 `AddDynamicTagGameplayEffect` → `AddStatTagStack` → `StatTags.AddStack()`。所以你可以：

1. 用 `AddTagToSelf xxx` 加标签
2. 用方法②的 Details 面板看 `StatTags` 里多了一条
3. 用 `RemoveTagFromSelf xxx` 移除，再看少了一条

这是"改 + 看"配合验证的最快方式。

---

## 六、四种方法对比

| 方法 | 看到什么 | 用在哪 | 限制 |
|---|---|---|---|
| ① `GetStatTagStackCount` | 单个标签的层数 | 蓝图/C++ 逻辑里查 | 要先知道标签名，不能遍历 |
| ② PIE Details 面板 | 整个 `Stacks` 数组 | 运行时调试 | 只在 PIE/编辑器 |
| ③ `GetDebugString()` | 一条格式化字符串 | C++ 调试 | 没调用点，`Stacks` 还是 private |
| ④ 控制台命令 | 改数据后间接看 | 快速验证 | 只能加/减，不能直接 dump |

**最实用**：蓝图逻辑里用①，调试时用②，验证时用④。

---

## 七、一句话记住

> `StatTags` 本身是 **private + 只 Replicated**，蓝图里拿不到整个容器。
> 想看用四条路：① `GetStatTagStackCount(Tag)` 查单个（蓝图）、② PIE 选中 PlayerState 在 Details 展开 `StatTags.Stacks`（最直观）、③ `GetDebugString()` 但没调用点、④ 控制台 `AddTagToSelf` 改完再看。

---

## 依据清单

- 权威源 5.6 `Player\LyraPlayerState.h:110-124` —— 4 个 BlueprintCallable 包装函数
- 权威源 5.6 `Player\LyraPlayerState.h:149,174-175` —— private 区 + `UPROPERTY(Replicated)` 声明
- 权威源 5.6 `Player\LyraPlayerState.cpp:139` —— `DOREPLIFETIME(ThisClass, StatTags)`
- 权威源 5.6 `Player\LyraPlayerState.cpp:272-290` —— 四个函数实现
- 权威源 5.6 `System\GameplayTagStack.cpp:12-15` —— `GetDebugString()` 实现
- 权威源 5.6 `System\GameplayTagStack.h:105-110` —— `Stacks` 私有 + `TagToCountMap` 非 UPROPERTY
- 权威源 5.6 `Player\LyraCheatManager.cpp:241-255` —— `AddTagToSelf` 作弊命令

**相关**：`GameplayTagStack哪里用到.md`（容器本身的机制）、`控制台输入命令怎么生效的.md`（④的底层）、`FindTagByString在哪用到.md`（④的转标签环节）
