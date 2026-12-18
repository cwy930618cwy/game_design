# 10 — `Teams\LyraTeamCheats.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamCheats.h`（**18 行**）+ `.cpp`（**46 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamCheats.h` + `.cpp`
> **本文件已由 AI 直接写入 `Source\LyraGame\Teams\`**（用户 2026-12-17 授权），与磁盘内容一致。

---

## 一、`LyraTeamCheats.h`（18 行代码 / 43 行含注释）

```cpp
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
```

---

## 二、`LyraTeamCheats.cpp`（46 行代码 / 93 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入 队伍作弊类头
#include "LyraTeamCheats.h"

// 引入 世界头
#include "Engine/World.h"
// 引入 玩家控制器头
#include "GameFramework/PlayerController.h"
// 引入 控制台管理器头
#include "HAL/IConsoleManager.h"
// 引入 队伍子系统头
#include "Teams/LyraTeamSubsystem.h"

// 内联 UHT 生成的反射代码
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamCheats)

// 分隔线（70 个斜杠）
// ULyraTeamCheats（队伍作弊命令）

// ULyraTeamCheats::CycleTeam 的定义
void ULyraTeamCheats::CycleTeam()
{
	// 判断：ULyraTeamSubsystem* TeamSubsystem = UWorld::
	if (ULyraTeamSubsystem* TeamSubsystem = UWorld::GetSubsystem<ULyraTeamSubsystem>(GetWorld()))
	{
		// 定义变量 PC
		APlayerController* PC = GetPlayerController();

		// 定义变量 OldTeamId
		const int32 OldTeamId = TeamSubsystem->FindTeamFromObject(PC);
		// 定义变量 TeamIds
		const TArray<int32> TeamIds = TeamSubsystem->GetTeamIDs();
		
		// 判断：TeamIds.Num(
		if (TeamIds.Num())
		{
			// 定义变量 IndexOfOldTeam
			const int32 IndexOfOldTeam = TeamIds.Find(OldTeamId);
			// 定义变量 IndexToUse
			const int32 IndexToUse = (IndexOfOldTeam + 1) % TeamIds.Num();

			// 定义变量 NewTeamId
			const int32 NewTeamId = TeamIds[IndexToUse];

			// 调用 TeamSubsystem.ChangeTeamForActor()
			TeamSubsystem->ChangeTeamForActor(PC, NewTeamId);
		}

		// 定义变量 ActualNewTeamId
		const int32 ActualNewTeamId = TeamSubsystem->FindTeamFromObject(PC);

		// 输出日志
		UE_LOG(LogConsoleResponse, Log, TEXT("Changed to team %d (from team %d)"), ActualNewTeamId, OldTeamId);
	}
}

// ULyraTeamCheats::SetTeam 的定义
void ULyraTeamCheats::SetTeam(int32 TeamID)
{
	// 判断：ULyraTeamSubsystem* TeamSubsystem = UWorld::
	if (ULyraTeamSubsystem* TeamSubsystem = UWorld::GetSubsystem<ULyraTeamSubsystem>(GetWorld()))
	{
		// 判断：TeamSubsystem->DoesTeamExist(TeamID
		if (TeamSubsystem->DoesTeamExist(TeamID))
		{
			// 定义变量 PC
			APlayerController* PC = GetPlayerController();

			// 调用 TeamSubsystem.ChangeTeamForActor()
			TeamSubsystem->ChangeTeamForActor(PC, TeamID);
		}
	}
}

// ULyraTeamCheats::ListTeams 的定义
void ULyraTeamCheats::ListTeams()
{
	// 判断：ULyraTeamSubsystem* TeamSubsystem = UWorld::
	if (ULyraTeamSubsystem* TeamSubsystem = UWorld::GetSubsystem<ULyraTeamSubsystem>(GetWorld()))
	{
		// 定义变量 TeamIDs
		const TArray<int32> TeamIDs = TeamSubsystem->GetTeamIDs();

		// 循环遍历
		for (const int32 TeamID : TeamIDs)
		{
			// 输出日志
			UE_LOG(LogConsoleResponse, Log, TEXT("Team ID %d"), TeamID);
		}
	}
}
```
