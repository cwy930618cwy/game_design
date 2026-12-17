# 09 — `GameModes\LyraGameMode.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraGameMode.h`（**85 行**）+ `.cpp`（**522 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraGameMode.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 9 轮 —— S08 代码量最大的一轮**（`.h` 85 + `.cpp` 522 = **607 行**）。
> ⚠️ **`.h` 第 72 行 `protected:` 行尾有一个 Tab**；**`.cpp` 有 6 处「空白行里带 Tab」**（源项目原文）。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraGameMode.h`（85 行代码 / 130 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入模块化游戏模式头；AModularGameModeBase（本类的父类）在这里
#include "ModularGameMode.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraGameMode.generated.h"

// 前置声明 Actor；第 52 行的返回类型
class AActor;
// 前置声明控制器；第 64 / 67 / 73 行等的形参
class AController;
// 前置声明游戏模式基类；第 27 行的委托参数
class AGameModeBase;
// 前置声明 Pawn；第 49 行的返回类型
class APawn;
// 前置声明玩家控制器；第 51 / 54 行的形参
class APlayerController;
// 前置声明 UClass；第 48 行的返回类型
class UClass;
// 前置声明 Experience 定义；第 73 行的形参
class ULyraExperienceDefinition;
// 前置声明 Pawn 配置数据；第 44 行的返回类型
class ULyraPawnData;
// 前置声明 UObject；★ 本文件其实用不到
class UObject;
// 前置结构 FFrame；★ 本文件其实用不到
struct FFrame;
// 前置结构 FPrimaryAssetId；★ 用 struct 前置声明一个结构体
struct FPrimaryAssetId;
// 前置声明枚举 ECommonSessionOnlineMode（带底层类型 uint8）
enum class ECommonSessionOnlineMode : uint8;

/**
 * 登录后事件：玩家或机器人加入游戏时触发，也包括无缝与非无缝切换地图之后
 *
 * 这是在玩家完成初始化之后调用的
 */
// 声明两参数的多播委托（/*GameMode*/ 与 /*NewPlayer*/ 是参数名注释，保留）
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnLyraGameModePlayerInitialized, AGameModeBase* /*GameMode*/, AController* /*NewPlayer*/);

/**
 * ALyraGameMode
 *
 *	本项目使用的基础游戏模式类。
 */
// 声明为 UCLASS；★ Config = Game + Meta = (ShortTooltip = ...)
UCLASS(Config = Game, Meta = (ShortTooltip = "The base game mode class used by this project."))
// 继承模块化游戏模式；★ 没有 LYRAGAME_API
class ALyraGameMode : public AModularGameModeBase
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ALyraGameMode(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 蓝图可调用：取某个控制器对应的 Pawn 数据
	UFUNCTION(BlueprintCallable, Category = "Lyra|Pawn")
	// 返回 Pawn 数据的指针（可能为空）
	const ULyraPawnData* GetPawnDataForController(const AController* InController) const;

	//~AGameModeBase 接口
	// 覆写：游戏初始化
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	// 覆写：取默认 Pawn 类（带 _Implementation 的蓝图实现函数）
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;
	// 覆写：在指定变换处生成默认 Pawn
	virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;
	// 覆写：是否在出生点生成
	virtual bool ShouldSpawnAtStartSpot(AController* Player) override;
	// 覆写：开始处理新玩家
	virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;
	// 覆写：选择出生点
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
	// 覆写：结束玩家重启
	virtual void FinishRestartPlayer(AController* NewPlayer, const FRotator& StartRotation) override;
	// 覆写：玩家能否重启
	virtual bool PlayerCanRestart_Implementation(APlayerController* Player) override;
	// 覆写：游戏状态初始化
	virtual void InitGameState() override;
	// 覆写：更新玩家出生点
	virtual bool UpdatePlayerStartSpot(AController* Player, const FString& Portal, FString& OutErrorMessage) override;
	// 覆写：通用玩家初始化
	virtual void GenericPlayerInitialization(AController* NewPlayer) override;
	// 覆写：重启玩家失败
	virtual void FailedToRestartPlayer(AController* NewPlayer) override;
	//~AGameModeBase 接口结束

	// 下一帧重启（重生）指定的玩家或机器人
	// - 如果 bForceReset 为 true，本帧就会重置控制器（丢弃当前附身的 Pawn，如果有）
	UFUNCTION(BlueprintCallable)
	// 形参：控制器 + bForceReset 默认 false
	void RequestPlayerRestartNextFrame(AController* Controller, bool bForceReset = false);

	// PlayerCanRestart 的通用版：玩家和机器人控制器都能用
	virtual bool ControllerCanRestart(AController* Controller);

	// 玩家初始化时调用的委托（上面描述过，行尾有一个空格）
	FOnLyraGameModePlayerInitialized OnGameModePlayerInitialized;

// 访问修饰符 protected（行尾有一个 Tab —— 源项目原文）
protected:	
	// Experience 加载完成回调
	void OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience);
	// 是否已加载 Experience
	bool IsExperienceLoaded() const;

	// 比赛分配（ExperienceId）已确定时调用
	void OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource);

	// 如果没人指定 Experience，就自己判断该用哪个
	void HandleMatchAssignmentIfNotExpectingOne();

	// 尝试专用服务器登录
	bool TryDedicatedServerLogin();
	// 启动专用服务器的对局
	void HostDedicatedServerMatch(ECommonSessionOnlineMode OnlineMode);

	// 反射标记：蓝图/动态委托用
	UFUNCTION()
	// 专用服务器用户登录完成的回调
	void OnUserInitializedForDedicatedServer(const UCommonUserInfo* UserInfo, bool bSuccess, FText Error, ECommonUserPrivilege RequestedPrivilege, ECommonUserOnlineContext OnlineContext);
};
```

---

## 二、`LyraGameMode.cpp`（522 行代码 / 733 行含注释）

```cpp

// 版权声明：Epic Games 保留所有权利
// 引入自己的头文件
#include "LyraGameMode.h"
// 引入资产数据头；FAssetData 在这里
#include "AssetRegistry/AssetData.h"
// 引入游戏实例头；UGameInstance 在这里
#include "Engine/GameInstance.h"
// 引入世界头；UWorld 在这里
#include "Engine/World.h"
// 引入日志频道头；LogLyra 与 LogLyraExperience 在这里
#include "LyraLogChannels.h"
// 引入命令行头；FParse::Value / FCommandLine 在这里
#include "Misc/CommandLine.h"
// 引入 Lyra 资产管理器头（S07 第 3 轮已建）
#include "System/LyraAssetManager.h"
// 引入游戏状态头（S08 第 8 轮已建）
#include "LyraGameState.h"
// 引入游戏会话头（S07 第 5 轮已建）
#include "System/LyraGameSession.h"
// 引入玩家控制器头（S12 才建）
#include "Player/LyraPlayerController.h"
// 引入机器人控制器头（S12 才建）
#include "Player/LyraPlayerBotController.h"
// 引入玩家状态头（S12 才建）
#include "Player/LyraPlayerState.h"
// 引入角色头（S11 才建）
#include "Character/LyraCharacter.h"
// 引入 HUD 头（S18 才建）
#include "UI/LyraHUD.h"
// 引入 Pawn 扩展组件头（S11 才建）
#include "Character/LyraPawnExtensionComponent.h"
// 引入 Pawn 配置数据头（S06 第 5 轮已建）
#include "Character/LyraPawnData.h"
// 引入世界设置头（S08 第 7 轮已建）
#include "GameModes/LyraWorldSettings.h"
// 引入 Experience 定义头（S08 第 1 轮已建）
#include "GameModes/LyraExperienceDefinition.h"
// 引入 Experience 管理器组件头（S08 第 5 轮已建）
#include "GameModes/LyraExperienceManagerComponent.h"
// 引入面向用户的 Experience 定义头（S08 第 3 轮已建）
#include "GameModes/LyraUserFacingExperienceDefinition.h"
// 引入游戏静态工具头；UGameplayStatics 在这里
#include "Kismet/GameplayStatics.h"
// 引入开发者设置头（S06 相关）
#include "Development/LyraDeveloperSettings.h"
// 引入玩家出生点管理器组件头（S12 才建）
#include "Player/LyraPlayerSpawningManagerComponent.h"
// 引入公共用户子系统头；UCommonUserSubsystem 在这里（CommonUser 插件）
#include "CommonUserSubsystem.h"
// 引入公共会话子系统头；UCommonSessionSubsystem 在这里
#include "CommonSessionSubsystem.h"
// 引入定时器管理器头；SetTimerForNextTick 需要
#include "TimerManager.h"
// 引入地图设置头；UGameMapsSettings 在这里
#include "GameMapsSettings.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameMode)

// 构造函数：给 7 个类属性指定 Lyra 版本的类
ALyraGameMode::ALyraGameMode(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 AModularGameModeBase
	: Super(ObjectInitializer)
{
	// 游戏状态类
	GameStateClass = ALyraGameState::StaticClass();
	// 游戏会话类
	GameSessionClass = ALyraGameSession::StaticClass();
	// 玩家控制器类
	PlayerControllerClass = ALyraPlayerController::StaticClass();
	// 回放旁观者控制器类
	ReplaySpectatorPlayerControllerClass = ALyraReplayPlayerController::StaticClass();
	// 玩家状态类
	PlayerStateClass = ALyraPlayerState::StaticClass();
	// 默认 Pawn 类
	DefaultPawnClass = ALyraCharacter::StaticClass();
	// HUD 类
	HUDClass = ALyraHUD::StaticClass();
}

// 取某个控制器的 Pawn 数据：先看玩家状态，再看 Experience，最后看 AssetManager
const ULyraPawnData* ALyraGameMode::GetPawnDataForController(const AController* InController) const
{
	// 看看玩家状态上是否已经设了 Pawn 数据
	if (InController != nullptr)
	{
		// 从控制器取 Lyra 版玩家状态
		if (const ALyraPlayerState* LyraPS = InController->GetPlayerState<ALyraPlayerState>())
		{
			// 取玩家状态上的 Pawn 数据
			if (const ULyraPawnData* PawnData = LyraPS->GetPawnData<ULyraPawnData>())
			{
				// 有就直接返回
				return PawnData;
			}
		}
	}

	// 没有的话，退回当前 Experience 的默认值
	check(GameState);
	// 在游戏状态上找 Experience 管理器组件
	ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
	// 组件必须存在
	check(ExperienceComponent);

	// Experience 已加载完毕
	if (ExperienceComponent->IsExperienceLoaded())
	{
		// 取当前 Experience
		const ULyraExperienceDefinition* Experience = ExperienceComponent->GetCurrentExperienceChecked();
		// Experience 上配了默认 Pawn 数据
		if (Experience->DefaultPawnData != nullptr)
		{
			// 用它
			return Experience->DefaultPawnData;
		}

		// Experience 已加载但还是没有 Pawn 数据，先退回资产管理器给的默认值
		return ULyraAssetManager::Get().GetDefaultPawnData();
	}

	// Experience 还没加载完，暂时没有 Pawn 数据可取
	return nullptr;
}

// 覆写 InitGame：父类初始化后，下一帧去判断用哪个 Experience
void ALyraGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	// 先调父类
	Super::InitGame(MapName, Options, ErrorMessage);

	// 等下一帧，给启动设置一点初始化时间
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ThisClass::HandleMatchAssignmentIfNotExpectingOne);
}

// 确定比赛用哪个 Experience（按优先级从高到低逐级判定）
void ALyraGameMode::HandleMatchAssignmentIfNotExpectingOne()
{
	// 待确定的 Experience ID
	FPrimaryAssetId ExperienceId;
	// 这个 ID 的来源说明（日志用）
	FString ExperienceIdSource;


	// 优先级顺序（高者胜）
	//  - 匹配系统分配（如果有）
	//  - URL 选项覆盖
	//  - 开发者设置（仅 PIE）
	//  - 命令行覆盖
	//  - 世界设置
	//  - 专用服务器
	//  - 默认 Experience
	// 取世界
	UWorld* World = GetWorld();

	// 1. URL 选项里有 Experience
	if (!ExperienceId.IsValid() && UGameplayStatics::HasOption(OptionsString, TEXT("Experience")))
	{
		// 从 OptionsString 解析出 Experience 值
		const FString ExperienceFromOptions = UGameplayStatics::ParseOption(OptionsString, TEXT("Experience"));
		// 拼出主资产 ID（类型 = Experience 定义类的类名）
		ExperienceId = FPrimaryAssetId(FPrimaryAssetType(ULyraExperienceDefinition::StaticClass()->GetFName()), FName(*ExperienceFromOptions));
		// 来源标记
		ExperienceIdSource = TEXT("OptionsString");
	}

	// 2. 编辑器里：开发者设置里的覆盖值
	if (!ExperienceId.IsValid() && World->IsPlayInEditor())
	{
		// 取开发者设置的 Experience 覆盖值
		ExperienceId = GetDefault<ULyraDeveloperSettings>()->ExperienceOverride;
		// 来源标记
		ExperienceIdSource = TEXT("DeveloperSettings");
	}

	// 看看命令行是否指定了 Experience
	if (!ExperienceId.IsValid())
	{
		// 命令行解析结果
		FString ExperienceFromCommandLine;
		// 解析 -Experience=xxx
		if (FParse::Value(FCommandLine::Get(), TEXT("Experience="), ExperienceFromCommandLine))
		{
			// 先按「类型:名字」格式解析
			ExperienceId = FPrimaryAssetId::ParseTypeAndName(ExperienceFromCommandLine);
			// 解析不出类型
			if (!ExperienceId.PrimaryAssetType.IsValid())
			{
				// 就当作只有名字，类型用 Experience 定义类名
				ExperienceId = FPrimaryAssetId(FPrimaryAssetType(ULyraExperienceDefinition::StaticClass()->GetFName()), FName(*ExperienceFromCommandLine));
			}
			// 来源标记
			ExperienceIdSource = TEXT("CommandLine");
		}
	}

	// 看看世界设置里有没有默认 Experience
	if (!ExperienceId.IsValid())
	{
		// 把世界设置 Cast 成 Lyra 版
		if (ALyraWorldSettings* TypedWorldSettings = Cast<ALyraWorldSettings>(GetWorldSettings()))
		{
			// 取地图上配的默认 Experience
			ExperienceId = TypedWorldSettings->GetDefaultGameplayExperience();
			// 来源标记
			ExperienceIdSource = TEXT("WorldSettings");
		}
	}

	// 取资产管理器单例
	ULyraAssetManager& AssetManager = ULyraAssetManager::Get();
	// 占位用的资产数据（只是给 out 参数用）
	FAssetData Dummy;
	// ID 有效、但资产管理器里查不到这个主资产
	if (ExperienceId.IsValid() && !AssetManager.GetPrimaryAssetData(ExperienceId, /*out*/ Dummy))
	{
		// 打错误日志，然后回退到默认
		UE_LOG(LogLyraExperience, Error, TEXT("EXPERIENCE: Wanted to use %s but couldn't find it, falling back to the default)"), *ExperienceId.ToString());
		// 清空 ID
		ExperienceId = FPrimaryAssetId();
	}

	// 最后兜底：用默认 Experience
	if (!ExperienceId.IsValid())
	{
		// 看看是不是专用服务器（是的话就去登录）
		if (TryDedicatedServerLogin())
		{
			// 这会开始以专用服务器身份开服
			return;
		}

		//@TODO: 把这个改成从配置里读之类的
		ExperienceId = FPrimaryAssetId(FPrimaryAssetType("LyraExperienceDefinition"), FName("B_LyraDefaultExperience"));
		// 来源标记
		ExperienceIdSource = TEXT("Default");
	}

	// 通知「比赛分配已确定」
	OnMatchAssignmentGiven(ExperienceId, ExperienceIdSource);
}

// 尝试以专用服务器身份登录
bool ALyraGameMode::TryDedicatedServerLogin()
{
	// 一些基础代码：注册成活跃的专用服务器，实际游戏里会大改
	FString DefaultMap = UGameMapsSettings::GetGameDefaultMap();
	// 取世界
	UWorld* World = GetWorld();
	// 取游戏实例
	UGameInstance* GameInstance = GetGameInstance();
	// 游戏实例、世界都在，且是专用服务器，且当前地图就是默认地图
	if (GameInstance && World && World->GetNetMode() == NM_DedicatedServer && World->URL.Map == DefaultMap)
	{
		// 只在专用服务器的默认地图上才注册
		UCommonUserSubsystem* UserSubsystem = GameInstance->GetSubsystem<UCommonUserSubsystem>();

		// 专用服务器可能需要做在线登录
		UserSubsystem->OnUserInitializeComplete.AddDynamic(this, &ALyraGameMode::OnUserInitializedForDedicatedServer);

		// 专用服务器上没有本地用户，但索引 0 表示默认平台用户（由在线登录代码处理）
		if (!UserSubsystem->TryToLoginForOnlinePlay(0))
		{
			// 登录发起失败 → 直接按失败回调一次
			OnUserInitializedForDedicatedServer(nullptr, false, FText(), ECommonUserPrivilege::CanPlayOnline, ECommonUserOnlineContext::Default);
		}

		// 已经处理
		return true;
	}

	// 不是专用服务器默认地图
	return false;
}

// 专用服务器开对局
void ALyraGameMode::HostDedicatedServerMatch(ECommonSessionOnlineMode OnlineMode)
{
	// 主资产类型 = 面向用户的 Experience 定义类名
	FPrimaryAssetType UserExperienceType = ULyraUserFacingExperienceDefinition::StaticClass()->GetFName();
	
	// 找出要加载哪个 UserFacingExperience
	FPrimaryAssetId UserExperienceId;
	// 命令行解析结果
	FString UserExperienceFromCommandLine;
	// 命令行带 -UserExperience= 或 -Playlist=
	if (FParse::Value(FCommandLine::Get(), TEXT("UserExperience="), UserExperienceFromCommandLine) ||
		// 或者命令行带 -Playlist=
		FParse::Value(FCommandLine::Get(), TEXT("Playlist="), UserExperienceFromCommandLine))
	{
		// 按「类型:名字」解析
		UserExperienceId = FPrimaryAssetId::ParseTypeAndName(UserExperienceFromCommandLine);
		// 类型无效就只用名字
		if (!UserExperienceId.PrimaryAssetType.IsValid())
		{
			// 用 UserExperienceType 作类型
			UserExperienceId = FPrimaryAssetId(FPrimaryAssetType(UserExperienceType), FName(*UserExperienceFromCommandLine));
		}
	}

	// 搜索匹配的 Experience；专用服务器启动时强制加载它们是没问题的
	ULyraAssetManager& AssetManager = ULyraAssetManager::Get();
	// 按类型加载所有主资产，拿句柄
	TSharedPtr<FStreamableHandle> Handle = AssetManager.LoadPrimaryAssetsWithType(UserExperienceType);
	// 句柄有效就等它加载完
	if (ensure(Handle.IsValid()))
	{
		// 阻塞等待完成
		Handle->WaitUntilComplete();
	}

	// 已加载的所有 UserFacingExperience 对象
	TArray<UObject*> UserExperiences;
	// 取指定类型的主资产对象列表
	AssetManager.GetPrimaryAssetObjectList(UserExperienceType, UserExperiences);
	// 找到的匹配项
	ULyraUserFacingExperienceDefinition* FoundExperience = nullptr;
	// 默认项（bIsDefaultExperience）
	ULyraUserFacingExperienceDefinition* DefaultExperience = nullptr;

	// 遍历所有 UserFacingExperience
	for (UObject* Object : UserExperiences)
	{
		// Cast 成 UserFacingExperience
		ULyraUserFacingExperienceDefinition* UserExperience = Cast<ULyraUserFacingExperienceDefinition>(Object);
		// 必须 Cast 成功
		if (ensure(UserExperience))
		{
			// 主资产 ID 匹配
			if (UserExperience->GetPrimaryAssetId() == UserExperienceId)
			{
				// 记下并跳出
				FoundExperience = UserExperience;
				// 跳出循环
				break;
			}
			
			// 是默认项且还没记过
			if (UserExperience->bIsDefaultExperience && DefaultExperience == nullptr)
			{
				// 记下默认项
				DefaultExperience = UserExperience;
			}
		}
	}

	// 没找到指定的 → 退回默认项
	if (FoundExperience == nullptr)
	{
		// 退回默认项
		FoundExperience = DefaultExperience;
	}
	
	// 取游戏实例
	UGameInstance* GameInstance = GetGameInstance();
	// 找到 Experience 且游戏实例存在
	if (ensure(FoundExperience && GameInstance))
	{
		// 真正去开一局
		UCommonSession_HostSessionRequest* HostRequest = FoundExperience->CreateHostingRequest(this);
		// 请求对象必须有效
		if (ensure(HostRequest))
		{
			// 设置在线模式
			HostRequest->OnlineMode = OnlineMode;


			// TODO 覆盖其它参数？
			// 取公共会话子系统
			UCommonSessionSubsystem* SessionSubsystem = GameInstance->GetSubsystem<UCommonSessionSubsystem>();
			// 开会话
			SessionSubsystem->HostSession(nullptr, HostRequest);
			
			// 地图切换会由它处理
		}
	}

}

// 专用服务器用户登录完成的回调
void ALyraGameMode::OnUserInitializedForDedicatedServer(const UCommonUserInfo* UserInfo, bool bSuccess, FText Error, ECommonUserPrivilege RequestedPrivilege, ECommonUserOnlineContext OnlineContext)
{
	// 取游戏实例
	UGameInstance* GameInstance = GetGameInstance();
	// 游戏实例存在
	if (GameInstance)
	{
		// 解绑
		UCommonUserSubsystem* UserSubsystem = GameInstance->GetSubsystem<UCommonUserSubsystem>();
		// 解绑动态委托
		UserSubsystem->OnUserInitializeComplete.RemoveDynamic(this, &ALyraGameMode::OnUserInitializedForDedicatedServer);

		// 专用服务器不需要用户登录，但有些在线子系统期望有
		if (bSuccess && ensure(UserInfo))
		{
			// 打日志：登录成功
			UE_LOG(LogLyraExperience, Log, TEXT("Dedicated server user login succeeded for id %s, starting online server"), *UserInfo->GetNetId().ToString());
		}
			// 否则
		else
		{
			// 打日志：登录失败但也继续开服
			UE_LOG(LogLyraExperience, Log, TEXT("Dedicated server user login unsuccessful, starting online server as login is not required"));
		}
		
		// 开始开服
		HostDedicatedServerMatch(ECommonSessionOnlineMode::Online);
	}
}

// 比赛分配已确定：把 Experience ID 告诉 Experience 管理器组件
void ALyraGameMode::OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource)
{
	// ID 有效
	if (ExperienceId.IsValid())
	{
		// 打日志：识别到 Experience
		UE_LOG(LogLyraExperience, Log, TEXT("Identified experience %s (Source: %s)"), *ExperienceId.ToString(), *ExperienceIdSource);

		// 在游戏状态上找 Experience 管理器组件
		ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
		// 组件必须存在
		check(ExperienceComponent);
		// 让组件开始加载这个 Experience
		ExperienceComponent->SetCurrentExperience(ExperienceId);
	}
			// 否则
	else
	{
		// ID 无效 → 打错误日志（加载界面会一直卡着）
		UE_LOG(LogLyraExperience, Error, TEXT("Failed to identify experience, loading screen will stay up forever"));
	}
}

// Experience 加载完成回调：把已经在场的玩家控制器生成 Pawn
void ALyraGameMode::OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience)
{
	// 生成所有已附身的玩家
	//@TODO: 这里只处理了「玩家」控制器，但 GetDefaultPawnClassForController_Implementation 里跳过了所有控制器
	// GetDefaultPawnClassForController_Implementation 可能本来就只会对玩家调用
	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		// Cast 成玩家控制器
		APlayerController* PC = Cast<APlayerController>(*Iterator);
		// 控制器有效且还没有 Pawn
		if ((PC != nullptr) && (PC->GetPawn() == nullptr))
		{
			// 允许重启
			if (PlayerCanRestart(PC))
			{
				// 重启玩家（生成 Pawn）
				RestartPlayer(PC);
			}
		}
	}
}

// 是否已加载 Experience
bool ALyraGameMode::IsExperienceLoaded() const
{
	// 游戏状态必须存在
	check(GameState);
	// 找 Experience 管理器组件
	ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
	// 组件必须存在
	check(ExperienceComponent);

	// 问组件是否已加载
	return ExperienceComponent->IsExperienceLoaded();
}

// 覆写 GetDefaultPawnClassForController_Implementation：按 PawnData 取类
UClass* ALyraGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	// 取这个控制器的 Pawn 数据
	if (const ULyraPawnData* PawnData = GetPawnDataForController(InController))
	{
		// PawnData 里配了 Pawn 类
		if (PawnData->PawnClass)
		{
			// 返回它
			return PawnData->PawnClass;
		}
	}

	// 否则走父类默认
	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

// 覆写 SpawnDefaultPawnAtTransform_Implementation：生成 Pawn 并设 PawnData
APawn* ALyraGameMode::SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform)
{
	// 生成参数
	FActorSpawnParameters SpawnInfo;
	// 发起者
	SpawnInfo.Instigator = GetInstigator();
	// 临时标记：绝不把默认玩家 Pawn 存进地图
	SpawnInfo.ObjectFlags |= RF_Transient;	// Never save the default player pawns into a map.
	// 延迟构造（先生成再 FinishSpawning）
	SpawnInfo.bDeferConstruction = true;

	// 取要生成的 Pawn 类
	if (UClass* PawnClass = GetDefaultPawnClassForController(NewPlayer))
	{
		// 生成 Pawn
		if (APawn* SpawnedPawn = GetWorld()->SpawnActor<APawn>(PawnClass, SpawnTransform, SpawnInfo))
		{
			// 找 Pawn 上的扩展组件
			if (ULyraPawnExtensionComponent* PawnExtComp = ULyraPawnExtensionComponent::FindPawnExtensionComponent(SpawnedPawn))
			{
				// 取这个控制器的 Pawn 数据
				if (const ULyraPawnData* PawnData = GetPawnDataForController(NewPlayer))
				{
					// 设到扩展组件上
					PawnExtComp->SetPawnData(PawnData);
				}
			// 否则
				else
				{
					// 取不到 → 打错误日志
					UE_LOG(LogLyra, Error, TEXT("Game mode was unable to set PawnData on the spawned pawn [%s]."), *GetNameSafe(SpawnedPawn));
				}
			}

			// 完成生成
			SpawnedPawn->FinishSpawning(SpawnTransform);

			// 返回生成的 Pawn
			return SpawnedPawn;
		}
			// 否则
		else
		{
			// 生成失败 → 打错误日志
			UE_LOG(LogLyra, Error, TEXT("Game mode was unable to spawn Pawn of class [%s] at [%s]."), *GetNameSafe(PawnClass), *SpawnTransform.ToHumanReadableString());
		}
	}
			// 否则
	else
	{
		// 没有 Pawn 类 → 打错误日志
		UE_LOG(LogLyra, Error, TEXT("Game mode was unable to spawn Pawn due to NULL pawn class."));
	}

	// 失败返回空
	return nullptr;
}

// 覆写 ShouldSpawnAtStartSpot：恒返回 false（不用出生点，改用出生点管理组件）
bool ALyraGameMode::ShouldSpawnAtStartSpot(AController* Player)
{
	// 我们永远不想用出生点，总是用出生点管理组件
	return false;
}

// 覆写 HandleStartingNewPlayer_Implementation：等 Experience 加载完再开始
void ALyraGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
	// 把「开始新玩家」延后到 Experience 加载完
	// （在此之前登录的玩家会由 OnExperienceLoaded 来启动）
	if (IsExperienceLoaded())
	{
		// 已加载 → 走父类
		Super::HandleStartingNewPlayer_Implementation(NewPlayer);
	}
}

// 覆写 ChoosePlayerStart_Implementation：交给出生点管理组件选
AActor* ALyraGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	// 游戏状态上有出生点管理组件
	if (ULyraPlayerSpawningManagerComponent* PlayerSpawningComponent = GameState->FindComponentByClass<ULyraPlayerSpawningManagerComponent>())
	{
		// 让组件来选
		return PlayerSpawningComponent->ChoosePlayerStart(Player);
	}
	
	// 否则走父类
	return Super::ChoosePlayerStart_Implementation(Player);
}

// 覆写 FinishRestartPlayer：先通知出生点管理组件，再走父类
void ALyraGameMode::FinishRestartPlayer(AController* NewPlayer, const FRotator& StartRotation)
{
	// 出生点管理组件存在
	if (ULyraPlayerSpawningManagerComponent* PlayerSpawningComponent = GameState->FindComponentByClass<ULyraPlayerSpawningManagerComponent>())
	{
		// 组件收尾
		PlayerSpawningComponent->FinishRestartPlayer(NewPlayer, StartRotation);
	}

	// 父类收尾
	Super::FinishRestartPlayer(NewPlayer, StartRotation);
}

// 覆写 PlayerCanRestart_Implementation：转调 ControllerCanRestart
bool ALyraGameMode::PlayerCanRestart_Implementation(APlayerController* Player)
{
	// 直接用通用版
	return ControllerCanRestart(Player);
}

// PlayerCanRestart 的通用版（玩家与机器人控制器都能用）
bool ALyraGameMode::ControllerCanRestart(AController* Controller)
{
	// 是玩家控制器
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{	
		// 父类说不能重启
		if (!Super::PlayerCanRestart_Implementation(PC))
		{
			// 不能
			return false;
		}
	}
			// 否则
	else
	{
		// 机器人版：父类 PlayerCanRestart_Implementation 的判断
		if ((Controller == nullptr) || Controller->IsPendingKillPending())
		{
			// 空或待销毁 → 不能
			return false;
		}
	}

	// 游戏状态上有出生点管理组件
	if (ULyraPlayerSpawningManagerComponent* PlayerSpawningComponent = GameState->FindComponentByClass<ULyraPlayerSpawningManagerComponent>())
	{
		// 问它能不能重启
		return PlayerSpawningComponent->ControllerCanRestart(Controller);
	}

	// 默认能
	return true;
}

// 覆写 InitGameState：注册「Experience 加载完成」回调
void ALyraGameMode::InitGameState()
{
	// 先调父类
	Super::InitGameState();

	// 监听 Experience 加载完成
	ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
	// 组件必须存在
	check(ExperienceComponent);
	// 注册回调（加载完调 OnExperienceLoaded）
	ExperienceComponent->CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
}

// 覆写 GenericPlayerInitialization：广播玩家初始化委托
void ALyraGameMode::GenericPlayerInitialization(AController* NewPlayer)
{
	// 先调父类
	Super::GenericPlayerInitialization(NewPlayer);

	// 广播「玩家初始化」委托
	OnGameModePlayerInitialized.Broadcast(this, NewPlayer);
}

// 下一帧重启指定控制器
void ALyraGameMode::RequestPlayerRestartNextFrame(AController* Controller, bool bForceReset)
{
	// 要强制重置且控制器非空
	if (bForceReset && (Controller != nullptr))
	{
		// 重置控制器
		Controller->Reset();
	}

	// 是玩家控制器
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		// 下一帧调它的 ServerRestartPlayer_Implementation
		GetWorldTimerManager().SetTimerForNextTick(PC, &APlayerController::ServerRestartPlayer_Implementation);
	}
	// 是 Lyra 机器人控制器
	else if (ALyraPlayerBotController* BotController = Cast<ALyraPlayerBotController>(Controller))
	{
		// 下一帧调它的 ServerRestartController
		GetWorldTimerManager().SetTimerForNextTick(BotController, &ALyraPlayerBotController::ServerRestartController);
	}
}

// 覆写 UpdatePlayerStartSpot：什么都不做，直接返回 true
bool ALyraGameMode::UpdatePlayerStartSpot(AController* Player, const FString& Portal, FString& OutErrorMessage)
{
	// 什么都不做，等 PostLogin 时再真正生成玩家
	// 现在做任何事都没好处，像队伍分配这样的系统还没跑呢
	return true;
}

// 覆写 FailedToRestartPlayer：失败了就下一帧重试（有限度）
void ALyraGameMode::FailedToRestartPlayer(AController* NewPlayer)
{
	// 先调父类
	Super::FailedToRestartPlayer(NewPlayer);

	// 如果生成了 Pawn 但失败了，就再试一次（*注意*先检查是否真有 Pawn 类，别无限重试）
	if (UClass* PawnClass = GetDefaultPawnClassForController(NewPlayer))
	{
		// Cast 成玩家控制器
		if (APlayerController* NewPC = Cast<APlayerController>(NewPlayer))
		{
			// 是玩家就别无限循环，也许情况变了、不能再重启，那就别试了
			if (PlayerCanRestart(NewPC))
			{
				// 下一帧重试（不强制重置）
				RequestPlayerRestartNextFrame(NewPlayer, false);			
			}
			// 否则
			else
			{
				// 不能重启 → 打 Verbose 日志
				UE_LOG(LogLyra, Verbose, TEXT("FailedToRestartPlayer(%s) and PlayerCanRestart returned false, so we're not going to try again."), *GetPathNameSafe(NewPlayer));
			}
		}
			// 否则
		else
		{
			// 非玩家（机器人）→ 下一帧重试
			RequestPlayerRestartNextFrame(NewPlayer, false);
		}
	}
			// 否则
	else
	{
		// 没有 Pawn 类 → 放弃
		UE_LOG(LogLyra, Verbose, TEXT("FailedToRestartPlayer(%s) but there's no pawn class so giving up."), *GetPathNameSafe(NewPlayer));
	}
}
```
---

## 本段新元素

### ① `UCLASS(Config = Game, Meta = (ShortTooltip = "..."))`（`.h` 第 34 行）★

```cpp
UCLASS(Config = Game, Meta = (ShortTooltip = "The base game mode class used by this project."))
class ALyraGameMode : public AModularGameModeBase
```

```text
★ 全工程第一次出现「UCLASS 里带 Meta=(ShortTooltip=...)」

├─ `Config = Game`：与 S07 03 号 / S07 05 号 / S08 08 号同款
├─ `Meta = (ShortTooltip = "...")`：编辑器的类选择框里显示的短提示
├─ ★ 注意写的是 `Meta`（大 M）不是 `meta`；等号两边有空格
└─ ★ 没有 LYRAGAME_API
```

### ② `enum class ECommonSessionOnlineMode : uint8;`（`.h` 第 20 行）★

```cpp
enum class ECommonSessionOnlineMode : uint8;
```

```text
★ 全工程第一次「前置声明一个枚举（带底层类型）」

├─ 平时前置声明只能写 class/struct；**枚举可以带 `: uint8` 前置声明**
├─ 目的：第 81 行的 `HostDedicatedServerMatch(ECommonSessionOnlineMode OnlineMode)` 只用了它做形参
├─ ★ 完整的枚举定义在 CommonSession 插件的 `CommonSessionSubsystem.h` 里（.cpp 第 27 行 include）
└─ ★ 不带 `: uint8` 的前置声明是编译不过的 —— 必须带上底层类型
```

### ③ `DECLARE_MULTICAST_DELEGATE_TwoParams` 写在文件作用域（`.h` 第 27 行）★

```cpp
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnLyraGameModePlayerInitialized, AGameModeBase* /*GameMode*/, AController* /*NewPlayer*/);
```

```text
★ 与 S08 05 号（OneParam）同款，只是参数变 2 个

├─ 参数 1：`AGameModeBase* /*GameMode*/`（注释保留）
├─ 参数 2：`AController* /*NewPlayer*/`
├─ 成员：`.h` 第 70 行 `FOnLyraGameModePlayerInitialized OnGameModePlayerInitialized;`
├─ 广播：`.cpp` 第 466 行 `OnGameModePlayerInitialized.Broadcast(this, NewPlayer);`
└─ ★ 注意 .h 第 69 行注释行尾有一个空格（源项目原文）
```

### ④ 构造函数里给 7 个类属性赋值（`.cpp` 第 33~43 行）★

```cpp
GameStateClass = ALyraGameState::StaticClass();
GameSessionClass = ALyraGameSession::StaticClass();
PlayerControllerClass = ALyraPlayerController::StaticClass();
ReplaySpectatorPlayerControllerClass = ALyraReplayPlayerController::StaticClass();
PlayerStateClass = ALyraPlayerState::StaticClass();
DefaultPawnClass = ALyraCharacter::StaticClass();
HUDClass = ALyraHUD::StaticClass();
```

```text
★ AGameModeBase 的 7 个「类属性」，全部换成 Lyra 版本：

| 属性 | 值 | 建在哪 |
|---|---|---|
| `GameStateClass` | `ALyraGameState` | S08 第 8 轮 |
| `GameSessionClass` | `ALyraGameSession` | S07 第 5 轮 |
| `PlayerControllerClass` | `ALyraPlayerController` | S12 |
| `ReplaySpectatorPlayerControllerClass` | `ALyraReplayPlayerController` | S12 |
| `PlayerStateClass` | `ALyraPlayerState` | S12 |
| `DefaultPawnClass` | `ALyraCharacter` | S11 |
| `HUDClass` | `ALyraHUD` | S18 |

├─ ★ 这 7 个类里只有前两个本轮已建 —— 其它都是**悬空**（S11 / S12 / S18 才建）
└─ `.cpp` 第 12~17 行的 include 也因此全是悬空 include
```

### ⑤ `FPrimaryAssetId` 的三种构造（`.cpp` 107 / 123 / 126 / 160 行）

```cpp
ExperienceId = FPrimaryAssetId(FPrimaryAssetType(ULyraExperienceDefinition::StaticClass()->GetFName()), FName(*ExperienceFromOptions));
...
ExperienceId = FPrimaryAssetId::ParseTypeAndName(ExperienceFromCommandLine);
...
ExperienceId = FPrimaryAssetId(FPrimaryAssetType("LyraExperienceDefinition"), FName("B_LyraDefaultExperience"));
```

```text
├─ 第 107 行：类型用类名 + 名字来自 Options 字符串
├─ 123 行：`ParseTypeAndName` 按「类型:名字」格式解析
├─ 126 行：类型无效时退化成「只用名字」
└─ 160 行：硬编码默认值 `B_LyraDefaultExperience`（`//@TODO` 注释说要改成配置）
```

### ⑥ 优先级链（`.cpp` 88~165）★ 本文件核心

```text
HandleMatchAssignmentIfNotExpectingOne()
  ├─ 1. OptionsString 里的 Experience（URL 选项，最优先）
  ├─ 2. DeveloperSettings 的 ExperienceOverride（仅 PIE）
  ├─ 3. 命令行 `-Experience=xxx`
  ├─ 4. WorldSettings 的 DefaultGameplayExperience（S08 07 号）
  ├─ 5. 校验：AssetManager.GetPrimaryAssetData 查不到就清空 + 打错误
  ├─ 6. TryDedicatedServerLogin() → 是专用服务器就直接 return
  └─ 7. 兜底：B_LyraDefaultExperience
  └─ OnMatchAssignmentGiven(ExperienceId, ExperienceIdSource)
```

```cpp
// 入口：InitGame 里下一帧才调用
GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ThisClass::HandleMatchAssignmentIfNotExpectingOne);
```

★ 注意 `SetTimerForNextTick(this, &ThisClass::...)` 的 **两个形参形式**（不是 `SetTimerForNextTick(Delegate)`）—— 与 S08 06 号的单形参写法不同。

### ⑦ `TryDedicatedServerLogin` / `HostDedicatedServerMatch` / `OnUserInitializedForDedicatedServer`（`.cpp` 167~287）

```cpp
// 注册专用服务器登录回调（AddDynamic 绑 UFUNCTION）
UserSubsystem->OnUserInitializeComplete.AddDynamic(this, &ALyraGameMode::OnUserInitializedForDedicatedServer);
// 登录回调里解绑
UserSubsystem->OnUserInitializeComplete.RemoveDynamic(this, &ALyraGameMode::OnUserInitializedForDedicatedServer);
```

```text
├─ ★ **`AddDynamic` / `RemoveDynamic`**（区别于普通 delegate 的 `AddUObject` / `RemoveAll`）
│   —— 因为 `OnUserInitializeComplete` 是 **DYNAMIC 多播委托**（带 UFUNCTION 回调）
├─ 回调函数在 `.h` 第 83 行带 `UFUNCTION()`（必需：AddDynamic 只能绑 UFUNCTION）
├─ 条件：`GameInstance && World && World->GetNetMode() == NM_DedicatedServer && World->URL.Map == DefaultMap`
├─ `HostDedicatedServerMatch`：按类型加载 UserFacingExperience → 找匹配项 → `CreateHostingRequest` → `HostSession`
└─ ★ `Handle->WaitUntilComplete();`（无实参版，对比 S07 03 号的 `WaitUntilComplete(0.0f, false)`）
```

### ⑧ `ControllerCanRestart` / `PlayerCanRestart_Implementation`（`.cpp` 421~450）

```cpp
bool ALyraGameMode::PlayerCanRestart_Implementation(APlayerController* Player)
{
	return ControllerCanRestart(Player);
}
```

```text
├─ PlayerCanRestart_Implementation 只转调通用版 ControllerCanRestart
├─ ControllerCanRestart 里：
│   ├─ 是玩家控制器 → 问 `Super::PlayerCanRestart_Implementation(PC)`
│   ├─ 否则（机器人）→ 判 `Controller == nullptr || Controller->IsPendingKillPending()`
│   └─ 再问 `ULyraPlayerSpawningManagerComponent::ControllerCanRestart(Controller)`
└─ ★ `IsPendingKillPending()`（不是 `IsValid()`）
```

### ⑨ 出生点交给 `ULyraPlayerSpawningManagerComponent`（`.cpp` 403 / 413 / 444）

```cpp
if (ULyraPlayerSpawningManagerComponent* PlayerSpawningComponent = GameState->FindComponentByClass<ULyraPlayerSpawningManagerComponent>())
{
	return PlayerSpawningComponent->ChoosePlayerStart(Player);
}
```

```text
├─ 三个函数都先找 `ULyraPlayerSpawningManagerComponent`（挂在 GameState 上）
├─ 找不到 → 退回 `Super::...`
├─ `ShouldSpawnAtStartSpot` 恒返回 false（注释：永远不用 start spot）
└─ ★ 这个组件 S12 才建（`.cpp` 第 25 行 include）
```

### ⑩ `SpawnDefaultPawnAtTransform_Implementation`（`.cpp` 345~383）

```cpp
FActorSpawnParameters SpawnInfo;
SpawnInfo.Instigator = GetInstigator();
SpawnInfo.ObjectFlags |= RF_Transient;	// Never save the default player pawns into a map.
SpawnInfo.bDeferConstruction = true;
```

```text
├─ `FActorSpawnParameters`（第一次出现）
├─ `RF_Transient` 标志：不把默认 Pawn 存进地图
├─ `bDeferConstruction = true` → 先生成，设好 PawnData 再 `FinishSpawning(SpawnTransform)`
├─ 用 `ULyraPawnExtensionComponent::FindPawnExtensionComponent(SpawnedPawn)` 找扩展组件并 `SetPawnData`
└─ ★ `SpawnInfo.ObjectFlags |= RF_Transient;` 这一行行尾有 Tab + 英文注释（源项目原文）
```

### ⑪ `GetWorldTimerManager()`（`.cpp` 478 / 482）

```cpp
GetWorldTimerManager().SetTimerForNextTick(PC, &APlayerController::ServerRestartPlayer_Implementation);
...
GetWorldTimerManager().SetTimerForNextTick(BotController, &ALyraPlayerBotController::ServerRestartController);
```

```text
├─ 对比 `.cpp` 第 85 行用的是 `GetWorld()->GetTimerManager()`（带括号的写法）
├─ 478 / 482 行用 `GetWorldTimerManager()`（父类提供的便捷版）
└─ ★ 两种写法并存 —— 源项目原文，照抄
```

### ⑫ `FConstPlayerControllerIterator`（`.cpp` 第 310 行）

```cpp
for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
```

```text
├─ 遍历世界里的所有玩家控制器（只读迭代器）
├─ 与 S08 07 号的 `TActorIterator<APlayerStart>` 是两种不同的遍历方式
└─ 循环体里 `Cast<APlayerController>(*Iterator)`
```

### ⑬ `FParse::Value` / `FCommandLine::Get()`（`.cpp` 第 121 / 200 / 201 行）

```cpp
if (FParse::Value(FCommandLine::Get(), TEXT("Experience="), ExperienceFromCommandLine))
```

```text
├─ 解析命令行参数 `-Experience=xxx`（注意带等号）
├─ 同理 200 / 201 行解析 `-UserExperience=` 与 `-Playlist=`
└─ 返回 bool：命令行里有没有这个参数
```

### ⑭ `UWorld::IsPlayInEditor()`（`.cpp` 第 111 行）

```cpp
if (!ExperienceId.IsValid() && World->IsPlayInEditor())
```

- 判是不是 PIE（编辑器内运行）

### ⑮ `.h` 第 72 行行尾 Tab + `.cpp` 6 处「空白行带 Tab」

```text
.h 第 72 行：`protected:\t`   ← 行尾一个 Tab
.cpp 空白行里带 Tab 的 6 处（源文件行号）：196 / 233 / 245 / 259 / 284 / 407
.cpp 行尾带 Tab 的 3 处（源文件行号）：349 / 456 / 506
```

★ 这些空白字符是源项目原文，注释版原样保留（照抄别「格式化」掉）。

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 85 行 / 含注释 130 行 |
| `.cpp` 行数 | 代码 522 行 / 含注释 733 行 |
| `.h` 第 20 行 | `enum class ECommonSessionOnlineMode : uint8;` —— **前置声明枚举带底层类型** |
| `.h` 第 27 行 | `DECLARE_MULTICAST_DELEGATE_TwoParams(FOnLyraGameModePlayerInitialized, AGameModeBase* /*GameMode*/, AController* /*NewPlayer*/);` |
| `.h` 第 34 行 | `UCLASS(Config = Game, Meta = (ShortTooltip = "The base game mode class used by this project."))` ★ `Meta` 大写 M |
| `.h` 第 35 行 | `class ALyraGameMode : public AModularGameModeBase` —— 无 `LYRAGAME_API` |
| `.h` 第 41 行 | 构造函数带默认值 `= FObjectInitializer::Get()` |
| `.h` 第 47~58 行 | 12 个 `AGameModeBase` override（其中 4 个带 `_Implementation`） |
| `.h` **第 72 行** | `protected:` **行尾有一个 Tab** |
| `.h` 第 69 行 | 注释行行尾有一个**空格**（源项目原文） |
| `.cpp` 第 36~42 行 | 7 个类属性赋值（`GameStateClass` … `HUDClass`） |
| `.cpp` 第 85 行 | `SetTimerForNextTick(this, &ThisClass::HandleMatchAssignmentIfNotExpectingOne)` —— **两形参** |
| `.cpp` 第 88~165 行 | `HandleMatchAssignmentIfNotExpectingOne` 优先级链（Options → DevSettings → 命令行 → WorldSettings → 兜底） |
| `.cpp` 第 179 / 273 行 | `AddDynamic` / `RemoveDynamic`（DYNAMIC 委托） |
| `.cpp` 第 215 行 | `Handle->WaitUntilComplete();` —— **无实参** |
| `.cpp` 第 310 行 | `FConstPlayerControllerIterator` |
| `.cpp` 第 349 行 | `SpawnInfo.ObjectFlags |= RF_Transient;`（行尾有 Tab + 英文注释） |
| `.cpp` 第 478 / 482 行 | `GetWorldTimerManager().SetTimerForNextTick(...)`（对比 85 行 `GetWorld()->GetTimerManager()`） |
| `.cpp` 第 121 / 200 / 201 行 | `FParse::Value(FCommandLine::Get(), TEXT("...="), ...)` |
| `.cpp` 第 111 行 | `World->IsPlayInEditor()` |
| `.cpp` 源文件 196 / 233 / 245 / 259 / 284 / 407 行 | **空白行里带 Tab**（注释版原样保留） |
| `.cpp` 源文件 349 / 456 / 506 行 | **行尾带 Tab**（注释版原样保留） |

---

## 依赖分析（都是悬空 include，照抄）

| `.cpp` 行 | include | 什么时候有 |
|---|---|---|
| 12 | `Player/LyraPlayerController.h` | S12 |
| 13 | `Player/LyraPlayerBotController.h` | S12 |
| 14 | `Player/LyraPlayerState.h` | S12 |
| 15 | `Character/LyraCharacter.h` | S11 |
| 16 | `UI/LyraHUD.h` | S18 |
| 17 | `Character/LyraPawnExtensionComponent.h` | S11 |
| 25 | `Player/LyraPlayerSpawningManagerComponent.h` | S12 |

> ⚠️ 这 7 个 include 全是**无条件 include** → 本轮 `.cpp` 现在编不过，等 S11 / S12 / S18 补齐。

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraGameMode.h:1-85`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraGameMode.cpp:1-522`
- `AModularGameModeBase`：`ModularGameMode.h`（S01 插件）
- `UGameplayStatics`：`Kismet/GameplayStatics.h`
- `UCommonUserSubsystem` / `UCommonSessionSubsystem`：CommonUser / CommonSession 插件
- `ALyraWorldSettings`：S08 第 7 轮；`ULyraExperienceManagerComponent`：S08 第 5 轮；`ULyraUserFacingExperienceDefinition`：S08 第 3 轮