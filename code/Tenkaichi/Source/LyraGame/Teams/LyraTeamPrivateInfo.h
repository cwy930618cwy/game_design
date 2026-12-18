// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 只编译一次
#pragma once

// 引入队伍信息基类头；ALyraTeamInfoBase（本类父类）在这里
#include "LyraTeamInfoBase.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraTeamPrivateInfo.generated.h"

// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;

// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承队伍信息基类；★ 极简子类，只有一个构造函数
class ALyraTeamPrivateInfo : public ALyraTeamInfoBase
{
// 继承自父类 ALyraTeamInfoBase 的反射样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraTeamPrivateInfo(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
