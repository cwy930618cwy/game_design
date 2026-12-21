// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入蓝图函数库基类；UBlueprintFunctionLibrary 在这里
#include "Kismet/BlueprintFunctionLibrary.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraActorUtilities.generated.h"

// 前置声明 UObject；本文件第 60 行形参 const UObject* 用到，只需要类型名
class UObject;
// 前置声明 FFrame；UHT 展开第 59 行 UFUNCTION 时生成的 thunk 函数要用它，本文件不需要完整定义
struct FFrame;

// 声明一个可在蓝图里使用的枚举；不写 UENUM() 蓝图看不到
UENUM()
// 强类型枚举，底层类型必须是 uint8 —— UHT 只支持 uint8
enum class EBlueprintExposedNetMode : uint8
{
	// 单机模式：没有联网，可有一个或多个本地玩家；因为具备全部服务器功能，仍算服务器
	/** Standalone: a game without networking, with one or more local players. Still considered a server because it has all server functionality. */
	Standalone,

	// 专用服务器：没有任何本地玩家
	/** Dedicated server: server with no local players. */
	DedicatedServer,

	// 监听服务器：既是服务器又有本地玩家，本机玩家在玩的同时对外提供服务
	/** Listen server: a server that also has a local player who is hosting the game, available to other players on the network. */
	ListenServer,

	// 网络客户端：连接到远端服务器的客户端
	// ★ 源项目提示：凡是小于本值的模式都是某种服务器，所以 NetMode < NM_Client 就是在判「是不是服务器」
	/**
	 * Network client: client connected to a remote server.
	 * Note that every mode less than this value is a kind of server, so checking NetMode < NM_Client is always some variety of server.
	 */
	Client
};


// 声明 UCLASS；空括号表示不额外加说明符，蓝图函数库不需要
UCLASS()
// 蓝图函数库类；必须继承 UBlueprintFunctionLibrary，否则 static UFUNCTION 不会出现在蓝图节点列表
class ULyraActorUtilities : public UBlueprintFunctionLibrary
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	/**
	 * Get the network mode (dedicated server, client, standalone, etc...) for an actor or component.
	 */
	// 取一个 Actor 或 Component 的网络模式（专用服务器 / 客户端 / 单机等）
	// ★ ExpandEnumAsExecs=ReturnValue 把返回枚举展开成四个执行引脚，这是本行最关键的部分
	// ★ WorldContext=WorldContextObject 让蓝图自动隐藏这个形参，从当前蓝图取 World
	UFUNCTION(BlueprintCallable, Category="Lyra", meta=(WorldContext="WorldContextObject", ExpandEnumAsExecs=ReturnValue))
	static EBlueprintExposedNetMode SwitchOnNetMode(const UObject* WorldContextObject);
};