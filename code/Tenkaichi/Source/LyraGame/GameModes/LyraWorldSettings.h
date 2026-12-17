// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入世界设置头；AWorldSettings（本类的父类）在这里
#include "GameFramework/WorldSettings.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraWorldSettings.generated.h"

// 前置声明 Experience 定义；第 33 行的 TSoftClassPtr 模板实参
class ULyraExperienceDefinition;

/**
 * 默认的世界设置对象，主要用来设置「在这张地图上玩时默认用哪个玩法 Experience」
 */
// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承世界设置；★ 带 LYRAGAME_API（对比 S07 06 号的 ULyraGameInstance 也是带宏）
class LYRAGAME_API ALyraWorldSettings : public AWorldSettings
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；★ 只有形参没有默认值（对比其它轮的 = FObjectInitializer::Get()）
	ALyraWorldSettings(const FObjectInitializer& ObjectInitializer);

// 编辑器专属条件编译（CheckForErrors 只在编辑器有）
#if WITH_EDITOR
	// 覆写：编辑器里检查地图错误（找没用 Lyra 版 PlayerStart 的情况）
	virtual void CheckForErrors() override;
// 编辑器专属条件编译结束
#endif

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	// 返回服务器打开本图时默认要用的 Experience（若没被面向用户的 Experience 覆盖）
	FPrimaryAssetId GetDefaultGameplayExperience() const;

// 访问修饰符 protected
protected:
	// 服务器打开本图时默认要用的 Experience（若没被面向用户的 Experience 覆盖）
	UPROPERTY(EditDefaultsOnly, Category=GameMode)
	// 字段本体：Experience 类的软类指针（延迟加载）
	TSoftClassPtr<ULyraExperienceDefinition> DefaultGameplayExperience;

// 访问修饰符 public（第三次出现 —— 源项目原文）
public:

// 仅编辑器数据条件编译（ForceStandaloneNetMode 只在编辑器数据里）
#if WITH_EDITORONLY_DATA
	// 本关卡是否属于前端或其它独立体验？
	// 打开时，编辑器里点 Play 会把网络模式强制成 Standalone
	UPROPERTY(EditDefaultsOnly, Category=PIE)
	// 字段本体：默认 false
	bool ForceStandaloneNetMode = false;
// 仅编辑器数据条件编译结束
#endif
};