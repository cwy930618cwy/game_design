# TagToCountMap 没有 UPROPERTY，只改它就行吗？5 层怎么变 4 层？蓝图界面怎么变？

> 疑问来源：`GameplayTagStack.cpp:104-135`（三个复制回调都在改 `TagToCountMap`）
> `GameplayTagStack.h:109-110`：`TMap<FGameplayTag, int32> TagToCountMap;` —— 确实没有 UPROPERTY
>
> **结论先行**：
> - **`TagToCountMap` 不参与网络复制**，所以它**不需要 UPROPERTY**。
> - 真正在网络上传输的是 `Stacks`（`UPROPERTY` + `FFastArraySerializer` 增量复制）。
> - `TagToCountMap` 是**每台机器各自维护的查询缓存**——服务器的在 `AddStack`/`RemoveStack` 里改，客户端的在三个复制回调里改。
> - **蓝图界面/UI 不会自动变化**。它必须主动调 `GetStackCount(Tag)` 去查，拿到新值（4）后自己刷新显示。

---

## 一、为什么 `TagToCountMap` 不需要 UPROPERTY

### 1.1 它的身份是"查询缓存"，不是"数据源"

看头文件里的两个成员（`GameplayTagStack.h:104-110`）：

```cpp
private:
	// 被复制的标签层数列表；网络增量同步的载体
	UPROPERTY()
	TArray<FGameplayTagStack> Stacks;

	// 加速查询用的映射表；★ 非 UPROPERTY，不参与复制，由三个回调负责维护
	TMap<FGameplayTag, int32> TagToCountMap;
```

| | `Stacks` | `TagToCountMap` |
|---|---|---|
| 角色 | **权威数据源**（真值） | **查询索引**（副本/缓存） |
| 有 UPROPERTY | ✅ 有 | ❌ 没有 |
| 网络复制 | ✅ 通过 FastArray 增量同步 | ❌ 完全不传 |
| 为什么 | 引擎要反射它、序列化它 | 每台机器自己算出来就行，传了反而浪费带宽 |
| 被谁读写 | `AddStack`/`RemoveStack` 直接改 | `GetStackCount` 读，回调写 |

**关键**：如果 `TagToCountMap` 也参与复制，网络上会同时传 `Stacks`（数组）和 `TagToCountMap`（字典）**两份相同信息**——既浪费带宽又容易不一致。所以 Lyra 选择**只传 `Stacks`，本地重建 Map**。

---

## 二、5 层变 4 层的完整链路（服务器上发生的事）

假设玩家身上有个 Buff 标签 `Status.Burning`，当前 5 层。现在要减 1 层。

### 步骤 1：业务代码调用 `RemoveStack`

Lyra 里的真实调用（`LyraPlayerState.cpp:277-280`，你的工程还没写到这个文件）：

```cpp
void ALyraPlayerState::RemoveStatTagStack(FGameplayTag Tag, int32 StackCount)
{
	StatTags.RemoveStack(Tag, StackCount);   // 转交给容器
}
```

### 步骤 2：`RemoveStack` 同时改两处（`GameplayTagStack.cpp:90-96`）

```cpp
// 还有剩余，只改数值
const int32 NewCount = Stack.StackCount - StackCount;   // 5 - 1 = 4
Stack.StackCount = NewCount;                            // ① 改数组里的真值
TagToCountMap[Tag] = NewCount;                          // ② 改本地查询缓存
MarkItemDirty(Stack);                                   // ③ 标记"这个元素变了，要同步"
```

**注意**：服务器本地是**两处都改**的——先改数组（`Stacks` 里的元素），再改 Map。不是"只改 Map"。

### 步骤 3：`MarkItemDirty` 让 FastArray 知道要发增量

引擎 `FastArraySerializer.h:443-456`：

```cpp
/** 修改数组中元素时必须调用它 */
void MarkItemDirty(FFastArraySerializerItem& Item)
{
	if (Item.ReplicationID == INDEX_NONE) { Item.ReplicationID = ++IDCounter; ... }
	Item.ReplicationKey++;    // ★ 版本号 +1，表示这个元素变了
	MarkArrayDirty();
}
```

**`ReplicationKey++`** 是关键：它就像一个"修改版本号"，客户端对比发现版本变了，就知道这个元素需要更新。

### 步骤 4：网络上只传"第 N 号元素的新值"

`NetDeltaSerialize`（`GameplayTagStack.h:99-102`）把 `Stacks` 交给 FastArray 做增量序列化：

```cpp
bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
{
	return FFastArraySerializer::FastArrayDeltaSerialize<FGameplayTagStack, FGameplayTagStackContainer>(Stacks, DeltaParms, *this);
}
```

只发**变化的那一项**（`ReplicationID` + 新的 `StackCount=4`），不发整个数组，更不发 `TagToCountMap`。

### 步骤 5：客户端收到后，引擎先改 `Stacks`，再回调 `PostReplicatedChange`

引擎 `FastArraySerializer.h:1154-1158`：

```cpp
for (int32 idx : ChangedIndices)
{
	Items[idx].PostReplicatedChange(ArraySerializer);   // 元素自己先收到通知
}
ArraySerializer.PostReplicatedChange(ChangedIndices, FinalSize);  // 再通知容器
```

**顺序很重要**：引擎先把客户端的 `Stacks[idx].StackCount` 改成 4（数据已更新），**然后**才调你的回调。

### 步骤 6：你的回调重建 Map（`GameplayTagStack.cpp:127-134`）

```cpp
void FGameplayTagStackContainer::PostReplicatedChange(const TArrayView<int32>& ChangedIndices, int32 FinalSize)
{
	for (int32 Index : ChangedIndices)
	{
		const FGameplayTagStack& Stack = Stacks[Index];
		// ★ 此时 Stack.StackCount 已经是 4（引擎刚改的）
		TagToCountMap[Stack.Tag] = Stack.StackCount;   // 把缓存同步成 4
	}
}
```

**这就是你问的那三行在干嘛**：把本地查询缓存 `TagToCountMap` 更新成刚收到的新值，让 `GetStackCount` 能查到 4。

### 完整时序图

```
服务器                                          客户端
──────                                          ──────
Stacks[3].StackCount: 5 → 4
TagToCountMap[Tag]:   5 → 4
MarkItemDirty(Stack) → ReplicationKey++
        │
        │  网络：只发 "第3号元素，StackCount=4"
        ├──────────────────────────────────────→ 引擎改 Stacks[3].StackCount = 4
                                                 引擎调 PostReplicatedChange({3})
                                                 → TagToCountMap[Tag] = 4
                                                 
                                                 蓝图/UI 调 GetStackCount(Tag)
                                                 → Map.FindRef = 4 → 显示"4层"
```

---

## 三、蓝图界面会自己变吗？—— 不会

### 3.1 `GetStackCount` 是被动查询，不是事件

```cpp
// GameplayTagStack.h:81-84
int32 GetStackCount(FGameplayTag Tag) const
{
	return TagToCountMap.FindRef(Tag);   // 只是查 Map，没有任何通知机制
}
```

这个函数**不会主动推送**"我变了"给 UI。它只是你问它才答。

### 3.2 那 UI 怎么知道要刷新

**由业务代码负责**。典型做法：

| 方式 | 说明 |
|---|---|
| UI 每帧 Tick 里查 | 简单粗暴，读 `GetStackCount(Tag)` 更新文本 |
| `AddStack`/`RemoveStack` 后主动广播委托 | 改完数据后 `OnStackChanged.Broadcast(Tag, NewCount)`，UI 监听后刷新 |
| 用 AbilitySystem 的 `GetTagCount` + Attribute 事件 | 如果走 GAS 体系，监听 ASC 的标签变化事件 |
| 轮询 Timer | 每隔 0.1s 查一次 |

**Lyra 本身的做法**（`LyraPlayerState.cpp`、`LyraInventoryItemInstance.cpp`）：

```cpp
// 对外暴露的查询接口，UI/蓝图调它拿层数
int32 GetStatTagStackCount(FGameplayTag Tag) const { return StatTags.GetStackCount(Tag); }
```

Lyra 在这个基础容器里**没有**内置"变化通知"——通知是上层系统（如 Inventory 的 Fragment 消息、ASC 的委托）负责的。这是设计选择：**底层容器只管数据安全和同步，通知策略交给使用者**。

### 3.3 所以"5 层变 4 层"在界面上发生的真实过程

```
服务器逻辑：Buff 扣一层 → RemoveStack → Map=4 + MarkItemDirty
                                    ↓ 网络
客户端数据：PostReplicatedChange → Map=4
                                    ↓
UI 刷新：  【这一步容器不管！】
          必须由你的 UI 代码去调 GetStackCount(Tag) 拿 4，
          然后 SetText("4") / 更新进度条 / 刷新图标
```

**如果你发现 UI 没变**，不是 `TagToCountMap` 没同步（它已经同步了），而是**你没写 UI 刷新逻辑**。

---

## 四、为什么要拆成"数组 + Map"两套

| 维度 | 只用 `TArray<FGameplayTagStack>` | 数组 + `TMap` 缓存 |
|---|---|---|
| 查询某个标签层数 | 遍历数组，O(N) | `FindRef`，O(1) |
| 网络传输 | 传数组（FastArray 增量，高效） | 只传数组，Map 本地重建 |
| 数据一致性 | 天然一致 | 靠三处维护（Add/Remove/回调），写漏会不一致 |
| 内存 | 省 | 多一份 Map |

Lyra 选"数组 + Map"是因为**查询非常频繁**（技能判断、UI 显示、条件检查都要查层数），O(1) 比 O(N) 划算得多。代价是必须在三个地方同步 Map——就是你现在看到的这三段代码。

---

## 五、三个回调各自负责什么

| 回调 | 什么时候调 | 你要做什么 |
|---|---|---|
| `PreReplicatedRemove` | 客户端**删除元素之前** | 此时还能读到 `Stacks[Index].Tag`，赶紧从 Map 里移除（删完就读不到了） |
| `PostReplicatedAdd` | 客户端**新增元素之后** | 用新元素的数据往 Map 里 `Add` |
| `PostReplicatedChange` | 客户端**元素值变了之后** | 用新值覆盖 Map 里的旧值 |

**为什么 Remove 是 `Pre`（之前）而不是 `Post`**：回调参数是索引，元素删掉后索引就失效了；必须在删除前把 Tag 取出来（`GameplayTagStack.cpp:109`）。

---

## 六、几个要记住的点

1. **`TagToCountMap` 没 UPROPERTY 是对的**：它是本地查询缓存，不参与复制，不需要引擎反射。
2. **真正传网络的是 `Stacks`**：`UPROPERTY` + FastArray 增量复制，只发变化的那一项。
3. **服务器两处都改**：`Stack.StackCount` 和 `TagToCountMap`，再 `MarkItemDirty`。
4. **客户端引擎先改 `Stacks`，再回调**：所以三个回调里 `Stacks[Index]` 已经是新值，直接拿来更新 Map。
5. **蓝图/UI 不会自动变**：`GetStackCount` 是被动查询，UI 必须自己调它刷新。
6. **拆两套的原因**：数组负责同步，Map 负责 O(1) 查询。
7. **`PreReplicatedRemove` 用 Pre**：删除前索引还有效，才能取出 Tag。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\GameplayTagStack.h:81-89,99-110`（查询函数、Stacks、TagToCountMap）
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\GameplayTagStack.cpp:63-102,104-135`（RemoveStack 与三个回调）

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\System\GameplayTagStack.h:53-99`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Player\LyraPlayerState.cpp:272-290`（对外查询接口）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Inventory\LyraInventoryItemInstance.cpp:39-57`（同上）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Teams\LyraTeamSubsystem.cpp:257-323`（Add/Remove 调用方）

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Net\Core\Classes\Net\Serialization\FastArraySerializer.h`
  - 112-121 —— FastArray 使用约定（MarkItemDirty / 三个回调）
  - 443-467 —— `MarkItemDirty` / `MarkArrayDirty` 实现
  - 510-517 —— 容器级回调签名与注释
  - 1148-1158 —— 客户端接收时的回调顺序
