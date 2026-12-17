// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraTeamInfoBase.h"

// 引入世界头；GetWorld 需要
#include "Engine/World.h"
// 引入网络头；DOREPLIFETIME / DOREPLIFETIME_CONDITION 需要
#include "Net/UnrealNetwork.h"
// 引入队伍子系统头；ULyraTeamSubsystem 在这里
#include "Teams/LyraTeamSubsystem.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamInfoBase)

// 前置声明生命周期属性
class FLifetimeProperty;

// 构造函数：初始化列表里设 TeamId = INDEX_NONE，并开启网络复制
ALyraTeamInfoBase::ALyraTeamInfoBase(const FObjectInitializer& ObjectInitializer)
	// 初始化列表 1：转发给父类 AInfo
	: Super(ObjectInitializer)
	// 初始化列表 2：TeamId 初始为 INDEX_NONE（-1，表示无效）
	, TeamId(INDEX_NONE)
{
	// 开启复制
	bReplicates = true;
	// 对所有客户端都相关（不裁剪）
	bAlwaysRelevant = true;
	// 网络优先级 3.0
	NetPriority = 3.0f;
	// 关闭复制移动（它是信息 Actor，不移动）
	SetReplicatingMovement(false);
}

// 网络复制属性登记
void ALyraTeamInfoBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// 先调父类
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// TeamTags 正常复制
	DOREPLIFETIME(ThisClass, TeamTags);
	// TeamId 只在初始时复制一次
	DOREPLIFETIME_CONDITION(ThisClass, TeamId, COND_InitialOnly);
}

// 覆写 BeginPlay：尝试注册进队伍子系统
void ALyraTeamInfoBase::BeginPlay()
{
	// 先调父类
	Super::BeginPlay();

	// 尝试注册
	TryRegisterWithTeamSubsystem();
}

// 覆写 EndPlay：从队伍子系统注销
void ALyraTeamInfoBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// TeamId 有效才需要注销
	if (TeamId != INDEX_NONE)
	{
		// 取世界上的队伍子系统
		ULyraTeamSubsystem* TeamSubsystem = GetWorld()->GetSubsystem<ULyraTeamSubsystem>();
		// 子系统可能已经先销毁了
		if (TeamSubsystem)
		{
			// EndPlay 可能在子系统已经销毁的时机发生（所以先判空）
			TeamSubsystem->UnregisterTeamInfo(this);
		}
	}

	// 最后调父类
	Super::EndPlay(EndPlayReason);
}

// 把自己注册进队伍子系统
void ALyraTeamInfoBase::RegisterWithTeamSubsystem(ULyraTeamSubsystem* Subsystem)
{
	// 让子系统登记本对象
	Subsystem->RegisterTeamInfo(this);
}

// 若 TeamId 有效就尝试注册
void ALyraTeamInfoBase::TryRegisterWithTeamSubsystem()
{
	// TeamId 有效
	if (TeamId != INDEX_NONE)
	{
		// 取世界上的队伍子系统
		ULyraTeamSubsystem* TeamSubsystem = GetWorld()->GetSubsystem<ULyraTeamSubsystem>();
		// 子系统必须存在（ensure 失败打日志）
		if (ensure(TeamSubsystem))
		{
			// 执行注册
			RegisterWithTeamSubsystem(TeamSubsystem);
		}
	}
}

// 设置 TeamId（仅服务器）
void ALyraTeamInfoBase::SetTeamId(int32 NewTeamId)
{
	// 必须是权威端
	check(HasAuthority());
	// 只能设一次
	check(TeamId == INDEX_NONE);
	// 新 ID 必须有效
	check(NewTeamId != INDEX_NONE);

	// 记下新 ID
	TeamId = NewTeamId;

	// 尝试注册进子系统
	TryRegisterWithTeamSubsystem();
}

// 复制回调：TeamId 复制过来时尝试注册
void ALyraTeamInfoBase::OnRep_TeamId()
{
	// 尝试注册进子系统
	TryRegisterWithTeamSubsystem();
}