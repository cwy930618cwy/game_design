# 06 — `System\LyraGameInstance.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameInstance.h`（**38 行**）+ `.cpp`（**338 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameInstance.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S07 第 6 轮 —— S07 收尾**（`.h` 38 + `.cpp` 338 = **376 行**，S07 最长的一轮）。
> ⚠️ **`.h` 第 22 行是一个 Tab 的空行**（`'\t'`）—— 源项目原文。
> ⚠️ **`.h` 第 13 行首次出现 `LYRAGAME_API` 宏**。
> ⚠️ **`.cpp` 第 22~80 行是一个巨大的 `namespace Lyra`**（三个 cvar + 一个 DTLS 测试命令）。
> ⚠️ **`.cpp` 有 4 组条件编译**（`UE_WITH_DTLS` / `!UE_BUILD_SHIPPING`）。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraGameInstance.h`（38 行代码 / 58 行含注释）

```cpp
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
```

---

## 二、`LyraGameInstance.cpp`（338 行代码 / 487 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraGameInstance.h"

// 引入公共会话子系统头；UCommonSessionSubsystem 在这里
#include "CommonSessionSubsystem.h"
// 引入公共用户子系统头；UCommonUserInfo / ECommonUserPrivilege 等在这里
#include "CommonUserSubsystem.h"
// 引入框架组件管理器头；UGameFrameworkComponentManager 在这里
#include "Components/GameFrameworkComponentManager.h"
// 引入控制台管理器头；FAutoConsoleVariableRef 在这里
#include "HAL/IConsoleManager.h"
// 引入游戏标签头；LyraGameplayTags 命名空间在这里
#include "LyraGameplayTags.h"
// 引入玩家控制器头；ALyraPlayerController 完整定义在这里
#include "Player/LyraPlayerController.h"
// 引入本地玩家头；ULyraLocalPlayer 在这里
#include "Player/LyraLocalPlayer.h"
// 引入玩家状态头；APlayerState 在这里
#include "GameFramework/PlayerState.h"

// DTLS 编译开关：只有打开了 UE_WITH_DTLS 才编译下面三行
#if UE_WITH_DTLS
// 引入 DTLS 证书存储头
#include "DTLSCertStore.h"
// 引入 DTLS 处理组件头
#include "DTLSHandlerComponent.h"
// 引入文件辅助头；FFileHelper 需要
#include "Misc/FileHelper.h"
// DTLS 条件编译结束
#endif // UE_WITH_DTLS

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameInstance)

// 命名空间 Lyra：放本文件专用的 cvar 与调试命令
namespace Lyra
{
	// 调试开关：是否在加入服务器时发送加密令牌
	static bool bTestEncryption = false;
	// 注册控制台变量 Lyra.TestEncryption（绑定到上面的 bool）
	static FAutoConsoleVariableRef CVarLyraTestEncryption(
		// 变量名
		TEXT("Lyra.TestEncryption"),
		// 绑定的变量
		bTestEncryption,
		// 帮助文本
		TEXT("If true, clients will send an encryption token with their request to join the server and attempt to encrypt the connection using a debug key. This is NOT SECURE and for demonstration purposes only."),
		// 标志位：默认
		ECVF_Default);

// DTLS 编译开关
#if UE_WITH_DTLS
	// 是否走 DTLS 加密
	static bool bUseDTLSEncryption = false;
	// 注册控制台变量 Lyra.UseDTLSEncryption
	static FAutoConsoleVariableRef CVarLyraUseDTLSEncryption(
		// 变量名
		TEXT("Lyra.UseDTLSEncryption"),
		// 绑定的变量
		bUseDTLSEncryption,
		// 帮助文本
		TEXT("Set to true if using Lyra.TestEncryption and the DTLS packet handler."),
		// 标志位
		ECVF_Default);

	/* 用于在同一设备的多个游戏实例上测试（桌面构建） */
	// 是否测试 DTLS 指纹（每个连接生成唯一证书）
	static bool bTestDTLSFingerprint = false;
	// 注册控制台变量 Lyra.TestDTLSFingerprint
	static FAutoConsoleVariableRef CVarLyraTestDTLSFingerprint(
		// 变量名
		TEXT("Lyra.TestDTLSFingerprint"),
		// 绑定的变量
		bTestDTLSFingerprint,
		// 帮助文本
		TEXT("If true and using DTLS encryption, generate unique cert per connection and fingerprint will be written to file to simulate passing through an online service."),
		// 标志位
		ECVF_Default);

// 非发布版才编译下面的测试命令
#if !UE_BUILD_SHIPPING
	// 注册控制台命令 GenerateDTLSCertificate（带世界与参数的版本）
	static FAutoConsoleCommandWithWorldAndArgs CmdGenerateDTLSCertificate(
		// 命令名
		TEXT("GenerateDTLSCertificate"),
		// 帮助文本
		TEXT("Generate a DTLS self-signed certificate for testing and export to PEM."),
		// 回调：lambda（两个形参：参数数组、世界）
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& InArgs, UWorld* InWorld)
			{
				// 必须恰好一个参数（证书名）
				if (InArgs.Num() == 1)
				{
					// 取第 1 个参数当证书名
					const FString& CertName = InArgs[0];

					// 有效期 365 天
					FTimespan CertExpire = FTimespan::FromDays(365);
					// 用证书存储创建一张证书
					TSharedPtr<FDTLSCertificate> Cert = FDTLSCertStore::Get().CreateCert(CertExpire, CertName);
					// 创建成功
					if (Cert.IsValid())
					{
						// 拼出导出路径：<项目Content>/DTLS/<名字>.pem
						const FString CertPath = FPaths::ProjectContentDir() / TEXT("DTLS") / FPaths::MakeValidFileName(FString::Printf(TEXT("%s.pem"), *CertName));

						// 导出失败就打错误日志
						if (!Cert->ExportCertificate(CertPath))
						{
							// 错误日志
							UE_LOG(LogTemp, Error, TEXT("GenerateDTLSCertificate: Failed to export certificate."));
						}
					}
					// 创建失败
					else
					{
						// 错误日志
						UE_LOG(LogTemp, Error, TEXT("GenerateDTLSCertificate: Failed to generate certificate."));
					}
				}
				// 参数个数不对
				else
				{
					// 错误日志
					UE_LOG(LogTemp, Error, TEXT("GenerateDTLSCertificate: Invalid argument(s)."));
				}
			// lambda 结束，控制台命令注册完成
			}));
// 非发布版条件编译结束
#endif // UE_BUILD_SHIPPING
// DTLS 条件编译结束
#endif // UE_WITH_DTLS
};

// 构造函数：转发 ObjectInitializer 给父类
ULyraGameInstance::ULyraGameInstance(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 UCommonGameInstance
	: Super(ObjectInitializer)
{
}

// 覆写 Init：注册 4 个初始化状态 + 填调试密钥 + 绑会话委托
void ULyraGameInstance::Init()
{
	// 先调父类
	Super::Init();

	// 注册我们自定义的初始化状态
	UGameFrameworkComponentManager* ComponentManager = GetSubsystem<UGameFrameworkComponentManager>(this);

	// 组件管理器必须存在（ensure 失败打日志）
	if (ensure(ComponentManager))
	{
		// 注册状态 1：Spawned（没有前置状态）
		ComponentManager->RegisterInitState(LyraGameplayTags::InitState_Spawned, false, FGameplayTag());
		// 注册状态 2：DataAvailable（前置 = Spawned）
		ComponentManager->RegisterInitState(LyraGameplayTags::InitState_DataAvailable, false, LyraGameplayTags::InitState_Spawned);
		// 注册状态 3：DataInitialized（前置 = DataAvailable）
		ComponentManager->RegisterInitState(LyraGameplayTags::InitState_DataInitialized, false, LyraGameplayTags::InitState_DataAvailable);
		// 注册状态 4：GameplayReady（前置 = DataInitialized）
		ComponentManager->RegisterInitState(LyraGameplayTags::InitState_GameplayReady, false, LyraGameplayTags::InitState_DataInitialized);
	}

	// 用固定值初始化调试密钥（AES256 需要 32 字节）；这并不安全，仅示例
	DebugTestEncryptionKey.SetNum(32);

	// 逐字节填充 0..31
	for (int32 i = 0; i < DebugTestEncryptionKey.Num(); ++i)
	{
		// 第 i 个字节填 i
		DebugTestEncryptionKey[i] = uint8(i);
	}

	// 取公共会话子系统
	if (UCommonSessionSubsystem* SessionSubsystem = GetSubsystem<UCommonSessionSubsystem>())
	{
		// 监听「客户端切图前」事件
		SessionSubsystem->OnPreClientTravelEvent.AddUObject(this, &ULyraGameInstance::OnPreClientTravelToSession);
	}
}

// 覆写 Shutdown：解绑会话委托，再调父类
void ULyraGameInstance::Shutdown()
{
	// 取公共会话子系统
	if (UCommonSessionSubsystem* SessionSubsystem = GetSubsystem<UCommonSessionSubsystem>())
	{
		// 解绑本对象的所有监听
		SessionSubsystem->OnPreClientTravelEvent.RemoveAll(this);
	}

	// 最后调父类
	Super::Shutdown();
}

// 取主玩家控制器：父类给 UPlayerController*，这里 Cast 成本类
ALyraPlayerController* ULyraGameInstance::GetPrimaryPlayerController() const
{
	// 父类 GetPrimaryPlayerController(false) 后 Cast
	return Cast<ALyraPlayerController>(Super::GetPrimaryPlayerController(false));
}

// 覆写 CanJoinRequestedSession：目前恒 true
bool ULyraGameInstance::CanJoinRequestedSession() const
{
	// 暂定第一版：永远返回 true
	// 以后会补上玩家状态的检查
	if (!Super::CanJoinRequestedSession())
	{
		// 父类说不行就不行
		return false;
	}
	// 父类说行 → 行
	return true;
}

// 覆写 HandlerUserInitialized：登录成功后让本地玩家读设置
void ULyraGameInstance::HandlerUserInitialized(const UCommonUserInfo* UserInfo, bool bSuccess, FText Error, ECommonUserPrivilege RequestedPrivilege, ECommonUserOnlineContext OnlineContext)
{
	// 先调父类
	Super::HandlerUserInitialized(UserInfo, bSuccess, Error, RequestedPrivilege, OnlineContext);

	// 登录成功 → 通知本地玩家加载设置
	if (bSuccess && ensure(UserInfo))
	{
		// 按下标取本地玩家并 Cast
		ULyraLocalPlayer* LocalPlayer = Cast<ULyraLocalPlayer>(GetLocalPlayerByIndex(UserInfo->LocalPlayerIndex));

		// 专用服务器上的用户没有本地玩家
		if (LocalPlayer)
		{
			// 加载本地玩家设置
			LocalPlayer->LoadSharedSettingsFromDisk();
		}
	}
}

// 覆写 ReceivedNetworkEncryptionToken：服务器发加密令牌
void ULyraGameInstance::ReceivedNetworkEncryptionToken(const FString& EncryptionToken, const FOnEncryptionKeyResponse& Delegate)
{
	// 这是一个用写死密钥演示加密的简单实现
	// 完整实现里，密钥应当从安全渠道取（比如 HTTPS 的 Web 服务）——
	// 可以在这个函数里异步取，取到后调传进来的 Delegate 即可。
	// EncryptionToken 的内容由用户自定，通常包含用户 ID / 会话 ID 之类可用于生成唯一密钥的信息

	// 默认结果：失败，说明「未知的加密失败」
	FEncryptionKeyResponse Response(EEncryptionResponse::Failure, TEXT("Unknown encryption failure"));

	// 令牌为空
	if (EncryptionToken.IsEmpty())
	{
		// 令牌无效
		Response.Response = EEncryptionResponse::InvalidToken;
		// 错误说明
		Response.ErrorMsg = TEXT("Encryption token is empty.");
	}
	// 令牌不为空
	else
	{
// DTLS 编译开关
#if UE_WITH_DTLS
		// 走 DTLS 加密
		if (Lyra::bUseDTLSEncryption)
		{
			// 证书句柄
			TSharedPtr<FDTLSCertificate> Cert;

			// 是否按测试指纹走
			if (Lyra::bTestDTLSFingerprint)
			{
				// 用这个标识生成服务器证书，再把指纹发出去
				FTimespan CertExpire = FTimespan::FromHours(4);
				// 创建证书
				Cert = FDTLSCertStore::Get().CreateCert(CertExpire, EncryptionToken);
			}
			// 从磁盘加载证书（仅测试用，生产别这样）
			else
			{
				// 证书路径：<项目Content>/DTLS/LyraTest.pem
				const FString CertPath = FPaths::ProjectContentDir() / TEXT("DTLS") / TEXT("LyraTest.pem");

				// 先按标识查已导入的证书
				Cert = FDTLSCertStore::Get().GetCert(EncryptionToken);

				// 没查到就从磁盘导入
				if (!Cert.IsValid())
				{
					// 导入证书
					Cert = FDTLSCertStore::Get().ImportCert(CertPath, EncryptionToken);
				}
			}

			// 拿到证书
			if (Cert.IsValid())
			{
				// 测试指纹模式
				if (Lyra::bTestDTLSFingerprint)
				{
					// 指纹本应发给安全的 Web 服务做发现
					// 这里为了本地测试直接写文件
					TArrayView<const uint8> Fingerprint = Cert->GetFingerprint();

					// 调试文件路径：<Saved>/DTLS/<令牌>_server.txt
					FString DebugFile = FPaths::Combine(*FPaths::ProjectSavedDir(), TEXT("DTLS")) / FPaths::MakeValidFileName(EncryptionToken) + TEXT("_server.txt");

					// 指纹转成十六进制字符串
					FString FingerprintStr = BytesToHex(Fingerprint.GetData(), Fingerprint.Num());
					// 写进调试文件
					FFileHelper::SaveStringToFile(FingerprintStr, *DebugFile);
				}

				// 服务器目前只需要标识
				Response.EncryptionData.Identifier = EncryptionToken;
				// 用调试密钥
				Response.EncryptionData.Key = DebugTestEncryptionKey;

				// 标成功
				Response.Response = EEncryptionResponse::Success;
			}
			// 没证书
			else
			{
				// 失败
				Response.Response = EEncryptionResponse::Failure;
				// 错误说明
				Response.ErrorMsg = TEXT("Unable to obtain certificate.");
			}
		}
		// 不走 DTLS
		else
// DTLS 条件编译结束
#endif // UE_WITH_DTLS
		{
			// 直接用调试密钥
			Response.Response = EEncryptionResponse::Success;
			// 填密钥
			Response.EncryptionData.Key = DebugTestEncryptionKey;
		}
	}

	// 把结果回报给回调
	Delegate.ExecuteIfBound(Response);
}

// 覆写 ReceivedNetworkEncryptionAck：客户端回加密确认
void ULyraGameInstance::ReceivedNetworkEncryptionAck(const FOnEncryptionKeyResponse& Delegate)
{
	// 这是一个用写死密钥演示加密的简单实现
	// 完整实现里，密钥应当从安全渠道取（比如 HTTPS 的 Web 服务）——
	// 可以在这个函数里异步取，取到后调传进来的 Delegate 即可

	// 结果对象（默认构造）
	FEncryptionKeyResponse Response;

// DTLS 编译开关
#if UE_WITH_DTLS
	// 走 DTLS
	if (Lyra::bUseDTLSEncryption)
	{
		// 默认失败
		Response.Response = EEncryptionResponse::Failure;

		// 取第一个本地玩家控制器
		APlayerController* const PlayerController = GetFirstLocalPlayerController();

		// 控制器 / PlayerState / 唯一 ID 都有效才继续
		if (PlayerController && PlayerController->PlayerState && PlayerController->PlayerState->GetUniqueId().IsValid())
		{
			// 取唯一 ID
			const FUniqueNetIdRepl& PlayerUniqueId = PlayerController->PlayerState->GetUniqueId();

			// 理想情况下令牌应当直接传进来，而不是重建一遍
			const FString EncryptionToken = PlayerUniqueId.ToString();

			// 填标识
			Response.EncryptionData.Identifier = EncryptionToken;

			// 服务器指纹应当从安全服务拉
			if (Lyra::bTestDTLSFingerprint)
			{
				// 这里为了测试……
				FString DebugFile = FPaths::Combine(*FPaths::ProjectSavedDir(), TEXT("DTLS")) / FPaths::MakeValidFileName(EncryptionToken) + TEXT("_server.txt");
				// 读回指纹文本
				FString FingerprintStr;
				// 读文件
				FFileHelper::LoadFileToString(FingerprintStr, *DebugFile);

				// 按文本长度的一半预留字节数组
				Response.EncryptionData.Fingerprint.AddUninitialized(FingerprintStr.Len() / 2);
				// 十六进制转字节
				HexToBytes(FingerprintStr, Response.EncryptionData.Fingerprint.GetData());
			}
			// 从磁盘读证书取指纹（测试用）
			else
			{
				// 从磁盘读证书取指纹；生产应从安全服务取
				const FString CertPath = FPaths::ProjectContentDir() / TEXT("DTLS") / TEXT("LyraTest.pem");

				// 先按标识查
				TSharedPtr<FDTLSCertificate> Cert = FDTLSCertStore::Get().GetCert(EncryptionToken);
				// 没查到就导入
				if (!Cert.IsValid())
				{
					// 导入证书
					Cert = FDTLSCertStore::Get().ImportCert(CertPath, EncryptionToken);
				}

				// 有证书
				if (Cert.IsValid())
				{
					// 取指纹
					TArrayView<const uint8> Fingerprint = Cert->GetFingerprint();

					// 存进响应
					Response.EncryptionData.Fingerprint = Fingerprint;
				}
				// 没证书
				else
				{
					// 失败
					Response.Response = EEncryptionResponse::Failure;
					// 错误说明
					Response.ErrorMsg = TEXT("Unable to obtain certificate.");
				}
			}

			// 填调试密钥
			Response.EncryptionData.Key = DebugTestEncryptionKey;

			// 标成功
			Response.Response = EEncryptionResponse::Success;
		}
	}
	// 不走 DTLS
	else
// DTLS 条件编译结束
#endif // UE_WITH_DTLS
	{
		// 成功
		Response.Response = EEncryptionResponse::Success;
		// 填调试密钥
		Response.EncryptionData.Key = DebugTestEncryptionKey;
	}

	// 把结果回报给回调
	Delegate.ExecuteIfBound(Response);
}

// 客户端切图前的回调：往 URL 里塞调试用的加密令牌
void ULyraGameInstance::OnPreClientTravelToSession(FString& URL)
{
	// 需要时才加调试加密令牌
	if (Lyra::bTestEncryption)
	{
// DTLS 编译开关
#if UE_WITH_DTLS
		// 走 DTLS → 用玩家唯一 ID 当令牌
		if (Lyra::bUseDTLSEncryption)
		{
			// 取第一个本地玩家控制器
			APlayerController* const PlayerController = GetFirstLocalPlayerController();

			// 控制器 / PlayerState / 唯一 ID 都有效
			if (PlayerController && PlayerController->PlayerState && PlayerController->PlayerState->GetUniqueId().IsValid())
			{
				// 取唯一 ID
				const FUniqueNetIdRepl& PlayerUniqueId = PlayerController->PlayerState->GetUniqueId();
				// 转成字符串当令牌
				const FString EncryptionToken = PlayerUniqueId.ToString();

				// 拼进 URL
				URL += TEXT("?EncryptionToken=") + EncryptionToken;
			}
		}
		// 非 DTLS
		else
// DTLS 条件编译结束
#endif // UE_WITH_DTLS
		{
			// 这只是测试/调试用的固定值；服务器不管令牌是什么都用同一个密钥
			// 令牌也可以改成用户 ID / 会话 ID，用来给每个用户生成唯一密钥
			URL += TEXT("?EncryptionToken=1");
		}
	}
}
```
