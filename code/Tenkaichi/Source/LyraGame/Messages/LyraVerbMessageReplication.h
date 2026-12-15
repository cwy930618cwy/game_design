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
 * Represents one verb message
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

/** Container of verb messages to replicate */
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

	// Broadcasts a message from server to clients
	// 服务端调用：把消息塞进复制数组并标脏
	void AddMessage(const FLyraVerbMessage& Message);

	//~FFastArraySerializer contract
	// 下面三个回调签名由引擎约定，一个字都不能改
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);
	//~End of FFastArraySerializer contract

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
	// Replicated list of gameplay tag stacks
	// 真正被网络复制的那份数据；数组元素是 Entry
	UPROPERTY()
	TArray<FLyraVerbMessageReplicationEntry> CurrentMessages;
	
	// Owner (for a route to a world)
	// 用来反查 World，广播时需要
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