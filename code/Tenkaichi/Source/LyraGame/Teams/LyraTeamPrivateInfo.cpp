// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 引入自己的头文件
#include "LyraTeamPrivateInfo.h"
// 引入队伍信息基类头（带 Teams/ 前缀 —— 源项目原文）
#include "Teams/LyraTeamInfoBase.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamPrivateInfo)

// 构造函数：转发 ObjectInitializer 给父类
ALyraTeamPrivateInfo::ALyraTeamPrivateInfo(const FObjectInitializer& ObjectInitializer)
// 初始化列表：转发给父类 ALyraTeamInfoBase
	: Super(ObjectInitializer)
{
//@TODO: 以后用复制图（replication graph）真正做成私有信息
	//@TODO: Actually make private (using replication graph)
}
