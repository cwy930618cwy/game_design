# 02 — `Teams\LyraTeamPublicInfo.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamPublicInfo.h`（**23 行**）+ `.cpp`（**25 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamPublicInfo.h` + `.cpp`
> **本文件已由 AI 直接写入 `Source\LyraGame\Teams\`**（用户 2026-12-17 授权），与磁盘内容一致。

---

## 一、`LyraTeamPublicInfo.h`（23 行代码 / 58 行含注释）

```cpp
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
```

---

## 二、`LyraTeamPublicInfo.cpp`（25 行代码 / 56 行含注释）

```cpp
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
```
