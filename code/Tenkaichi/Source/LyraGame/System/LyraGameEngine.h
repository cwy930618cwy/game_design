// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入游戏引擎头；UGameEngine（本类的父类）在这里
#include "Engine/GameEngine.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraGameEngine.generated.h"

// 前置声明引擎主循环接口；第 24 行的 Init 形参类型
class IEngineLoop;
// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;


// 声明为 UCLASS；★ 空括号（对比 03 号的 UCLASS(Config = Game)）
UCLASS()
// 继承引擎游戏引擎；★ 没有 LYRAGAME_API
class ULyraGameEngine : public UGameEngine
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；★ 形参带默认值 = FObjectInitializer::Get()
	ULyraGameEngine(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

// 访问修饰符 protected
protected:

	// 覆写：引擎初始化（父类做它的初始化）
	virtual void Init(IEngineLoop* InEngineLoop) override;
};