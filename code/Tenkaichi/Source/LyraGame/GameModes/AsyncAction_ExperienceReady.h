// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入蓝图异步节点基类头；UBlueprintAsyncActionBase（本类的父类）在这里
#include "Kismet/BlueprintAsyncActionBase.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "AsyncAction_ExperienceReady.generated.h"

// 前置声明游戏状态基类；第 39 / 40 行的形参类型
class AGameStateBase;
// 前置声明 Experience 定义；第 41 行的形参类型
class ULyraExperienceDefinition;
// 前置声明世界；第 44 行的 TWeakObjectPtr 模板实参
class UWorld;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

// 声明动态多播委托（可加到蓝图事件上）；★ 无参数版本
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FExperienceReadyAsyncDelegate);

/**
 * 异步等待游戏状态就绪且有效，然后调用 OnReady 事件。
 * 如果游戏状态已经有效，则立刻调用 OnReady。
 */
// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承蓝图异步节点基类；★ 没有 LYRAGAME_API
class UAsyncAction_ExperienceReady : public UBlueprintAsyncActionBase
{
	// UHT 生成的样板代码；★ GENERATED_UCLASS_BODY 不是 GENERATED_BODY —— 源项目原文
	GENERATED_UCLASS_BODY()

// 访问修饰符 public
public:
	// 等待 Experience 被确定并加载完毕
	// ★ meta 里两项：WorldContext 自动取世界；BlueprintInternalUseOnly 隐藏本函数不让蓝图直接调
	UFUNCTION(BlueprintCallable, meta=(WorldContext = "WorldContextObject", BlueprintInternalUseOnly="true"))
	// 静态工厂函数：返回新建的异步节点对象
	static UAsyncAction_ExperienceReady* WaitForExperienceReady(UObject* WorldContextObject);

	// 覆写：节点被激活时自动调用（父类 UBlueprintAsyncActionBase 的虚函数）
	virtual void Activate() override;

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:

	// Experience 已确定并加载完毕时调用（蓝图可绑事件）
	UPROPERTY(BlueprintAssignable)
	// 字段本体：无参动态多播委托
	FExperienceReadyAsyncDelegate OnReady;

// 访问修饰符 private
private:
	// 第 1 步：游戏状态被设置的回调
	void Step1_HandleGameStateSet(AGameStateBase* GameState);
	// 第 2 步：开始监听 Experience 加载
	void Step2_ListenToExperienceLoading(AGameStateBase* GameState);
	// 第 3 步：Experience 加载完成回调
	void Step3_HandleExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience);
	// 第 4 步：广播 OnReady
	void Step4_BroadcastReady();

	// 弱引用世界（防止世界销毁后还挂着）
	TWeakObjectPtr<UWorld> WorldPtr;
};