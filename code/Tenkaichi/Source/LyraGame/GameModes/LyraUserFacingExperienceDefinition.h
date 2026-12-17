// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入数据资产头；UPrimaryDataAsset（本类的父类）在这里
#include "Engine/DataAsset.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraUserFacingExperienceDefinition.generated.h"

// 前置声明 FString；第 33 行的 TMap 键值类型
class FString;
// 前置声明公共会话主机请求；第 74 行的返回类型
class UCommonSession_HostSessionRequest;
// 前置声明 UObject；第 74 行的形参类型
class UObject;
// 前置声明 2D 纹理；第 49 行的 TObjectPtr 模板实参
class UTexture2D;
// 前置声明用户控件；第 53 行的 TSoftClassPtr 模板实参
class UUserWidget;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

/** 用于在 UI 中展示 Experience、并据此开启新会话的设置描述 */
// 声明为 UCLASS；★ BlueprintType（对比 01/02 号，这里没有 Const）
UCLASS(BlueprintType)
// 继承主数据资产；★ 没有 LYRAGAME_API
class ULyraUserFacingExperienceDefinition : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	/** 要加载的具体地图 */
	// BlueprintReadWrite 可读可写；EditAnywhere 到处可编辑；meta 限制允许的资产类型
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience, meta=(AllowedTypes="Map"))
	// 字段本体：地图的主资产 ID
	FPrimaryAssetId MapID;

	/** 要加载的玩法 Experience */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience, meta=(AllowedTypes="LyraExperienceDefinition"))
	// 字段本体：Experience 的主资产 ID
	FPrimaryAssetId ExperienceID;

	/** 以 URL 选项形式传给游戏的额外参数 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：额外参数字典（键 → 值）
	TMap<FString, FString> ExtraArgs;

	/** UI 上的主标题 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：主标题文本
	FText TileTitle;

	/** 副标题 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：副标题文本
	FText TileSubTitle;

	/** 完整描述 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：描述文本
	FText TileDescription;

	/** UI 上用的图标 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：2D 纹理指针
	TObjectPtr<UTexture2D> TileIcon;

	/** 加载进入（或退出）该 Experience 时显示的加载界面控件 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=LoadingScreen)
	// 字段本体：用户控件的软类指针
	TSoftClassPtr<UUserWidget> LoadingScreenWidget;

	/** 为真时，这是默认 Experience，用于快速游戏并在 UI 里优先展示 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：默认 false
	bool bIsDefaultExperience = false;

	/** 为真时，它会显示在前端的 Experience 列表里 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：默认 true
	bool bShowInFrontEnd = true;

	/** 为真时，这局游戏会被录制回放 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：默认 false
	bool bRecordReplay = false;

	/** 这个会话最多允许的玩家数 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Experience)
	// 字段本体：默认 16 人
	int32 MaxPlayerCount = 16;

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	/** 创建一个用于真正开启会话的请求对象（带上这里的设置） */
	// BlueprintCallable 可蓝图调用；BlueprintPure=false 说明它有副作用不是纯函数
	UFUNCTION(BlueprintCallable, BlueprintPure=false, meta = (WorldContext = "WorldContextObject"))
	// 返回主机请求对象；形参是世界上下文
	UCommonSession_HostSessionRequest* CreateHostingRequest(const UObject* WorldContextObject) const;
};