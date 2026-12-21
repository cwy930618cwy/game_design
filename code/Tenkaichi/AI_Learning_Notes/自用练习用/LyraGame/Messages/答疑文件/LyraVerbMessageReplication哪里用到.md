# `LyraVerbMessageReplication.h` / `.cpp` 哪里用到

> 这个文件定义了两个结构体：`FLyraVerbMessageReplicationEntry`（一条带 `FLyraVerbMessage` 的 FastArray 条目）和 `FLyraVerbMessageReplication`（消息的 FastArray 增量复制容器）。
> 一句话：**在 `Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 的 `.h/.cpp/.cs` 里，这两个结构体只有它自己的 `.cpp` 用到——没有任何外部 C++ 文件 include 它，也没有任何外部调用点。** 它和 `LyraVerbMessage.h` 一样，设计上给别的系统（GameState / PlayerState / 蓝图）挂载用，但当前源码里没有挂载者。

---

## 一、这个文件是什么（快速过）

`Messages\LyraVerbMessageReplication.h:19-38`：

```cpp
USTRUCT(BlueprintType)
struct FLyraVerbMessageReplicationEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()

	FLyraVerbMessageReplicationEntry()
	{}

	FLyraVerbMessageReplicationEntry(const FLyraVerbMessage& InMessage)
		: Message(InMessage)
	{
	}

	FString GetDebugString() const;

private:
	friend FLyraVerbMessageReplication;

	UPROPERTY()
	FLyraVerbMessage Message;
};
```

`Messages\LyraVerbMessageReplication.h:41-78`：

```cpp
USTRUCT(BlueprintType)
struct FLyraVerbMessageReplication : public FFastArraySerializer
{
	GENERATED_BODY()

	FLyraVerbMessageReplication()
	{
	}

public:
	void SetOwner(UObject* InOwner) { Owner = InOwner; }

	void AddMessage(const FLyraVerbMessage& Message);

	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);

	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FFastArraySerializer::FastArrayDeltaSerialize<FLyraVerbMessageReplicationEntry, FLyraVerbMessageReplication>(CurrentMessages, DeltaParms, *this);
	}

private:
	void RebroadcastMessage(const FLyraVerbMessage& Message);

private:
	UPROPERTY()
	TArray<FLyraVerbMessageReplicationEntry> CurrentMessages;

	UPROPERTY()
	TObjectPtr<UObject> Owner = nullptr;
};
```

**逐行解释**：

| 符号 | 解释 |
|---|---|
| `FLyraVerbMessageReplicationEntry : FFastArraySerializerItem` | FastArray 的一条记录；`Message` 是 `private` + `friend FLyraVerbMessageReplication`，只允许容器读 |
| 带参构造 `Entry(const FLyraVerbMessage&)` | 给 `Emplace_GetRef(Message)` 转发用 |
| `GetDebugString()` | 转调 `Message.ToString()`（`.cpp:18-22`） |
| `FLyraVerbMessageReplication : FFastArraySerializer` | 容器；`CurrentMessages` 是真正被复制的那份数组 |
| `SetOwner(UObject*)` | 设 Owner（内联），给 `UGameplayMessageSubsystem::Get(Owner)` 提供 World 上下文 |
| `AddMessage(const FLyraVerbMessage&)` | 服务端调：`CurrentMessages.Emplace_GetRef(Message)` + `MarkItemDirty`（`.cpp:28-34`） |
| `PreReplicatedRemove` | 客户端收到删除；**函数体整段被注释**（`.cpp:37-44`，源项目原文） |
| `PostReplicatedAdd` / `PostReplicatedChange` | 客户端收到新增 / 变化 → `RebroadcastMessage(Entry.Message)`（`.cpp:47-70`） |
| `NetDeltaSerialize` | 转发 `FastArrayDeltaSerialize<Entry, Container>` 模板 |
| `RebroadcastMessage` | `check(Owner)` → `UGameplayMessageSubsystem::Get(Owner).BroadcastMessage(Message.Verb, Message)`（`.cpp:73-81`） |
| `TStructOpsTypeTraits`（`.h:107-116`） | `WithNetDeltaSerializer = true`，打开增量序列化 |

---

## 二、哪里用到（全部命中）

在 `Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 的 `.h/.cpp/.cs` 里找 `LyraVerbMessageReplication` / `FLyraVerbMessageReplicationEntry` / `SetOwner(` / `AddMessage(`，命中只有：

| 文件 | 位置 | 内容 |
|---|---|---|
| `Messages\LyraVerbMessageReplication.h` | `:12` / `:19` / `:42` / `:64` / `:81` | 前置声明 / Entry 结构体 / 容器结构体 / `NetDeltaSerialize` / `TStructOpsTypeTraits` |
| `Messages\LyraVerbMessageReplication.cpp` | `:3` | `#include "LyraVerbMessageReplication.h"` |
| `Messages\LyraVerbMessageReplication.cpp` | `:13,21,27,36,45,54` | 类自身的方法实现（`GetDebugString` / `AddMessage` / 三个回调 / `RebroadcastMessage`） |

**外部命中：0**。
- `Source\LyraGame` 其余文件、`Source\LyraEditor`、`Plugins\*` 全部 0 命中
- 配置 / 插件清单（`*.ini` / `*.uplugin` / `*.json`）也 0 命中
- 字段 `CurrentMessages` 只在它自己的 `.h/.cpp` 里出现，没有外部引用
- 唯一的 `SetOwner(` 命中在 `Plugins\PocketWorlds\...\PocketLevelInstance.cpp:122` 的 `Actor->SetOwner(PC)`，那是 `AActor::SetOwner`，不是本类的 `SetOwner`

### 类内部调用链

```
FLyraVerbMessageReplication::AddMessage（服务端）
  → CurrentMessages.Emplace_GetRef(Message) + MarkItemDirty
  → 网络复制到客户端
  → PostReplicatedAdd / PostReplicatedChange（客户端收到增量）
  → RebroadcastMessage(Entry.Message)
  → UGameplayMessageSubsystem::Get(Owner).BroadcastMessage(Message.Verb, Message)

FLyraVerbMessageReplicationEntry::GetDebugString()
  → FLyraVerbMessage::ToString()（实现在 LyraVerbMessageHelpers.cpp:16）
```

---

## 三、逐个函数看：C++ 里谁调了

| 函数 | 源项目 `.h` 声明 | 源项目 `.cpp` 实现 | C++ 调用者 |
|---|---|---|---|
| `FLyraVerbMessageReplicationEntry` 构造 / 带参构造 | `.h:23-29` | 内联在 `.h` | `CurrentMessages.Emplace_GetRef(Message)`（`.cpp:23`） |
| `GetDebugString` | `.h:31` | `.cpp:13-16` | 无外部调用点 |
| `SetOwner` | `.h:51` | 内联在 `.h` | **无**（外部 0 命中） |
| `AddMessage` | `.h:54` | `.cpp:21-25` | **无**（外部 0 命中） |
| `PreReplicatedRemove` | `.h:57` | `.cpp:27-34`（空体，源项目原样） | 引擎 FastArray 回调 |
| `PostReplicatedAdd` | `.h:58` | `.cpp:36-43` | 引擎 FastArray 回调；内部调 `RebroadcastMessage` |
| `PostReplicatedChange` | `.h:59` | `.cpp:45-52` | 引擎 FastArray 回调；内部调 `RebroadcastMessage` |
| `NetDeltaSerialize` | `.h:62-65` | 内联在 `.h` | 引擎序列化走类型特性调 |
| `RebroadcastMessage`（private） | `.h:68` | `.cpp:54-59` | `PostReplicatedAdd` / `PostReplicatedChange` |

> 结论：这三个（`SetOwner` / `AddMessage` / 三个回调）设计上是给「挂了这个容器的拥有者」用的；**当前源码里没有找到任何拥有者**——`ALyraGameState` / `ALyraPlayerState` 也没有这个成员。`LyraVerbMessage哪里用到.md` 里把 `FLyraVerbMessageReplication` 列为三条跨网络路之一（RPC ×2 + FastArray ×1），但源码中 FastArray 这条**没有接线**，只有 RPC 两条在用。

---

## 四、为什么 C++ 里没人用它

1. **没有持有者**：`FLyraVerbMessageReplication` 是一个 `USTRUCT` 容器，要挂在某个 `UPROPERTY(Replicated)` 的成员上才会被复制。查遍 `Source\LyraGame`、`Source\LyraEditor`、`Plugins\*`，没有任何类持有 `FLyraVerbMessageReplication` 类型的成员；跨网络消息在源码里走的是 `UFUNCTION(NetMulticast)` / `UFUNCTION(Client)` 那两条路（见 `LyraVerbMessage哪里用到.md` 第二节③）。
2. **两个 `USTRUCT` 都标了 `BlueprintType`**：蓝图里可以当变量类型用；`AddMessage` 没标 `UFUNCTION`（不是蓝图可调），所以即使蓝图用了它，也得靠 C++ 那边给它塞数据。
3. **`SetOwner` 是个内联小函数**（`.h:51`，源项目没写注释）——为 `RebroadcastMessage` 里的 `UGameplayMessageSubsystem::Get(Owner)` 提供 World 上下文；没有 `SetOwner` 时 `check(Owner)` 会断言。

---

## 五、顺带看到的细节

### 1. 还原工程与源项目一致

- 还原工程 `Source\LyraGame\Messages\LyraVerbMessageReplication.h`、`.cpp` 与源项目同款（每行上方加了中文注释）；同样没有外部引用。

### 2. 源项目的 `PreReplicatedRemove` 是注释掉的

`Messages\LyraVerbMessageReplication.cpp:27-34`（源项目原样）：

```cpp
void FLyraVerbMessageReplication::PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize)
{
// 	for (int32 Index : RemovedIndices)
// 	{
// 		const FGameplayTag Tag = CurrentMessages[Index].Tag;
// 		TagToCountMap.Remove(Tag);
// 	}
}
```

这段代码是从 `FGameplayTagStackContainer` 复制来的模板（`CurrentMessages[Index].Tag` / `TagToCountMap` 在本文件里都不存在），被注释掉了。还原工程照抄，保留注释块。

### 3. `TStructOpsTypeTraits` 必须要有

`.h:107-116`：`WithNetDeltaSerializer = true` 打开后引擎才会调 `NetDeltaSerialize`；没有这个特化，引擎走默认全量序列化，`NetDeltaSerialize` 永远不会被调。

---

## 六、一句话记住

> `LyraVerbMessageReplication.h/.cpp` 定义的是「消息的 FastArray 增量复制容器」——`AddMessage` 塞数组标脏、客户端收到增量后 `RebroadcastMessage` 往 `UGameplayMessageSubsystem` 再广播。
> **但当前源码里它没有任何外部 C++ 调用点**：`Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 的 `.h/.cpp/.cs` 里只有它自己的 `.cpp` 用到这两个结构体，也没有任何类持有 `FLyraVerbMessageReplication` 成员——它是一个在源码里没被挂上的复制通道（GameState / PlayerState 用的是 RPC 那条路）。

---

## 依据清单

- 权威源 `Source\LyraGame\Messages\LyraVerbMessageReplication.h:12,19-38,41-78,54,57-59,62-65,68,81-87` —— 两个结构体 + 全部成员
- 权威源 `Source\LyraGame\Messages\LyraVerbMessageReplication.cpp:3,13,21-25,27-34,36-43,45-52,54-59` —— include + 全部实现
- 全量扫描结果：`Source\LyraGame`、`Source\LyraEditor`、`Plugins` 中除上述两文件外，`LyraVerbMessageReplication` / `FLyraVerbMessageReplicationEntry` / `CurrentMessages` 均 0 命中；`*.ini` / `*.uplugin` / `*.json` 亦 0 命中
- `Plugins\PocketWorlds\Source\Private\PocketLevelInstance.cpp:122` —— `Actor->SetOwner(PC)`，是 `AActor::SetOwner`，与本类无关
- 还原工程 `Source\LyraGame\Messages\LyraVerbMessageReplication.h:19,28,34,38,48,58,64,87,98,108`、`.cpp:4,18,28,31,37,47,53,60,66,73` —— 同款

**相关**：`LyraVerbMessage哪里用到.md`（消息结构本身的使用点；这里说它是「三条跨网络路」中的 FastArray 那条）、`LyraVerbMessageHelpers哪里用到.md`（同目录的工具类）