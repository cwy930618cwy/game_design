// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "GameplayTagStack.h"

// 引入 Stack.h；FFrame::KismetExecutionMessage 在这里
#include "UObject/Stack.h"

// UE5 新特性：内联 UHT 生成的反射代码
#include UE_INLINE_GENERATED_CPP_BY_NAME(GameplayTagStack)

//////////////////////////////////////////////////////////////////////
// FGameplayTagStack

// 返回调试字符串；%s 是标签名，%d 是层数
FString FGameplayTagStack::GetDebugString() const
{
	return FString::Printf(TEXT("%sx%d"), *Tag.ToString(), StackCount);
}

//////////////////////////////////////////////////////////////////////
// FGameplayTagStackContainer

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