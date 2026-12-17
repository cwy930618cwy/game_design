// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入引擎子系统头；UEngineSubsystem（本类的父类）在这里
#include "Subsystems/EngineSubsystem.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraExperienceManager.generated.h"

/**
 * Experience 的管理器 —— 主要用于在多个 PIE 会话之间做仲裁
 */
// 声明为 UCLASS；★ MinimalAPI —— 只导出最少符号（不写 LYRAGAME_API 也能被外部看到部分）
UCLASS(MinimalAPI)
// 继承引擎子系统；★ 没有 LYRAGAME_API（用的是 MinimalAPI）
class ULyraExperienceManager : public UEngineSubsystem
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
// 编辑器专属条件编译：下面三个函数只在编辑器构建里做实事
#if WITH_EDITOR
	// 编辑器专属：PIE 开始时重置计数表（★ 单独加了 LYRAGAME_API 导出）
	LYRAGAME_API void OnPlayInEditorBegun();

	// 通知「某个插件被激活了一次」（计数 +1）
	static void NotifyOfPluginActivation(const FString PluginURL);
	// 请求「停用某个插件」（计数 -1，归零才允许停）
	static bool RequestToDeactivatePlugin(const FString PluginURL);
// 非编辑器构建：两个静态函数退化为空壳
#else
	// 空壳：什么都不做
	static void NotifyOfPluginActivation(const FString PluginURL) {}
	// 空壳：恒返回 true（允许停用）
	static bool RequestToDeactivatePlugin(const FString PluginURL) { return true; }
// 编辑器条件编译结束
#endif

// 访问修饰符 private
private:
	// 某个 GameFeature 插件的「请求次数」映射表
	// （用于 PIE 期间的「先进后出」激活管理）
	// 字段本体：插件 URL 字符串 → 请求计数
	TMap<FString, int32> GameFeaturePluginRequestCountMap;
};