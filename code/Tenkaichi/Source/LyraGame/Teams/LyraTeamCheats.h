// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入 作弊管理器头
#include "GameFramework/CheatManager.h"

// UHT 生成的反射代码；必须是最后一个 include
#include "LyraTeamCheats.generated.h"

// 前置声明 class UObject
class UObject;
// 前置声明 struct FFrame
struct FFrame;

/** 与队伍相关的作弊命令 */
UCLASS()
// 继承作弊管理器扩展 UCheatManagerExtension
class ULyraTeamCheats : public UCheatManagerExtension
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// 把当前玩家移到下一支可用队伍，到末尾就绕回
	// 第一支队伍（上面那句的延续）
	UFUNCTION(Exec, BlueprintAuthorityOnly)
	// CycleTeam 函数声明
	virtual void CycleTeam();

	// 把当前玩家移到指定队伍
	UFUNCTION(Exec, BlueprintAuthorityOnly)
	// SetTeam 函数声明
	virtual void SetTeam(int32 TeamID);

	// 打印所有队伍的列表
	UFUNCTION(Exec)
	// ListTeams 函数声明
	virtual void ListTeams();
};
