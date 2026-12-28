// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#include "CommonGameInstance.h"
#include "Engine/LocalPlayer.h"

// 从这里看双人分屏的例子，A、B 表示两个不同的 ULocalPlayer 对象。
// A 加入 → AddLocalPlayer(A, ...)    → PrimaryPlayer 指向 A。
// B 加入 → AddLocalPlayer(B, ...)    → PrimaryPlayer 仍然指向 A。
// A 离开 → RemoveLocalPlayer(A)      → PrimaryPlayer 清空。Lyra 这段逻辑不会自动把 B 提升为主玩家。

// UE 传入初始化器，沿用 UGameInstance 的构造流程。
UCommonGameInstance::UCommonGameInstance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

// 玩家加入。UE 传入新玩家和平台用户标识，我们把父类返回的下标原样交回 UE。
int32 UCommonGameInstance::AddLocalPlayer(ULocalPlayer* NewPlayer, FPlatformUserId UserId)
{
	// ① 先让 UE 把 NewPlayer 加入本地玩家列表，记下结果。
	const int32 ReturnVal = Super::AddLocalPlayer(NewPlayer, UserId);

	// ② 添加成功并且还没有主玩家时，才记住这次加入的人。
	if (ReturnVal != INDEX_NONE && !PrimaryPlayer.IsValid())
	{
		PrimaryPlayer = NewPlayer;
	}

	return ReturnVal;
}

// 玩家离开。UE 传入要移除的玩家，我们返回父类的移除结果。
bool UCommonGameInstance::RemoveLocalPlayer(ULocalPlayer* ExistingPlayer)
{
	// ③ 离开的人刚好是主玩家，才清空记录。
	if (PrimaryPlayer == ExistingPlayer)
	{
		PrimaryPlayer.Reset();
	}

	// ④ 真正从本地玩家列表移除这个人，由 UE 的 UGameInstance 负责。
	return Super::RemoveLocalPlayer(ExistingPlayer);
}
