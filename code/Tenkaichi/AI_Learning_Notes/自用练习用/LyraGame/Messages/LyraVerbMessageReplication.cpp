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
// FLyraVerbMessageReplicationEntry

// 实现头文件第 44 行声明的调试串函数
FString FLyraVerbMessageReplicationEntry::GetDebugString() const
{
	// 直接转调消息自己的 ToString（实现在 11 号 .cpp 里）
	return Message.ToString();
}

//////////////////////////////////////////////////////////////////////
// FLyraVerbMessageReplication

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