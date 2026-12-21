// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入蓝图函数库基类；UBlueprintFunctionLibrary 在这里
#include "Kismet/BlueprintFunctionLibrary.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraVerbMessageHelpers.generated.h"

// 前置声明 GAS 的 Cue 参数结构；第 41/44 行形参与返回值用到
// ★ 用 struct 不是 class（它是 USTRUCT）
struct FGameplayCueParameters;
// 前置声明 09 号建的消息结构；第 41/44 行形参与返回值用到
struct FLyraVerbMessage;

// 前置声明玩家控制器；第 38 行返回类型与第 28 行 Cast 目标
class APlayerController;
// 前置声明玩家状态；第 35/38 行返回类型与第 33/55 行 Cast 目标
class APlayerState;
// 前置声明 UObject；第 35/38 行形参 UObject* Object
class UObject;
// 前置声明 FFrame；UHT 展开下面四个 UFUNCTION 时生成的 thunk 函数要用它
struct FFrame;


// 声明 UCLASS；空括号，蓝图函数库不需要额外说明符
UCLASS()
// ★ LYRAGAME_API 在类名前面（与 05 号同款），因为本类会被别的模块调用
class LYRAGAME_API ULyraVerbMessageHelpers : public UBlueprintFunctionLibrary
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	// 从任意 UObject 找出「这是哪个玩家的 PlayerState」
	// 支持传入 PlayerController / PlayerState / Pawn，其余返回 nullptr
	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static APlayerState* GetPlayerStateFromObject(UObject* Object);

	// 从任意 UObject 找出「这是哪个玩家的 PlayerController」
	// 支持传入 PlayerController / PlayerState / Pawn，其余返回 nullptr
	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static APlayerController* GetPlayerControllerFromObject(UObject* Object);

	// 把 verb 消息转成 GAS 的 Cue 参数；用于让 Cue 播放特效
	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static FGameplayCueParameters VerbMessageToCueParameters(const FLyraVerbMessage& Message);

	// 把 GAS 的 Cue 参数反查成 verb 消息；与上面互为反向
	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static FLyraVerbMessage CueParametersToVerbMessage(const FGameplayCueParameters& Params);
};