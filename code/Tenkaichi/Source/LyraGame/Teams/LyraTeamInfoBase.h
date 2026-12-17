// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入信息 Actor 头；AInfo（本类的父类）在这里
#include "GameFramework/Info.h"
// 引入标签栈容器头；FGameplayTagStackContainer 在这里
#include "System/GameplayTagStack.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraTeamInfoBase.generated.h"

// 前置声明 EEndPlayReason 命名空间里的枚举；第 29 行的形参类型
namespace EEndPlayReason { enum Type : int; }

// 前置声明队伍创建组件；第 43 行的 friend 声明
class ULyraTeamCreationComponent;
// 前置声明队伍子系统；第 33 行的形参类型
class ULyraTeamSubsystem;
// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

// 声明为 UCLASS；★ Abstract 抽象类（不能直接放场景，只能派生子类用）
UCLASS(Abstract)
// 继承信息 Actor；★ A 前缀（AActor 派生）
class ALyraTeamInfoBase : public AInfo
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraTeamInfoBase(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 取队伍 ID（内联在头里：直接 return TeamId）
	int32 GetTeamId() const { return TeamId; }

	//~AActor 接口
	// 覆写：开始播放时
	virtual void BeginPlay() override;
	// 覆写：结束播放时
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~AActor 接口结束

// 访问修饰符 protected
protected:
	// 把自己注册进队伍子系统（子类可覆写）
	virtual void RegisterWithTeamSubsystem(ULyraTeamSubsystem* Subsystem);
	// 若 TeamId 有效就尝试注册
	void TryRegisterWithTeamSubsystem();

// 访问修饰符 private
private:
	// 设置 TeamId（仅服务器）
	void SetTeamId(int32 NewTeamId);

	// 反射标记：这是复制回调
	UFUNCTION()
	// 复制回调：TeamId 变化时触发
	void OnRep_TeamId();

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	// ★ 友元声明：允许 ULyraTeamCreationComponent 访问本类的私有成员（SetTeamId）
	friend ULyraTeamCreationComponent;

	// 网络复制标记
	UPROPERTY(Replicated)
	// 字段本体：队伍标签栈容器
	FGameplayTagStackContainer TeamTags;

// 访问修饰符 private（第二次出现 —— 源项目原文）
private:
	// 网络复制：值变化时调 OnRep_TeamId（★ = 两边无空格）
	UPROPERTY(ReplicatedUsing=OnRep_TeamId)
	// 字段本体：队伍 ID
	int32 TeamId;
};