# 03 — `GameplayTagStack.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\GameplayTagStack.h`（**99 行**）+ `.cpp`（**109 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\GameplayTagStack.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（被注释掉的代码要抄）。

---

## 一、`GameplayTagStack.h`（99 行）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重定义
#pragma once

// 引入标签容器；FGameplayTag 在这里
#include "GameplayTagContainer.h"
// 引入快速数组序列化；FFastArraySerializer / FFastArraySerializerItem 在这里
#include "Net/Serialization/FastArraySerializer.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "GameplayTagStack.generated.h"

// 前置声明容器；第 33 行 friend 用到
struct FGameplayTagStackContainer;
// 前置声明网络增量序列化参数；第 78 行参数类型用到
struct FNetDeltaSerializeInfo;

// 表示一个标签的层数（标签 + 计数）
// ★ BlueprintType 让它能在蓝图里当变量类型使用
USTRUCT(BlueprintType)
// 单个标签层数条目；继承 FFastArraySerializerItem 才能进快速数组
struct FGameplayTagStack : public FFastArraySerializerItem
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 默认构造函数；空实现，供反序列化使用
	FGameplayTagStack()
	{}
	// 这里按源项目保留一个空行

	// 带参构造函数；直接给标签和层数赋值
	FGameplayTagStack(FGameplayTag InTag, int32 InStackCount)
		// 初始化 Tag 成员
		: Tag(InTag)
		// 初始化 StackCount 成员
		, StackCount(InStackCount)
	{
	}

	// 返回调试用字符串，形如 "Status.Burningx3"；实现在 .cpp
	FString GetDebugString() const;

private:
	// 声明容器是友元；让它能直接访问下面两个私有成员
	friend FGameplayTagStackContainer;

	// 本条目对应的标签
	UPROPERTY()
	FGameplayTag Tag;

	// 本标签的层数；默认 0
	UPROPERTY()
	int32 StackCount = 0;
};

// 标签层数容器
USTRUCT(BlueprintType)
// 容器本体；继承 FFastArraySerializer 才有增量复制能力
struct FGameplayTagStackContainer : public FFastArraySerializer
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 默认构造函数
	FGameplayTagStackContainer()
	// 这里按源项目保留一行被注释掉的初始化列表（原文如此，不要删）
//	: Owner(nullptr)
	{
	}

public:
	// 给指定标签增加若干层；StackCount 小于 1 时什么都不做
	void AddStack(FGameplayTag Tag, int32 StackCount);

	// 从指定标签移除若干层；StackCount 小于 1 时什么都不做
	void RemoveStack(FGameplayTag Tag, int32 StackCount);

	// 返回指定标签的层数；标签不存在时返回 0
	int32 GetStackCount(FGameplayTag Tag) const
	{
		return TagToCountMap.FindRef(Tag);
	}

	// 指定标签至少有一层时返回 true
	bool ContainsTag(FGameplayTag Tag) const
	{
		return TagToCountMap.Contains(Tag);
	}

	// 以下是 FFastArraySerializer 要求的三个回调开始
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);
	// 三个回调结束

	// 网络增量序列化入口；引擎在网络复制时调用
	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FFastArraySerializer::FastArrayDeltaSerialize<FGameplayTagStack, FGameplayTagStackContainer>(Stacks, DeltaParms, *this);
	}

private:
	// 被复制的标签层数列表；网络增量同步的载体
	UPROPERTY()
	TArray<FGameplayTagStack> Stacks;
	
	// 加速查询用的映射表；★ 非 UPROPERTY，不参与复制，由三个回调负责维护
	TMap<FGameplayTag, int32> TagToCountMap;
};

// 给 FGameplayTagStackContainer 打开「自定义增量序列化」开关
// 没有这个特化，引擎会用全量序列化，FastArray 就白写了
template<>
struct TStructOpsTypeTraits<FGameplayTagStackContainer> : public TStructOpsTypeTraitsBase2<FGameplayTagStackContainer>
{
	enum
	{
		WithNetDeltaSerializer = true,
	};
};
```

---

## 二、`GameplayTagStack.cpp`（109 行）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "GameplayTagStack.h"

// 引入 Stack.h；FFrame::KismetExecutionMessage 在这里
#include "UObject/Stack.h"

// UE5 新特性：内联 UHT 生成的反射代码
#include UE_INLINE_GENERATED_CPP_BY_NAME(GameplayTagStack)

//////////////////////////////////////////////////////////////////////
// FGameplayTagStack —— 单条「标签 + 层数」记录

// 返回调试字符串；%s 是标签名，%d 是层数
FString FGameplayTagStack::GetDebugString() const
{
	return FString::Printf(TEXT("%sx%d"), *Tag.ToString(), StackCount);
}

//////////////////////////////////////////////////////////////////////
// FGameplayTagStackContainer —— 标签层数容器

// 增加层数
void FGameplayTagStackContainer::AddStack(FGameplayTag Tag, int32 StackCount)
{
	// 标签无效时打警告并直接返回
	if (!Tag.IsValid())
	{
		FFrame::KismetExecutionMessage(TEXT("An invalid tag was passed to AddStack"), ELogVerbosity::Warning);
		return;
	}

	// 只有层数大于 0 才真正处理
	if (StackCount > 0)
	{
		// 先找已存在的同标签条目
		for (FGameplayTagStack& Stack : Stacks)
		{
			if (Stack.Tag == Tag)
			{
				// 累加层数
				const int32 NewCount = Stack.StackCount + StackCount;
				Stack.StackCount = NewCount;
				// 同步更新查询映射表
				TagToCountMap[Tag] = NewCount;
				// 标记该元素已变更，触发网络增量同步
				MarkItemDirty(Stack);
				return;
			}
		}

		// 没有同标签条目，新建一个并返回引用
		FGameplayTagStack& NewStack = Stacks.Emplace_GetRef(Tag, StackCount);
		// 标记新元素已变更
		MarkItemDirty(NewStack);
		// 同步更新查询映射表
		TagToCountMap.Add(Tag, StackCount);
	}
}

// 移除层数
void FGameplayTagStackContainer::RemoveStack(FGameplayTag Tag, int32 StackCount)
{
	// 标签无效时打警告并返回
	if (!Tag.IsValid())
	{
		FFrame::KismetExecutionMessage(TEXT("An invalid tag was passed to RemoveStack"), ELogVerbosity::Warning);
		return;
	}

	//@TODO: Should we error if you try to remove a stack that doesn't exist or has a smaller count?
	// 只有层数大于 0 才处理
	if (StackCount > 0)
	{
		// 用迭代器遍历，因为可能要删除元素
		for (auto It = Stacks.CreateIterator(); It; ++It)
		{
			FGameplayTagStack& Stack = *It;
			if (Stack.Tag == Tag)
			{
				// 剩余层数不足以扣减，直接整个元素删掉
				if (Stack.StackCount <= StackCount)
				{
					It.RemoveCurrent();
					TagToCountMap.Remove(Tag);
					// 标记整个数组结构变了
					MarkArrayDirty();
				}
				else
				{
					// 还有剩余，只改数值
					const int32 NewCount = Stack.StackCount - StackCount;
					Stack.StackCount = NewCount;
					TagToCountMap[Tag] = NewCount;
					MarkItemDirty(Stack);
				}
				return;
			}
		}
	}
}

// 客户端收到「某元素被删除」时调用
void FGameplayTagStackContainer::PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize)
{
	for (int32 Index : RemovedIndices)
	{
		const FGameplayTag Tag = Stacks[Index].Tag;
		// 从查询表中移除该标签
		TagToCountMap.Remove(Tag);
	}
}

// 客户端收到「新增某元素」时调用
void FGameplayTagStackContainer::PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize)
{
	for (int32 Index : AddedIndices)
	{
		const FGameplayTagStack& Stack = Stacks[Index];
		// 往查询表里加入该标签与层数
		TagToCountMap.Add(Stack.Tag, Stack.StackCount);
	}
}

// 客户端收到「某元素值变了」时调用
void FGameplayTagStackContainer::PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize)
{
	for (int32 Index : ChangedIndices)
	{
		const FGameplayTagStack& Stack = Stacks[Index];
		// 更新查询表里该标签的层数
		TagToCountMap[Stack.Tag] = Stack.StackCount;
	}
}
```

---

## 本段新元素

### ① `USTRUCT(BlueprintType)`（第 16 / 43 行）

```text
┌─ 是什么：声明这是「反射结构体」的宏（对应 UCLASS 之于类）
├─ 作用：让 UHT 生成反射信息 → 可当 UPROPERTY 类型、可进 TArray/TMap、可给蓝图用
├─ BlueprintType：允许在蓝图里当变量类型（否则蓝图看不到它）
└─ 与 UCLASS 的区别：USTRUCT 没有 StaticClass()、没有继承（此处虽写 : public 但只能继承其他 USTRUCT）
```

### ② `FFastArraySerializerItem`（第 17 行）

```text
┌─ 是什么：可增量复制的数组元素基类
├─ 内部有两个 int32：ReplicationID、ReplicationKey
├─ 框架靠它们判断元素的「新增 / 修改 / 删除」
└─ 不继承它 → FastArrayDeltaSerialize 模板编译不过
```

### ③ `FFastArraySerializer`（第 44 行）

```text
容器基类，提供三个关键能力：
├─ MarkItemDirty(Item)   → 标记「这个元素变了」（行号 431）
├─ MarkArrayDirty()      → 标记「数组结构变了」（行号 447）
└─ FastArrayDeltaSerialize<ItemType, SerializerType>(...)
                          （声明 484，实现 1197）
```

### ④ `friend FGameplayTagStackContainer;`（第 33 行）

```text
友元声明：让容器能直接访问 FGameplayTagStack 的 private 成员（Tag / StackCount）
├─ 为什么不用 getter：FastArray 的 MarkItemDirty 需要可变引用，
│   getter 返回 const 引用就改不了
└─ 为什么写在 private 段：友元声明本身不受访问修饰符影响，
   放在 private 段只是为了表明「这两个成员只对容器开放」
```

### ⑤ `Emplace_GetRef`（.cpp 第 42 行）

```text
TArray 的「就地构造并返回引用」：
├─ Emplace(Tag, Count)        → 构造，无返回值
├─ Add(Obj)                   → 拷贝构造（多一次拷贝）
└─ Emplace_GetRef(Tag, Count) → 构造 + 返回引用（零拷贝）

比 Add(FGameplayTagStack(Tag, Count)) 少一次临时对象
```

### ⑥ `CreateIterator` / `It.RemoveCurrent()`（.cpp 第 59 / 66 行）

```text
遍历时删除元素的正确姿势：
├─ ❌ for (int32 i = 0; i < Stacks.Num(); ++i) { Stacks.RemoveAt(i); }  → 索引错乱
├─ ✅ for (auto It = Stacks.CreateIterator(); It; ++It) { It.RemoveCurrent(); }
└─ RemoveCurrent 会安全地删掉当前元素并把迭代器前移
```

### ⑦ `TStructOpsTypeTraits` 特化（第 92~99 行）

```text
template<> struct TStructOpsTypeTraits<FGameplayTagStackContainer>
	: public TStructOpsTypeTraitsBase2<FGameplayTagStackContainer>
{
	enum { WithNetDeltaSerializer = true, };
};

├─ 作用：告诉引擎「本 USTRUCT 自己实现了 NetDeltaSerialize」
├─ 不写 → 引擎用默认全量序列化，FastArray 完全无效
├─ 必须是全局作用域（不能写在 namespace 里）
└─ 注意是 TStructOpsTypeTraitsBase2（带 2），不是 Base
```

### ⑧ `FFrame::KismetExecutionMessage`（.cpp 第 24 / 52 行）

```text
运行时的「蓝图式」错误消息：
├─ 第一个参数：消息文本
├─ 第二个参数：ELogVerbosity::Warning（警告级，不中断执行）
└─ 为什么用它而不是 UE_LOG：它会把消息显示在蓝图调试窗口里，
   对纯 C++ 结构也能给出「像蓝图报错一样」的提示
```

### ⑨ `TArrayView<int32>`（第 73~75 行、.cpp 83/92/101 行）

```text
「数组视图」——不拥有数据，只是一个 (指针, 长度) 的轻量包装：
├─ 为什么不用 TArray<int32>&：避免拷贝，也避免调用方必须构造真实 TArray
├─ 为什么不用 const TArray<int32>&：FastArray 框架内部存的就是视图
└─ 用法：可以直接范围 for 遍历
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 99 行 |
| `.cpp` 行数 | 109 行（含末尾空行） |
| 缩进 | 全 Tab，无空格 |
| 第 49 行 | `//	: Owner(nullptr)` **被注释掉的代码必须抄** |
| 第 56 行 | `//@TODO: ...` 必须抄 |
| 第 87 行 | `Stacks;` 后面带一个 Tab |
| 第 92~99 行 | `TStructOpsTypeTraits` 特化必须在全局作用域 |
| 第 8 行 | `.generated.h` 是最后一个 include |