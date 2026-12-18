// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 只编译一次
#pragma once

// 引入队伍信息基类头；ALyraTeamInfoBase（本类父类）在这里
#include "LyraTeamInfoBase.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraTeamPublicInfo.generated.h"

// 前置声明队伍创建组件；第 19 行的 friend 声明
class ULyraTeamCreationComponent;
// 前置声明队伍显示资产；第 24 / 30 / 34 行的类型
class ULyraTeamDisplayAsset;
// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承队伍信息基类；★ 注意没有 LYRAGAME_API；友元声明在第 19 行
class ALyraTeamPublicInfo : public ALyraTeamInfoBase
{
// 继承自父类 ALyraTeamInfoBase 的反射样板代码
	GENERATED_BODY()

// ★ 友元声明：允许 ULyraTeamCreationComponent 调用本类的 private 成员 SetTeamDisplayAsset
	friend ULyraTeamCreationComponent;

// 访问修饰符 public
public:
// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraTeamPublicInfo(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

// 取队伍显示资产（内联在头里：直接 return TeamDisplayAsset）
	ULyraTeamDisplayAsset* GetTeamDisplayAsset() const { return TeamDisplayAsset; }

// 访问修饰符 private
private:
// 反射标记：这是复制回调
	UFUNCTION()
// 复制回调：TeamDisplayAsset 变化时触发
	void OnRep_TeamDisplayAsset();

// 设置显示资产（仅服务器，由 friend 创建组件调用）
	void SetTeamDisplayAsset(TObjectPtr<ULyraTeamDisplayAsset> NewDisplayAsset);

// 访问修饰符 private（第二次出现 —— 源项目原文）
private:
// 网络复制：值变化时调 OnRep_TeamDisplayAsset（★ = 两边无空格）
	UPROPERTY(ReplicatedUsing=OnRep_TeamDisplayAsset)
// 字段本体：队伍显示资产指针
	TObjectPtr<ULyraTeamDisplayAsset> TeamDisplayAsset;
};
