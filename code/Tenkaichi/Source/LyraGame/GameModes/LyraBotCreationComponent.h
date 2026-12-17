// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 只编译一次
#pragma once

// 引入游戏状态组件头；UGameStateComponent（本类的父类）在这里
#include "Components/GameStateComponent.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraBotCreationComponent.generated.h"

// 前置声明 Experience 定义；第 26 行的形参类型
class ULyraExperienceDefinition;
// 前置声明 Pawn 配置数据；★ 本文件其实用不到（源项目原文，照抄）
class ULyraPawnData;
// 前置声明 AI 控制器；第 33 / 42 行的类型
class AAIController;

// 声明为 UCLASS；★ Blueprintable 可派生蓝图，Abstract 抽象类（不能直接放场景）
UCLASS(Blueprintable, Abstract)
// 继承游戏状态组件；★ 没有 LYRAGAME_API
class ULyraBotCreationComponent : public UGameStateComponent
{
// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ULyraBotCreationComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~UActorComponent 接口
// 覆写：开始播放时（注册 Experience 加载完成的回调）
	virtual void BeginPlay() override;
	//~UActorComponent 接口结束

// 访问修饰符 private
private:
// Experience 加载完成回调（低优先级）
	void OnExperienceLoaded(const ULyraExperienceDefinition* Experience);

// 访问修饰符 protected
protected:
// 默认值可编辑、蓝图只读；分类 Gameplay
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Gameplay)
// 字段本体：要创建多少个机器人（默认 5）
	int32 NumBotsToCreate = 5;

// 默认值可编辑、蓝图只读；分类 Gameplay
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Gameplay)
// 字段本体：机器人控制器类（TSubclassOf）
	TSubclassOf<AAIController> BotControllerClass;

// 默认值可编辑、蓝图只读；分类 Gameplay
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Gameplay)
// 字段本体：随机机器人名字列表
	TArray<FString> RandomBotNames;

// 剩余的机器人名字（运行时消耗）
	TArray<FString> RemainingBotNames;

// 访问修饰符 protected（第二次出现 —— 源项目原文）
protected:
// 临时（不序列化）
	UPROPERTY(Transient)
// 字段本体：已生成的机器人控制器列表
	TArray<TObjectPtr<AAIController>> SpawnedBotList;

	/** 总是创建一个机器人 */
// 蓝图可调用 + 仅服务器权威端；分类 Gameplay
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Gameplay)
// 生成一个机器人（虚函数，可被蓝图/子类覆写）
	virtual void SpawnOneBot();

	/** 尽可能删除最后创建的机器人 */
// 蓝图可调用 + 仅服务器权威端；分类 Gameplay
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Gameplay)
// 删除最后生成的机器人（虚函数）
	virtual void RemoveOneBot();

	/** 生成机器人直到数量达到 NumBotsToCreate */
// ★ BlueprintNativeEvent：蓝图可覆写的事件（实现要带 _Implementation）
	UFUNCTION(BlueprintNativeEvent, BlueprintAuthorityOnly, Category=Gameplay)
// 生成机器人直到 NumBotsToCreate 个
	void ServerCreateBots();

// 服务器代码专属条件编译（WITH_SERVER_CODE）
#if WITH_SERVER_CODE
// 访问修饰符 public（第三次出现 —— 源项目原文）
public:
// 作弊命令：加一个机器人（内联在头里）
	void Cheat_AddBot() { SpawnOneBot(); }
// 作弊命令：删一个机器人（内联在头里）
	void Cheat_RemoveBot() { RemoveOneBot(); }

// 生成机器人名字（按玩家索引 / 随机）
	FString CreateBotName(int32 PlayerIndex);
// 服务器代码条件编译结束
#endif
};