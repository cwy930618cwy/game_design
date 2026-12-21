// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入组件基类；UActorComponent 在这里
#include "Components/ActorComponent.h"
// 引入消息子系统；FGameplayMessageListenerHandle 与 UGameplayMessageSubsystem 在这里（S01 插件）
#include "GameFramework/GameplayMessageSubsystem.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "GameplayMessageProcessor.generated.h"

// 前置声明「命名空间 + 枚举」；★ 全工程第一次出现这种写法
// EEndPlayReason 是命名空间，里面套一个 enum Type，所以声明也要拆成两层
namespace EEndPlayReason { enum Type : int; }

// 前置声明 UObject；源项目原文保留，本文件实际不需要它的完整定义
class UObject;

/**
 * UGameplayMessageProcessor
 * 
 * Base class for any message processor which observes other gameplay messages
 * and potentially re-emits updates (e.g., when a chain or combo is detected)
 * 
 * Note that these processors are spawned on the server once (not per player)
 * and should do their own internal filtering if only relevant for some players.
 */
// 所有「监听游戏消息」的处理器基类；派生类只需重写 StartListening 注册订阅
UCLASS(BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))
// ★ LYRAGAME_API 在类名前面；★ 三个说明符：蓝图可用 + 可被继承 + 可添加到蓝图
class LYRAGAME_API UGameplayMessageProcessor : public UActorComponent
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	//~UActorComponent interface
	// 组件开始运行时调一次；这里调 StartListening
	virtual void BeginPlay() override;
	// 组件停止时调一次；这里调 StopListening 并统一退订
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~End of UActorComponent interface

	// 开始监听的钩子；派生类重写它注册订阅（基类是空实现）
	virtual void StartListening();
	// 停止监听的钩子；派生类重写它做清理（基类是空实现）
	virtual void StopListening();

protected:
	// 派生类注册监听时调；把句柄存进基类数组，等 EndPlay 统一退订
	// ★ 形参是右值引用 &&，配合 MoveTemp 零拷贝转移
	void AddListenerHandle(FGameplayMessageListenerHandle&& Handle);
	// 取服务器世界时间；派生类判断「3 秒内连杀」这类逻辑时用
	double GetServerTime() const;

private:
	// 所有已注册的监听句柄；★ 没有 UPROPERTY()（它不是 UObject，加了会编译报错）
	TArray<FGameplayMessageListenerHandle> ListenerHandles;
};