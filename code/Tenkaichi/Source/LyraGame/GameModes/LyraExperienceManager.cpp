// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraExperienceManager.h"
// 引入带 GameModes/ 前缀的同名头（★ 源项目原文，重复 include 了同一个头）
#include "GameModes/LyraExperienceManager.h"
// 引入引擎头；GEngine 需要
#include "Engine/Engine.h"
// 引入子系统集合头；子系统注册需要
#include "Subsystems/SubsystemCollection.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraExperienceManager)

// 编辑器专属条件编译：整个 .cpp 的实现都只在编辑器里编译
#if WITH_EDITOR

// 编辑器专属：PIE 开始时重置计数表
void ULyraExperienceManager::OnPlayInEditorBegun()
{
	// 断言表是空的（上一次 PIE 应该已经清干净）
	ensure(GameFeaturePluginRequestCountMap.IsEmpty());
	// 保险起见再清一次
	GameFeaturePluginRequestCountMap.Empty();
}

// 通知「某个插件被激活了一次」
void ULyraExperienceManager::NotifyOfPluginActivation(const FString PluginURL)
{
	// 只在编辑器里生效（游戏运行时不计数）
	if (GIsEditor)
	{
		// 取引擎子系统实例
		ULyraExperienceManager* ExperienceManagerSubsystem = GEngine->GetEngineSubsystem<ULyraExperienceManager>();
		// 必须存在
		check(ExperienceManagerSubsystem);

		// 记录请求这个插件的次数（同一插件可被多次请求，并发请求总是允许的）
		int32& Count = ExperienceManagerSubsystem->GameFeaturePluginRequestCountMap.FindOrAdd(PluginURL);
		// 计数 +1
		++Count;
	}
}

// 请求「停用某个插件」
bool ULyraExperienceManager::RequestToDeactivatePlugin(const FString PluginURL)
{
	// 只在编辑器里生效
	if (GIsEditor)
	{
		// 取引擎子系统实例
		ULyraExperienceManager* ExperienceManagerSubsystem = GEngine->GetEngineSubsystem<ULyraExperienceManager>();
		// 必须存在
		check(ExperienceManagerSubsystem);

		// 只有最后一个请求者才能真的停用插件
		int32& Count = ExperienceManagerSubsystem->GameFeaturePluginRequestCountMap.FindChecked(PluginURL);
		// 计数 -1
		--Count;

		// 归零 → 可以停用
		if (Count == 0)
		{
			// 从映射表里删掉这一项
			ExperienceManagerSubsystem->GameFeaturePluginRequestCountMap.Remove(PluginURL);
			// 允许停用
			return true;
		}

		// 还有别的请求者 → 不允许停用
		return false;
	}

	// 非编辑器 → 总是允许
	return true;
}

// 编辑器专属条件编译结束
#endif