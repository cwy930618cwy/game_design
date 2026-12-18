// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 引入自己的头文件
#include "LyraTeamStatics.h"

// 引入引擎头；GEngine 需要
#include "Engine/Engine.h"
// 引入世界头；UWorld 需要
#include "Engine/World.h"
// 引入日志频道头；LogLyraTeams 在这里
#include "LyraLogChannels.h"
// 引入队伍显示资产头；ULyraTeamDisplayAsset 需要
#include "Teams/LyraTeamDisplayAsset.h"
// 引入队伍子系统头；ULyraTeamSubsystem 需要
#include "Teams/LyraTeamSubsystem.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamStatics)

// 前置声明纹理
class UTexture;

// 分隔线（70 个斜杠）
//////////////////////////////////////////////////////////////////////

// 查找对象所属队伍：把三个输出参数填好
void ULyraTeamStatics::FindTeamFromObject(const UObject* Agent, bool& bIsPartOfTeam, int32& TeamId, ULyraTeamDisplayAsset*& DisplayAsset, bool bLogIfNotSet)
{
// 默认：不属于任何队伍
	bIsPartOfTeam = false;
// 默认：队伍 ID 无效
	TeamId = INDEX_NONE;
// 默认：没有显示资产
	DisplayAsset = nullptr;

// 从上下文对象取世界（取不到打日志并返回空）
	if (UWorld* World = GEngine->GetWorldFromContextObject(Agent, EGetWorldErrorMode::LogAndReturnNull))
	{
// 取世界上的队伍子系统
		if (ULyraTeamSubsystem* TeamSubsystem = World->GetSubsystem<ULyraTeamSubsystem>())
		{
// 问子系统：这个对象属于哪个队伍
			TeamId = TeamSubsystem->FindTeamFromObject(Agent);
// 找到了队伍
			if (TeamId != INDEX_NONE)
			{
// 标为属于队伍
				bIsPartOfTeam = true;

// 再取该队伍的显示资产（ViewerTeamId 传 INDEX_NONE）
				DisplayAsset = TeamSubsystem->GetTeamDisplayAsset(TeamId, INDEX_NONE);

// 显示资产还没设好，且调用方要求打日志
				if ((DisplayAsset == nullptr) && bLogIfNotSet)
				{
// 打一条日志：找得太早了
					UE_LOG(LogLyraTeams, Log, TEXT("FindTeamFromObject(%s) called too early (found team %d but no display asset set yet"), *GetPathNameSafe(Agent), TeamId);
				}
			}
		}
// 队伍子系统不存在
		else
		{
// 打错误日志
			UE_LOG(LogLyraTeams, Error, TEXT("FindTeamFromObject(%s) failed: Team subsystem does not exist yet"), *GetPathNameSafe(Agent));
		}
	}
}

// 按队伍 ID 取显示资产（世界上下文版）
ULyraTeamDisplayAsset* ULyraTeamStatics::GetTeamDisplayAsset(const UObject* WorldContextObject, int32 TeamId)
{
// 结果，默认空
	ULyraTeamDisplayAsset* Result = nullptr;
// 从上下文对象取世界
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
// 取世界上的队伍子系统
		if (ULyraTeamSubsystem* TeamSubsystem = World->GetSubsystem<ULyraTeamSubsystem>())
		{
// 调子系统的 GetTeamDisplayAsset
			return TeamSubsystem->GetTeamDisplayAsset(TeamId, INDEX_NONE);
		}
	}
// 返回结果（可能为空）
	return Result;
}

// 取标量参数（有默认值兜底）
float ULyraTeamStatics::GetTeamScalarWithFallback(ULyraTeamDisplayAsset* DisplayAsset, FName ParameterName, float DefaultValue)
{
// 显示资产存在
	if (DisplayAsset)
	{
// 在 ScalarParameters 里找这个名字
		if (float* pValue = DisplayAsset->ScalarParameters.Find(ParameterName))
		{
// 找到就返回它
			return *pValue;
		}
	}
// 没找到返回默认值
	return DefaultValue;
}

// 取颜色参数（有默认值兜底）
FLinearColor ULyraTeamStatics::GetTeamColorWithFallback(ULyraTeamDisplayAsset* DisplayAsset, FName ParameterName, FLinearColor DefaultValue)
{
// 显示资产存在
	if (DisplayAsset)
	{
// 在 ColorParameters 里找这个名字
		if (FLinearColor* pColor = DisplayAsset->ColorParameters.Find(ParameterName))
		{
// 找到就返回它
			return *pColor;
		}
	}
// 没找到返回默认值
	return DefaultValue;
}

// 取纹理参数（有默认值兜底）
UTexture* ULyraTeamStatics::GetTeamTextureWithFallback(ULyraTeamDisplayAsset* DisplayAsset, FName ParameterName, UTexture* DefaultValue)
{
// 显示资产存在
	if (DisplayAsset)
	{
// 在 TextureParameters 里找这个名字
		if (TObjectPtr<UTexture>* pTexture = DisplayAsset->TextureParameters.Find(ParameterName))
		{
// 找到就返回它
			return *pTexture;
		}
	}
// 没找到返回默认值
	return DefaultValue;
}
