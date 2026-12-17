// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入游戏会话头；AGameSession（本类的父类）在这里
#include "GameFramework/GameSession.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraGameSession.generated.h"

// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;


// 声明为 UCLASS 并允许从 Game.ini 读配置；★ Config = Game（与 03 号同款）
UCLASS(Config = Game)
// 继承引擎游戏会话；★ 注意前缀是 A（AActor 派生），不是 U
class ALyraGameSession : public AGameSession
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraGameSession(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

// 访问修饰符 protected
protected:

	/** 覆写以禁用默认的自动登录行为 */
	virtual bool ProcessAutoLogin() override;

	// 覆写：比赛开始时的回调
	virtual void HandleMatchHasStarted() override;
	// 覆写：比赛结束时的回调
	virtual void HandleMatchHasEnded() override;
};