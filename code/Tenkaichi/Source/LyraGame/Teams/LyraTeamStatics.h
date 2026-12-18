// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 只编译一次
#pragma once

// 引入蓝图函数库头；UBlueprintFunctionLibrary（本类父类）在这里
#include "Kismet/BlueprintFunctionLibrary.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraTeamStatics.generated.h"

// 前置声明队伍显示资产；第 24 / 27 / 30 / 33 / 36 行的类型
class ULyraTeamDisplayAsset;
// 前置声明 UObject；第 24 / 27 行的形参类型
class UObject;
// 前置声明纹理；第 36 行的类型
class UTexture;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

/** 便于访问队伍信息的子系统（给 Pawn / PlayerState 这类队伍相关 Actor 用） */
/** A subsystem for easy access to team information for team-based actors (e.g., pawns or player states) */
// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承蓝图函数库；★ 全是 static 函数，不用实例化
class ULyraTeamStatics : public UBlueprintFunctionLibrary
{
// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

// 返回这个对象所属的队伍，不属于任何队伍时返回 INDEX_NONE
	// Returns the team this object belongs to, or INDEX_NONE if it is not part of a team
// 蓝图可调用；分类 Teams；meta 三项：Keywords 搜索词 / DefaultToSelf 自动填自己 / AdvancedDisplay 折叠显示
	UFUNCTION(BlueprintCallable, Category=Teams, meta=(Keywords="GetTeamFromObject", DefaultToSelf="Agent", AdvancedDisplay="bLogIfNotSet"))
// 形参：Agent 对象 + 四个输出（是否属于队伍 / 队伍 ID / 显示资产）+ bLogIfNotSet 默认 false
	static void FindTeamFromObject(const UObject* Agent, bool& bIsPartOfTeam, int32& TeamId, ULyraTeamDisplayAsset*& DisplayAsset, bool bLogIfNotSet = false);

// 蓝图可调用；分类 Teams；meta 里 WorldContext 自动取世界
	UFUNCTION(BlueprintCallable, Category=Teams, meta=(WorldContext="WorldContextObject"))
// 按队伍 ID 取显示资产
	static ULyraTeamDisplayAsset* GetTeamDisplayAsset(const UObject* WorldContextObject, int32 TeamId);

// 蓝图可调用；分类 Teams
	UFUNCTION(BlueprintCallable, Category = Teams)
// 取标量参数，取不到返回默认值
	static float GetTeamScalarWithFallback(ULyraTeamDisplayAsset* DisplayAsset, FName ParameterName, float DefaultValue);

// 蓝图可调用；分类 Teams
	UFUNCTION(BlueprintCallable, Category = Teams)
// 取颜色参数，取不到返回默认值
	static FLinearColor GetTeamColorWithFallback(ULyraTeamDisplayAsset* DisplayAsset, FName ParameterName, FLinearColor DefaultValue);

// 蓝图可调用；分类 Teams
	UFUNCTION(BlueprintCallable, Category = Teams)
// 取纹理参数，取不到返回默认值
	static UTexture* GetTeamTextureWithFallback(ULyraTeamDisplayAsset* DisplayAsset, FName ParameterName, UTexture* DefaultValue);
};
