// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 引入自己的头文件
#include "LyraTeamPublicInfo.h"

// 引入网络头；DOREPLIFETIME_CONDITION 需要
#include "Net/UnrealNetwork.h"
// 引入队伍信息基类头（带 Teams/ 前缀 —— 源项目原文）
#include "Teams/LyraTeamInfoBase.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamPublicInfo)

// 前置声明生命周期属性
class FLifetimeProperty;

// 构造函数：转发 ObjectInitializer 给父类
ALyraTeamPublicInfo::ALyraTeamPublicInfo(const FObjectInitializer& ObjectInitializer)
// 初始化列表：转发给父类 ALyraTeamInfoBase
	: Super(ObjectInitializer)
{
}

// 网络复制属性登记：登记 TeamDisplayAsset
void ALyraTeamPublicInfo::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
// 先调父类
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

// TeamDisplayAsset 只在初始时复制一次
	DOREPLIFETIME_CONDITION(ThisClass, TeamDisplayAsset, COND_InitialOnly);
}

// 设置显示资产（仅服务器）
void ALyraTeamPublicInfo::SetTeamDisplayAsset(TObjectPtr<ULyraTeamDisplayAsset> NewDisplayAsset)
{
// 必须是权威端
	check(HasAuthority());
// 只能设一次
	check(TeamDisplayAsset == nullptr);

// 记下显示资产
	TeamDisplayAsset = NewDisplayAsset;

// 尝试注册进队伍子系统
	TryRegisterWithTeamSubsystem();
}

// 复制回调：显示资产复制过来时尝试注册
void ALyraTeamPublicInfo::OnRep_TeamDisplayAsset()
{
// 尝试注册进队伍子系统
	TryRegisterWithTeamSubsystem();
}
