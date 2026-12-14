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