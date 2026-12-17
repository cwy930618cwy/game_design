// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入公共游戏实例头；UCommonGameInstance（本类的父类）在这里
#include "CommonGameInstance.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraGameInstance.generated.h"

// 前置声明玩家控制器；第 21 / 126 行的返回类型用到
class ALyraPlayerController;
// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;

// 声明为 UCLASS 并允许从 Game.ini 读配置；★ Config = Game（与 03 / 05 号同款）
UCLASS(Config = Game)
// ★ 全工程第一次带 LYRAGAME_API 前缀；继承公共游戏实例
class LYRAGAME_API ULyraGameInstance : public UCommonGameInstance
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ULyraGameInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 取主玩家控制器（内部把父类的 UPlayerController* Cast 成本类的 A类）
	ALyraPlayerController* GetPrimaryPlayerController() const;
// 空行里保留一个 Tab（源项目原文）
	
	// 覆写：能否加入请求的会话
	virtual bool CanJoinRequestedSession() const override;
	// 覆写：用户初始化完成的回调（带 5 个形参 —— 全工程最长签名）
	virtual void HandlerUserInitialized(const UCommonUserInfo* UserInfo, bool bSuccess, FText Error, ECommonUserPrivilege RequestedPrivilege, ECommonUserOnlineContext OnlineContext) override;

	// 覆写：网络加密令牌（客户端加入服务器时，服务器给的第一道握手）
	virtual void ReceivedNetworkEncryptionToken(const FString& EncryptionToken, const FOnEncryptionKeyResponse& Delegate) override;
	// 覆写：网络加密确认（客户端回给服务器的第二道握手）
	virtual void ReceivedNetworkEncryptionAck(const FOnEncryptionKeyResponse& Delegate) override;

// 访问修饰符 protected
protected:

	// 覆写：游戏实例初始化（注册 GAS 的初始化状态 + 绑会话委托）
	virtual void Init() override;
	// 覆写：游戏实例关闭（解绑会话委托）
	virtual void Shutdown() override;

	// 客户端切图前的回调：往 URL 里塞调试用的加密令牌
	void OnPreClientTravelToSession(FString& URL);

	/** 一个写死的加密密钥，只为试跑加密代码。这并不安全，生产环境不要用这种手法！ */
	TArray<uint8> DebugTestEncryptionKey;
};