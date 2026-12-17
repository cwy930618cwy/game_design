// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入能力系统接口头；IAbilitySystemInterface（本类的接口）在这里
#include "AbilitySystemInterface.h"
// 引入模块化游戏状态头；AModularGameStateBase（本类的父类）在这里
#include "ModularGameState.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraGameState.generated.h"

// 前置声明消息结构；第 57 / 62 行的形参类型
struct FLyraVerbMessage;

// 前置声明玩家状态；第 41 / 42 / 68 / 71 / 93 行的类型
class APlayerState;
// 前置声明能力系统组件；第 47 行的返回类型
class UAbilitySystemComponent;
// 前置声明 Lyra 能力系统组件；第 52 / 84 行的类型
class ULyraAbilitySystemComponent;
// 前置声明 Experience 管理器组件；第 80 行的类型（S08 第 5 轮已建）
class ULyraExperienceManagerComponent;
// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

/**
 * ALyraGameState
 *
 *	本项目使用的基础游戏状态类。
 */
// 声明为 UCLASS；★ Config = Game（与 S07 03 号、S07 05 号同款）
UCLASS(Config = Game)
// 继承模块化游戏状态 + 实现能力系统接口；★ 带 LYRAGAME_API
class LYRAGAME_API ALyraGameState : public AModularGameStateBase, public IAbilitySystemInterface
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraGameState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~AActor 接口
	// 覆写：组件初始化前
	virtual void PreInitializeComponents() override;
	// 覆写：组件初始化后
	virtual void PostInitializeComponents() override;
	// 覆写：结束播放
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	// 覆写：每帧更新
	virtual void Tick(float DeltaSeconds) override;
	//~AActor 接口结束

	//~AGameStateBase 接口
	// 覆写：加入一个玩家状态
	virtual void AddPlayerState(APlayerState* PlayerState) override;
	// 覆写：移除一个玩家状态
	virtual void RemovePlayerState(APlayerState* PlayerState) override;
	// 覆写：无缝切换地图时的检查点
	virtual void SeamlessTravelTransitionCheckpoint(bool bToTransitionMap) override;
	//~AGameStateBase 接口结束

	//~IAbilitySystemInterface 接口
	// 覆写：取能力系统组件（接口要求的方法）
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~IAbilitySystemInterface 接口结束

	// 取用于全局玩意（主要是 GameplayCue）的能力系统组件
	// ★ 函数体直接写在头文件里（内联）；Category 带引号且含竖线
	UFUNCTION(BlueprintCallable, Category = "Lyra|GameState")
	// 内联实现：直接 return AbilitySystemComponent
	ULyraAbilitySystemComponent* GetLyraAbilitySystemComponent() const { return AbilitySystemComponent; }

	// 发一条所有客户端（大概率）会收到的消息
	// （只用于「丢了也能忍」的客户端通知，比如淘汰 / 加入之类的消息）
	// ★ NetMulticast 多播 + Unreliable 不可靠
	UFUNCTION(NetMulticast, Unreliable, BlueprintCallable, Category = "Lyra|GameState")
	// 形参是值传递的 FLyraVerbMessage
	void MulticastMessageToClients(const FLyraVerbMessage Message);

	// 发一条所有客户端**保证**会收到的消息
	// （只用于「丢了就不能忍」的客户端通知）
	// ★ NetMulticast 多播 + Reliable 可靠
	UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category = "Lyra|GameState")
	// 形参是值传递的 FLyraVerbMessage
	void MulticastReliableMessageToClients(const FLyraVerbMessage Message);

	// 取服务器的 FPS（会复制给客户端）
	float GetServerFPS() const;

	// 标记「本地玩家状态正在录制回放」
	void SetRecorderPlayerState(APlayerState* NewPlayerState);

	// 取录制回放的玩家状态（有效时）
	APlayerState* GetRecorderPlayerState() const;

	// 回放玩家状态变化时调用的委托（★ 在类体里声明委托类型）
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnRecorderPlayerStateChanged, APlayerState*);
	// 字段本体：该委托的实例
	FOnRecorderPlayerStateChanged OnRecorderPlayerStateChangedEvent;

// 访问修饰符 private
private:
	// 负责加载与管理当前玩法 Experience（S08 第 5 轮的类）
	UPROPERTY()
	// 字段本体：Experience 管理器组件指针
	TObjectPtr<ULyraExperienceManagerComponent> ExperienceManagerComponent;

	// 用于全局玩意（主要是 GameplayCue）的能力系统组件子对象
	UPROPERTY(VisibleAnywhere, Category = "Lyra|GameState")
	// 字段本体：Lyra 能力系统组件指针
	TObjectPtr<ULyraAbilitySystemComponent> AbilitySystemComponent;

// 访问修饰符 protected
protected:
	// 服务器 FPS（会复制给客户端）
	UPROPERTY(Replicated)
	// 字段本体：float
	float ServerFPS;

	// 录制回放的玩家状态（用来选对要跟随的 Pawn）
	// 只在回放流里设置，正常不会被复制
	UPROPERTY(Transient, ReplicatedUsing = OnRep_RecorderPlayerState)
	// 字段本体：玩家状态指针
	TObjectPtr<APlayerState> RecorderPlayerState;

	// 反射标记：这是复制回调
	UFUNCTION()
	// 复制回调：RecorderPlayerState 变化时触发
	void OnRep_RecorderPlayerState();

};