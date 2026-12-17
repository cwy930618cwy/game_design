// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraWorldSettings.h"
// 引入 PlayerStart 头；APlayerStart 在这里
#include "GameFramework/PlayerStart.h"
// 引入引擎遍历工具；TActorIterator 在这里
#include "EngineUtils.h"
// 引入 UObjectToken 头；FUObjectToken 在这里
#include "Misc/UObjectToken.h"
// 引入消息日志头；FMessageLog 在这里
#include "Logging/MessageLog.h"
// 引入日志频道头；LogLyraExperience 在这里
#include "LyraLogChannels.h"
// 引入资产管理器头；UAssetManager 在这里
#include "Engine/AssetManager.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraWorldSettings)

// 构造函数：转发 ObjectInitializer 给父类
ALyraWorldSettings::ALyraWorldSettings(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 AWorldSettings
	: Super(ObjectInitializer)
{
}

// 取默认 Experience：把软类指针解析成主资产 ID
FPrimaryAssetId ALyraWorldSettings::GetDefaultGameplayExperience() const
{
	// 结果 ID（默认无效）
	FPrimaryAssetId Result;
	// 软类指针非空才解析
	if (!DefaultGameplayExperience.IsNull())
	{
		// 把软类指针转软路径，再问 AssetManager 要主资产 ID
		Result = UAssetManager::Get().GetPrimaryAssetIdForPath(DefaultGameplayExperience.ToSoftObjectPath());

		// 解析失败
		if (!Result.IsValid())
		{
			// 打错误日志（长文本，源项目原文照抄）
			UE_LOG(LogLyraExperience, Error, TEXT("%s.DefaultGameplayExperience is %s but that failed to resolve into an asset ID (you might need to add a path to the Asset Rules in your game feature plugin or project settings"),
				// 实参：本对象路径、软类指针的字符串
				*GetPathNameSafe(this), *DefaultGameplayExperience.ToString());
		}
	}
	// 返回结果（可能无效）
	return Result;
}

// 编辑器专属条件编译
#if WITH_EDITOR
// 覆写 CheckForErrors：检查地图里的 PlayerStart 是否用了 Lyra 版
void ALyraWorldSettings::CheckForErrors()
{
	// 先调父类
	Super::CheckForErrors();

	// 消息日志，分类名为 MapCheck
	FMessageLog MapCheck("MapCheck");

	// 遍历地图里所有 APlayerStart
	for (TActorIterator<APlayerStart> PlayerStartIt(GetWorld()); PlayerStartIt; ++PlayerStartIt)
	{
		// 取当前迭代到的 PlayerStart
		APlayerStart* PlayerStart = *PlayerStartIt;
		// 有效且类就是引擎原生 APlayerStart（不是子类）
		if (IsValid(PlayerStart) && PlayerStart->GetClass() == APlayerStart::StaticClass())
		{
			// 加一条警告，带对象链接与文本
			MapCheck.Warning()
				// 第 1 个 token：对象引用
				->AddToken(FUObjectToken::Create(PlayerStart))
				// 第 2 个 token：说明文本
				->AddToken(FTextToken::Create(FText::FromString("is a normal APlayerStart, replace with ALyraPlayerStart.")));
		}
	}

	//@TODO: 确保这个软对象路径真的能转成主资产 ID（比如不要指向未扫描目录里的 Experience）
}
// 编辑器专属条件编译结束
#endif