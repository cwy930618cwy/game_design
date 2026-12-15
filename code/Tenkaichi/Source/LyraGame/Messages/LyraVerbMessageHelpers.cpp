// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraVerbMessageHelpers.h"

// 引入 Pawn 类；第 57/88 行 Cast<APawn> 与 GetPlayerState / GetController 需要
#include "GameFramework/Pawn.h"
// 引入玩家控制器类；第 43/74/91 行 Cast 与第 84 行返回值需要
#include "GameFramework/PlayerController.h"
// 引入玩家状态类；第 50/81 行 Cast 与第 46 行 PC->PlayerState 需要
#include "GameFramework/PlayerState.h"
// 引入 GAS 的效果类型头；FGameplayCueParameters 的完整定义在这里
#include "GameplayEffectTypes.h"
// ★ 引入 09 号的消息结构；注意带 Messages/ 前缀（本工程第一次出现子目录 include）
#include "Messages/LyraVerbMessage.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraVerbMessageHelpers)

//////////////////////////////////////////////////////////////////////
// FLyraVerbMessage

// ★ 这是 09 号 LyraVerbMessage.h 第 60 行声明的 ToString() 的实现（09 号没有配对的 .cpp）
// 不手写拼串，直接用 UE 反射把整个结构体导出成文本
FString FLyraVerbMessage::ToString() const
{
	// 局部变量：存放导出结果
	FString HumanReadableMessage;
	// 用反射导出：把本对象的所有字段按 UE 文本格式写进 HumanReadableMessage
	// 参数依次是：输出串、本对象、默认值对象（nullptr）、所属对象（nullptr）、导出标志、导出根作用域（nullptr）
	FLyraVerbMessage::StaticStruct()->ExportText(/*out*/ HumanReadableMessage, this, /*Defaults=*/ nullptr, /*OwnerObject=*/ nullptr, PPF_None, /*ExportRootScope=*/ nullptr);
	// 返回导出结果
	return HumanReadableMessage;
}

//////////////////////////////////////////////////////////////////////
// 

// 从任意 UObject 找 PlayerState：Controller → PlayerState → Pawn 三段式
APlayerState* ULyraVerbMessageHelpers::GetPlayerStateFromObject(UObject* Object)
{
	// 第一段：传进来的是 Controller，直接读它的 PlayerState 成员
	if (APlayerController* PC = Cast<APlayerController>(Object))
	{
		// 返回 Controller 持有的 PlayerState
		return PC->PlayerState;
	}

	// 第二段：传进来本来就是 PlayerState，直接返回
	if (APlayerState* TargetPS = Cast<APlayerState>(Object))
	{
		// 返回它自己
		return TargetPS;
	}
	
	// 第三段：传进来是 Pawn，走 GetPlayerState() 拿
	if (APawn* TargetPawn = Cast<APawn>(Object))
	{
		// GetPlayerState 对 AI 控制的 Pawn 会返回 nullptr，所以再判一次
		if (APlayerState* TargetPS = TargetPawn->GetPlayerState())
		{
			// 非空才返回
			return TargetPS;
		}
	}
	// 三段都没命中，返回空
	return nullptr;
}

// 从任意 UObject 找 PlayerController：Controller → PlayerState → Pawn 三段式
APlayerController* ULyraVerbMessageHelpers::GetPlayerControllerFromObject(UObject* Object)
{
	// 第一段：传进来是 Controller，直接返回
	if (APlayerController* PC = Cast<APlayerController>(Object))
	{
		// 返回它自己
		return PC;
	}

	// 第二段：传进来是 PlayerState，走它的 GetPlayerController()
	if (APlayerState* TargetPS = Cast<APlayerState>(Object))
	{
		// 返回 PlayerState 关联的 Controller
		return TargetPS->GetPlayerController();
	}

	// 第三段：传进来是 Pawn，先取 Controller 再 Cast 成 PlayerController
	if (APawn* TargetPawn = Cast<APawn>(Object))
	{
		// Controller 可能是 AIController，所以必须 Cast，失败得到 nullptr
		return Cast<APlayerController>(TargetPawn->GetController());
	}

	// 三段都没命中，返回空
	return nullptr;
}

// 消息 → Cue 参数：字段名大多不同，逐个映射
FGameplayCueParameters ULyraVerbMessageHelpers::VerbMessageToCueParameters(const FLyraVerbMessage& Message)
{
	// 局部变量：结果参数，字段先保持默认值
	FGameplayCueParameters Result;

	// Verb（动词标签）→ OriginalTag（原始标签）
	Result.OriginalTag = Message.Verb;
	// Instigator（UObject）→ Instigator（AActor），需要 Cast
	Result.Instigator = Cast<AActor>(Message.Instigator);
	// Target（UObject）→ EffectCauser（AActor），★ 字段还改名了
	Result.EffectCauser = Cast<AActor>(Message.Target);
	// InstigatorTags（容器）→ AggregatedSourceTags（容器），直接赋值
	Result.AggregatedSourceTags = Message.InstigatorTags;
	// TargetTags（容器）→ AggregatedTargetTags（容器），直接赋值
	Result.AggregatedTargetTags = Message.TargetTags;
	//@TODO: = Message.ContextTags;
	// Magnitude（double）→ RawMagnitude（float），隐式窄化
	Result.RawMagnitude = Message.Magnitude;

	// 返回填充好的参数
	return Result;
}

// Cue 参数 → 消息：与上一个函数互为反向
FLyraVerbMessage ULyraVerbMessageHelpers::CueParametersToVerbMessage(const FGameplayCueParameters& Params)
{
	// 局部变量：结果消息
	FLyraVerbMessage Result;
	
	// OriginalTag → Verb
	Result.Verb = Params.OriginalTag;
	// Instigator（TWeakObjectPtr<AActor>）→ Instigator（TObjectPtr<UObject>），Get() 取裸指针
	Result.Instigator = Params.Instigator.Get();
	// EffectCauser → Target，★ 字段改名
	Result.Target = Params.EffectCauser.Get();
	// AggregatedSourceTags → InstigatorTags
	Result.InstigatorTags = Params.AggregatedSourceTags;
	// AggregatedTargetTags → TargetTags
	Result.TargetTags = Params.AggregatedTargetTags;
	//@TODO: Result.ContextTags = ???;
	// RawMagnitude（float）→ Magnitude（double），隐式加宽
	Result.Magnitude = Params.RawMagnitude;

	// 返回填充好的消息
	return Result;
}