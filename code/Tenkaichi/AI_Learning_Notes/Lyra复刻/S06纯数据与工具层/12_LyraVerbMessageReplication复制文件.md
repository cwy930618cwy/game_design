# 12 — `LyraVerbMessageReplication.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageReplication.h`（**87 行**）+ `.cpp`（**60 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\LyraVerbMessageReplication.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（英文块注释、`//~` 波浪线、被注释的死代码要保留）。
> ⚠️ **`.h` 第 9 行 include 无前缀，`.cpp` 第 9 行带 `Messages/` 前缀** —— 源项目两种写法并存。
> ⚠️ **`.cpp` 第 39~43 行是 5 行被注释的死代码**（`// ` 后面跟一个 Tab），照抄不删。

---

## 一、`LyraVerbMessageReplication.h`（87 行代码 / 112 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入 GameplayTag 容器；FLyraVerbMessage 的字段类型
#include "GameplayTagContainer.h"
// 引入 09 号的消息结构；★ 同目录所以无前缀（对比 .cpp 里带 Messages/ 前缀）
#include "LyraVerbMessage.h"
// 引入快速数组序列化；FFastArraySerializerItem / FFastArraySerializer / TArrayView 都在这里
#include "Net/Serialization/FastArraySerializer.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraVerbMessageReplication.generated.h"

// 前置声明 UObject；第 70 行 SetOwner 形参、第 103 行 Owner 成员用到
class UObject;
// 前置声明容器自身；第 48 行 friend 声明用到（此时容器还没定义）
struct FLyraVerbMessageReplication;
// 前置声明网络增量序列化参数；第 84 行形参用到
struct FNetDeltaSerializeInfo;

/**
 * 表示一条动词消息
 */
// 一条 verb 消息的复制条目；继承 FFastArraySerializerItem 才能被增量复制
USTRUCT(BlueprintType)
struct FLyraVerbMessageReplicationEntry : public FFastArraySerializerItem
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 默认构造函数；TArray 扩容与反序列化都要求元素可默认构造
	FLyraVerbMessageReplicationEntry()
	{}

	// 带参构造函数；把消息拷进成员，供 Emplace_GetRef 直接转发调用
	FLyraVerbMessageReplicationEntry(const FLyraVerbMessage& InMessage)
		: Message(InMessage)
	{
	}

	// 返回本条目的可读调试串；实现转调 FLyraVerbMessage::ToString()
	FString GetDebugString() const;

private:
	// 友元声明：授权容器直接读本结构体的 Message 成员
	friend FLyraVerbMessageReplication;

	// 本条目包着的消息；private + friend 保证外部不能绕过容器改它
	UPROPERTY()
	FLyraVerbMessage Message;
};

/** 要被网络复制的动词消息容器 */
// verb 消息的复制容器；继承 FFastArraySerializer 才有增量复制能力
USTRUCT(BlueprintType)
struct FLyraVerbMessageReplication : public FFastArraySerializer
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 默认构造函数；两个成员（TArray / TObjectPtr）默认就是空的
	FLyraVerbMessageReplication()
	{
	}

public:
	// 设置 Owner，为后续 BroadcastMessage 提供 World 上下文
	void SetOwner(UObject* InOwner) { Owner = InOwner; }

	// 从服务端向客户端广播一条消息；把消息塞进复制数组并标脏
	void AddMessage(const FLyraVerbMessage& Message);

	//~FFastArraySerializer 接口契约开始（下面三个回调签名由引擎约定，一个字都不能改）
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);
	//~FFastArraySerializer 接口契约结束

	// 增量序列化入口；转发给 FastArrayDeltaSerialize 模板
	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		// 模板参数一 = 条目类型，参数二 = 容器自身类型，顺序不能反
		return FFastArraySerializer::FastArrayDeltaSerialize<FLyraVerbMessageReplicationEntry, FLyraVerbMessageReplication>(CurrentMessages, DeltaParms, *this);
	}

private:
	// 客户端收到复制后，把消息往本地消息系统再广播一次
	void RebroadcastMessage(const FLyraVerbMessage& Message);

private:
	// 真正被网络复制的那份数据；数组元素是 Entry（源项目英文注释写的是 gameplay tag stacks，属于从 03 号复制粘贴的遗留）
	UPROPERTY()
	TArray<FLyraVerbMessageReplicationEntry> CurrentMessages;
	
	// 持有者（用来反查 World，广播时需要）
	UPROPERTY()
	TObjectPtr<UObject> Owner = nullptr;
};

// 类型特性全特化；打开增量序列化开关
template<>
struct TStructOpsTypeTraits<FLyraVerbMessageReplication> : public TStructOpsTypeTraitsBase2<FLyraVerbMessageReplication>
{
	// 匿名枚举承载编译期开关
	enum
	{
		// 没有它引擎用默认全量序列化，NetDeltaSerialize 永远不会被调用
		WithNetDeltaSerializer = true,
	};
};
```

---

## 二、`LyraVerbMessageReplication.cpp`（60 行代码 / 81 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraVerbMessageReplication.h"

// 引入消息子系统；UGameplayMessageSubsystem 在这里（S01 插件 GameplayMessageRuntime）
#include "GameFramework/GameplayMessageSubsystem.h"
// 引入 09 号的消息结构；★ 这里带 Messages/ 前缀（与 .h 第 9 行不同）
#include "Messages/LyraVerbMessage.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraVerbMessageReplication)

//////////////////////////////////////////////////////////////////////
// FLyraVerbMessageReplicationEntry —— 单条复制记录

// 实现头文件第 44 行声明的调试串函数
FString FLyraVerbMessageReplicationEntry::GetDebugString() const
{
	// 直接转调消息自己的 ToString（实现在 11 号 .cpp 里）
	return Message.ToString();
}

//////////////////////////////////////////////////////////////////////
// FLyraVerbMessageReplication —— 消息复制容器

// 服务端把消息塞进复制数组
void FLyraVerbMessageReplication::AddMessage(const FLyraVerbMessage& Message)
{
	// 原地构造一个 Entry（转发带参构造），拿到它的引用
	FLyraVerbMessageReplicationEntry& NewStack = CurrentMessages.Emplace_GetRef(Message);
	// 标记该条目已变更，下一次网络复制会下发
	MarkItemDirty(NewStack);
}

// 客户端收到「元素被删除」时调用；★ 函数体整段被注释，源项目原文
void FLyraVerbMessageReplication::PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize)
{
// 	for (int32 Index : RemovedIndices)
// 	{
// 		const FGameplayTag Tag = CurrentMessages[Index].Tag;
// 		TagToCountMap.Remove(Tag);
// 	}
}

// 客户端收到「元素新增」时调用
void FLyraVerbMessageReplication::PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize)
{
	// 遍历新增元素下标
	for (int32 Index : AddedIndices)
	{
		// 局部常量引用：取出该条目
		const FLyraVerbMessageReplicationEntry& Entry = CurrentMessages[Index];
		// 把里面的消息往本地再广播一次
		RebroadcastMessage(Entry.Message);
	}
}

// 客户端收到「元素变化」时调用
void FLyraVerbMessageReplication::PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize)
{
	// 遍历变化元素下标
	for (int32 Index : ChangedIndices)
	{
		// 局部常量引用：取出该条目
		const FLyraVerbMessageReplicationEntry& Entry = CurrentMessages[Index];
		// 把里面的消息往本地再广播一次
		RebroadcastMessage(Entry.Message);
	}
}

// 本地广播：从 Owner 找回 World，再向消息子系统发一次
void FLyraVerbMessageReplication::RebroadcastMessage(const FLyraVerbMessage& Message)
{
	// 断言 Owner 非空；为空说明调用方忘了调 SetOwner
	check(Owner);
	// 取消息子系统；Get 是静态函数，需要 World 上下文（OWNER 提供）
	UGameplayMessageSubsystem& MessageSystem = UGameplayMessageSubsystem::Get(Owner);
	// 以 Message.Verb 为频道广播整条消息
	MessageSystem.BroadcastMessage(Message.Verb, Message);
}
```

---

## 本段新元素

### ① 条目结构体的两个构造函数（`.h` 第 34~41 行）

```cpp
FLyraVerbMessageReplicationEntry()
{}

FLyraVerbMessageReplicationEntry(const FLyraVerbMessage& InMessage)
	: Message(InMessage)
{
}
```

```text
├─ 第一个：默认构造
│   ├─ ★ `{}` 单独占一行（源项目原文）
│   └─ 对比 03 号 GameplayTagStack：那里写成 `FGameplayTagStack() {}`（同一行）
├─ 第二个：带参构造
│   ├─ 用初始化列表把 InMessage 拷进 Message
│   ├─ 函数体空（已经构造完了）
│   └─ cpp 第 26 行 Emplace_GetRef(Message) 会直接转发给这个构造函数
└─ 为什么两个都要：TArray 扩容/反序列化要默认构造，AddMessage 要带参构造
```

### ② `private: friend FLyraVerbMessageReplication;`（`.h` 第 46~48 行）

```text
├─ Message 是 private 的原因：
│   外部直接改 Message 不会触发 MarkItemDirty，网络就不同步了
├─ friend 的价值：
│   cpp 第 53/66 行 PostReplicatedAdd/Change 直接读 Entry.Message
│   容器 → 条目的私有成员，只能靠 friend
├─ 与 03 号完全同款：friend FGameplayTagStackContainer;
└─ ★ 注意 friend 写的是类型名（不带 struct 关键字）
```

### ③ `void SetOwner(UObject* InOwner) { Owner = InOwner; }`（`.h` 第 70 行）

```text
├─ 一行内联函数：声明 + 函数体写在同一行
├─ 对比 .h 第 74 / 78~80 行：AddMessage 与三个回调都是「只声明、分号结尾」
├─ 为什么这个内联：一行赋值太简单，放 .cpp 里不划算
├─ Owner 的用途：cpp 第 78 行 UGameplayMessageSubsystem::Get(Owner) 需要 World
│   Get(UObject*) 内部会调 GetWorld() 反查
└─ 为什么形参是 UObject* 而不是 AActor*：Component 也能当 Owner
```

### ④ `//~FFastArraySerializer 接口契约` 章节标记（`.h` 第 75 / 79 行）

```cpp
	//~FFastArraySerializer 接口契约开始
void PreReplicatedRemove(...);
void PostReplicatedAdd(...);
void PostReplicatedChange(...);
	//~FFastArraySerializer 接口契约结束
```

```text
├─ `//~` 波浪线是 UE 代码里的「章节标记」习惯
├─ 效果：Visual Studio 大纲视图会把这几个函数折叠成一个区域
├─ 语义：这三个函数是「与引擎的接口契约」，签名一个字都不能改
├─ 对比 03 号：那里没有这段标记（源项目两个文件的写法不同）
└─ ★ 照抄，不简写成普通注释
```

### ⑤ 容器有两个 `private:`（`.h` 第 88 / 92 行）

```cpp
private:
	void RebroadcastMessage(const FLyraVerbMessage& Message);

private:
	UPROPERTY()
	TArray<FLyraVerbMessageReplicationEntry> CurrentMessages;
	
	UPROPERTY()
	TObjectPtr<UObject> Owner = nullptr;
```

```text
├─ 第 90 行 private: 管「私有函数」（RebroadcastMessage）
├─ 第 92 行 private: 管「私有数据」（两个成员）
├─ 为什么写两次：与 public: 的分组风格保持一致（函数区 / 数据区分开）
└─ ★ 源项目原文，不许合并成一个 private:
```

### ⑥ `.cpp` 第 39~43 行的死代码（从 03 号复制粘贴遗留）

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

```text
★ 这段代码在本文件里根本编不过（如果解注释）：
├─ CurrentMessages[Index].Tag           → Entry 没有 Tag 成员
└─ TagToCountMap                        → 本容器没有这个成员

它来自 03 号 GameplayTagStack.cpp 的 PreReplicatedRemove：
├─ 那里确实有 TagToCountMap 和 .Tag
└─ 作者复制整个文件改写成 12 号时，这段忘了删，改成注释了

├─ 后果：删除消息时客户端什么都不做（不做本地清理）
├─ 为什么没问题：消息是「一次性事件」，删了也不需要清理什么
└─ ★ 铁律：被注释掉的代码原样保留

★ 格式细节：注释是 `// ` 后面跟 Tab（不是空格），缩进层次保留了原代码的层级
```

### ⑦ `UGameplayMessageSubsystem::Get(Owner)`（`.cpp` 第 78 行）

```text
┌─ 是什么：S01 插件 GameplayMessageRuntime 提供的全局消息总线
├─ Get(UObject* ContextObject) 静态函数：
│   ├─ 从 ContextObject 反查 World
│   ├─ 再从 World 拿到该 World 的子系统实例
│   └─ 所以必须有一个「在 World 里」的对象当凭据
├─ 为什么用 Owner：容器本身是 USTRUCT（不在 World 里），只能借 Owner
└─ ★ 这就是 SetOwner 存在的唯一理由
```

### ⑧ `BroadcastMessage(Message.Verb, Message)`（`.cpp` 第 80 行）

```text
├─ 第一个实参：频道标签（Message.Verb，如 Lyra.Verb.Kill）
├─ 第二个实参：消息体本身
├─ 模板参数由第二个实参自动推导为 FLyraVerbMessage
└─ 订阅方写：
    MessageSystem.RegisterListener<FLyraVerbMessage>(TAG_Verb_Kill, this, &ThisClass::OnKill);
```

### ⑨ `check(Owner)` vs `ensure`（`.cpp` 第 76 行）

```text
├─ check()：条件为 false 时直接崩溃（Shipping 包里被编译掉）
├─ ensure()：打日志 + 编辑器断点，Shipping 里继续跑
├─ 为什么这里用 check：
│   Owner 为空说明调用方漏了 SetOwner，属于「编程错误」不是「运行时异常」
│   → 开发期就要崩掉，逼你修
└─ 对比 06 号 LyraActorUtilities.cpp 第 57 行用 ensure(false)：
    那是「不该发生但发生了也要继续跑」的分支
```

### ⑩ `.h` 第 9 行 vs `.cpp` 第 9 行的 include 写法差异

```text
.h 第 9 行：  #include "LyraVerbMessage.h"           ← 无前缀
.cpp 第 9 行：#include "Messages/LyraVerbMessage.h"  ← 带前缀

├─ 两种都能编过（UBT 把模块根与当前目录都加入搜索路径）
├─ 源项目就是这么混用的
└─ ★ 照抄，不要「统一」成一种
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 87 行 / 含注释 112 行 |
| `.cpp` 行数 | 代码 60 行 / 含注释 81 行 |
| `.h` 第 28 行 | `struct FLyraVerbMessageReplicationEntry : public FFastArraySerializerItem` |
| `.h` 第 34~35 行 | 默认构造的 `{}` **单独一行** |
| `.h` 第 46 / 48 行 | `private:` + `friend FLyraVerbMessageReplication;` |
| `.h` 第 58 行 | `struct FLyraVerbMessageReplication : public FFastArraySerializer` |
| `.h` 第 75 / 79 行 | `//~FFastArraySerializer 接口契约开始` / `接口契约结束` |
| `.h` 第 90 / 94 行 | **两个** `private:` |
| `.h` 第 98~99 行 | `UPROPERTY()` + `TObjectPtr<UObject> Owner = nullptr;`（行尾 Tab 照抄） |
| `.h` 第 110 行 | `WithNetDeltaSerializer = true,` 行尾**带逗号** |
| `.cpp` 第 39~43 行 | **5 行被注释的死代码**（`// ` 后跟 Tab） |
| `.cpp` 第 76 行 | `check(Owner);`（不是 ensure） |
| `.h` 第 9 行 / `.cpp` 第 9 行 | include 前缀**不一致**（源项目原文） |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageReplication.h:1-87`（全 87 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageReplication.cpp:1-60`（全 60 行实查）
- `UGameplayMessageSubsystem`：`Plugins\GameplayMessageRouter\Source\GameplayMessageRuntime\Public\GameFramework\GameplayMessageSubsystem.h`
- `FFastArraySerializer`：`Engine\Source\Runtime\NetCore\Public\Net\Serialization\FastArraySerializer.h`
- `GameplayMessageRuntime` 模块已在 `LyraGame.Build.cs:129` 声明 ✅