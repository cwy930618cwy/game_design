// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraUserFacingExperienceDefinition.h"
// 引入公共会话子系统头；UCommonSessionSubsystem 与 UCommonSession_HostSessionRequest 在这里
#include "CommonSessionSubsystem.h"
// 引入字符串容器头；FString 需要
#include "Containers/UnrealString.h"
// 引入名字类型头；FPrimaryAssetName 等需要
#include "UObject/NameTypes.h"
// 引入游戏实例头；UGameInstance 需要
#include "Engine/GameInstance.h"
// 引入引擎头；GEngine 需要
#include "Engine/Engine.h"
// 引入回放子系统头；ULyraReplaySubsystem 在这里
#include "Replays/LyraReplaySubsystem.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraUserFacingExperienceDefinition)

// 创建主机会话请求：把本资产的配置填进 UCommonSession_HostSessionRequest
UCommonSession_HostSessionRequest* ULyraUserFacingExperienceDefinition::CreateHostingRequest(const UObject* WorldContextObject) const
{
	// 取 Experience 的主资产名（转成字符串）
	const FString ExperienceName = ExperienceID.PrimaryAssetName.ToString();
	// 取本资产自己的主资产名（转成字符串）
	const FString UserFacingExperienceName = GetPrimaryAssetId().PrimaryAssetName.ToString();

	// 从世界上下文取世界（失败返回 nullptr）
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
	// 世界有效才取游戏实例，否则空
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	// 结果请求对象，默认空
	UCommonSession_HostSessionRequest* Result = nullptr;
// 空行里保留一个 Tab（源项目原文）
	
	// 游戏实例有效且能取到会话子系统时才走子系统
	if (UCommonSessionSubsystem* Subsystem = GameInstance ? GameInstance->GetSubsystem<UCommonSessionSubsystem>() : nullptr)
	{
		// 让子系统创建在线主机会话请求
		Result = Subsystem->CreateOnlineHostSessionRequest();
	}

	// 子系统没拿到结果
	if (!Result)
	{
		// 没法用子系统就自己造一个
		Result = NewObject<UCommonSession_HostSessionRequest>();
		// 在线模式设为 Online
		Result->OnlineMode = ECommonSessionOnlineMode::Online;
		// 使用大厅
		Result->bUseLobbies = true;
	}
	// 把地图 ID 填进去
	Result->MapID = MapID;
	// 把对外广告用的模式名填成 UserFacingExperienceName
	Result->ModeNameForAdvertisement = UserFacingExperienceName;
	// 把额外参数拷过去
	Result->ExtraArgs = ExtraArgs;
	// 额外参数里再加一项 Experience → ExperienceName
	Result->ExtraArgs.Add(TEXT("Experience"), ExperienceName);
	// 填入最大玩家数
	Result->MaxPlayerCount = MaxPlayerCount;

	// 平台支持回放时才考虑录制
	if (ULyraReplaySubsystem::DoesPlatformSupportReplays())
	{
		// 本资产要求录制
		if (bRecordReplay)
		{
			// ExtraArgs 加一项 DemoRec（值为空字符串）
			Result->ExtraArgs.Add(TEXT("DemoRec"), FString());
		}
	}

	// 返回请求对象
	return Result;
}