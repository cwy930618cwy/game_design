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