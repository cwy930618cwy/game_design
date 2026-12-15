# 11 — `LyraVerbMessageHelpers.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageHelpers.h`（**35 行**）+ `.cpp`（**97 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\LyraVerbMessageHelpers.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（英文块注释与 `@TODO` 要保留）。
> ⚠️ **`.cpp` 第 25~34 行是 09 号的 `ToString()` 实现** —— 建完本轮，09 号的 `LNK2019` 才能解掉。
> ⚠️ **`.cpp` 第 15 行 include 带 `Messages/` 前缀** —— 本工程第一次出现子目录 include。

---

## 一、`LyraVerbMessageHelpers.h`（35 行代码 / 54 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入蓝图函数库基类；UBlueprintFunctionLibrary 在这里
#include "Kismet/BlueprintFunctionLibrary.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraVerbMessageHelpers.generated.h"

// 前置声明 GAS 的 Cue 参数结构；第 49/53 行形参与返回值用到
// ★ 用 struct 不是 class（它是 USTRUCT）
struct FGameplayCueParameters;
// 前置声明 09 号建的消息结构；第 49/53 行形参与返回值用到
struct FLyraVerbMessage;

// 前置声明玩家控制器；第 45 行返回类型与第 43/74 行 Cast 目标
class APlayerController;
// 前置声明玩家状态；第 40/45 行返回类型与第 50/81 行 Cast 目标
class APlayerState;
// 前置声明 UObject；第 40/45 行形参 UObject* Object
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
```

---

## 二、`LyraVerbMessageHelpers.cpp`（97 行代码 / 144 行含注释）

```cpp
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
// FLyraVerbMessage —— 动词消息结构体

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
	
	// OriginalTag（原始标签）→ Verb（动词）
	Result.Verb = Params.OriginalTag;
	// Instigator（TWeakObjectPtr<AActor>）→ Instigator（TObjectPtr<UObject>），Get() 取裸指针
	Result.Instigator = Params.Instigator.Get();
	// EffectCauser → Target，★ 字段改名
	Result.Target = Params.EffectCauser.Get();
	// AggregatedSourceTags（来源方聚合标签）→ InstigatorTags（发起者标签）
	Result.InstigatorTags = Params.AggregatedSourceTags;
	// AggregatedTargetTags（承受方聚合标签）→ TargetTags（承受者标签）
	Result.TargetTags = Params.AggregatedTargetTags;
	//@TODO: Result.ContextTags = ???;
	// RawMagnitude（float）→ Magnitude（double），隐式加宽
	Result.Magnitude = Params.RawMagnitude;

	// 返回填充好的消息
	return Result;
}
```

---

## 本段新元素

### ① `struct` 前置声明两个 USTRUCT（`.h` 第 14 / 16 行）

```text
├─ 写法：struct FGameplayCueParameters;  ← struct 不是 class
├─ 为什么能只前置声明（尽管第 49/53 行是按值返回）：
│   ├─ 这里是**函数声明**，编译器只需要知道「有这么个结构体」
│   ├─ sizeof 与成员访问发生在「定义处」（.cpp 第 99/123 行）
│   └─ .cpp 第 13 行已 include GameplayEffectTypes.h（完整定义）
├─ 与 09 号的对比：
│   └─ 09 号 LyraVerbMessage.h 直接 include GameplayTagContainer.h，
│       因为它要在结构体里**按值定义成员**（必须知道 sizeof）
└─ 口诀：结构体里按值当成员 → 必须 include；只当形参/返回值 → 可前置声明
```

### ② `#include "Messages/LyraVerbMessage.h"`（`.cpp` 第 15 行，代码块内）

```text
├─ ★ 本工程第一次出现「带子目录前缀」的 include
├─ 前面的文件都是同目录：`#include "LyraPawnData.h"`
├─ 为什么能这样写：
│   UBT 把 Source\LyraGame\ 加入 include 搜索路径（模块根目录）
│   所以从模块根往下数：Messages\LyraVerbMessage.h → "Messages/LyraVerbMessage.h"
├─ 两种写法都合法，源项目选了带前缀这种（更明确）
└─ 若写成 "LyraVerbMessage.h"（无前缀）也能编过，因为同目录也在搜索路径里
```

### ③ `ToString()` 为什么在 Helpers.cpp 里（`.cpp` 第 25 行，代码块内）

```text
09 号 LyraVerbMessage.h 第 60 行声明了：
    LYRAGAME_API FString ToString() const;

但 09 号**没有** LyraVerbMessage.cpp 这个文件！

实现就放在本文件代码块第 25~34 行：
├─ 源项目的组织逻辑：所有 verb message 相关的辅助代码集中在一个 .cpp
├─ 好处：.h 保持极简（只有数据），所有函数实现聚集
├─ 代价：想找 ToString 的实现，得知道它不在同名 .cpp 里
└─ ★ 如果本轮不建这个文件，09 号会报 LNK2019「无法解析的外部符号 ToString」
```

### ④ `FLyraVerbMessage::StaticStruct()->ExportText(...)`（`.cpp` 第 31 行）

```text
┌─ StaticStruct()：USTRUCT 的静态方法，返回 UHT 生成的 UScriptStruct*
├─ ExportText()：把结构体的所有字段按 UE 标准文本格式导出
├─ 六个参数逐个拆：
│   ├─ /*out*/ HumanReadableMessage  → 输出串
│   ├─ this                          → 要导出的对象
│   ├─ /*Defaults=*/ nullptr         → 默认值对象（用来跳过与默认值相同的字段）
│   ├─ /*OwnerObject=*/ nullptr      → 所属对象（影响对象引用的显示方式）
│   ├─ PPF_None                      → 导出标志（不美化）
│   └─ /*ExportRootScope=*/ nullptr  → 导出根作用域
├─ 输出形如：
│   (Verb=Lyra.Verb.Kill,Instigator=BP_Hero_C_0,Target=BP_Enemy_C_1,
│    InstigatorTags=(GameplayTags=((TagName="Status.Burning"))),
│    TargetTags=(),ContextTags=(),Magnitude=37.5)
└─ 为什么用反射导出而不是手写拼串：
    ├─ 加字段不用改这个函数（零维护）
    ├─ 格式与 UE 的「复制属性文本」完全一致
    └─ 字段名自动带出来，调试一眼看清
```

### ⑤ 三段式 Cast 查找（`.cpp` 第 40~68 / 71~96 行）

```text
两个函数都是「成功即返回」的三段式：

GetPlayerStateFromObject：
├─ 第一段 Controller → PC->PlayerState（成员，一定有）
├─ 第二段 PlayerState → 直接返回
└─ 第三段 Pawn → TargetPawn->GetPlayerState()
    ⚠️ AI 控制的 Pawn 返回 nullptr，所以要再判一次

GetPlayerControllerFromObject：
├─ 第一段 Controller → 直接返回
├─ 第二段 PlayerState → TargetPS->GetPlayerController()
└─ 第三段 Pawn → Cast<APlayerController>(TargetPawn->GetController())
    ⚠️ GetController() 可能是 AIController，必须 Cast
```

```text
为什么顺序是 Controller → PlayerState → Pawn：
├─ Controller 最常见（UI 里拿到的往往是控制器）
├─ PlayerState 次之（消息系统里常存 PlayerState）
├─ Pawn 最后（要绕一层 GetPlayerState/GetController）
└─ 三段互斥（三者无继承关系），所以谁先谁后不影响正确性，只影响平均 Cast 次数
```

### ⑥ `FGameplayCueParameters` 的字段映射表（`.cpp` 第 99~120 / 123~144 行）

```text
正向（Message → CueParams）：
┌─ Message.Verb           → Result.OriginalTag          ★ 改名
├─ Message.Instigator     → Result.Instigator           （同名字，Cast 到 AActor）
├─ Message.Target         → Result.EffectCauser         ★ 改名
├─ Message.InstigatorTags → Result.AggregatedSourceTags ★ 改名
├─ Message.TargetTags     → Result.AggregatedTargetTags ★ 改名
└─ Message.Magnitude      → Result.RawMagnitude         ★ 改名 + double→float

反向（CueParams → Message）：
┌─ Params.OriginalTag          → Result.Verb
├─ Params.Instigator.Get()     → Result.Instigator      （TWeakObjectPtr → TObjectPtr）
├─ Params.EffectCauser.Get()   → Result.Target
├─ Params.AggregatedSourceTags → Result.InstigatorTags
├─ Params.AggregatedTargetTags → Result.TargetTags
└─ Params.RawMagnitude         → Result.Magnitude       （float → double）
```

```text
两个注意点：
├─ Instigator 在 Cue 参数里是 TWeakObjectPtr<AActor>，所以要 .Get() 取裸指针
│   再赋给 TObjectPtr<UObject>，靠隐式转换
└─ Magnitude double ↔ RawMagnitude float 有精度损失
    （源项目就这么写，不改）
```

### ⑦ 两处 `//@TODO`（`.cpp` 第 114 / 138 行）

```text
//@TODO: = Message.ContextTags;      ← 正向时无处安放
//@TODO: Result.ContextTags = ???;   ← 反向时无量来源

├─ 根因：FGameplayCueParameters 没有「上下文标签容器」这个槽位
├─ 后果：ContextTags 在两个方向上都丢失
├─ 影响：基于 ContextTags 的特效分流（如爆头特写）拿不到这个信息
└─ ★ 铁律：TODO 原样保留，英文不改、不实现
```

### ⑧ 70 个斜线的分隔线 + 空标题（`.cpp` 第 20~21 / 36~37 行）

```cpp
//////////////////////////////////////////////////////////////////////
// FLyraVerbMessage —— 动词消息结构体
...
//////////////////////////////////////////////////////////////////////
// 
```

```text
├─ 第一条分隔线后跟标题 FLyraVerbMessage（说明下面这组属于它）
├─ 第二条分隔线后跟的空标题（`// ` 后面什么都没有）
│   ★ 源项目原文如此 —— 作者本想写「ULyraVerbMessageHelpers」但没写
│   ★ 铁律：照抄，不许补字
└─ 斜线数量：70 个（源项目原文，不必精确数，但保持一长串即可）
```

### ⑨ `Cast<AActor>` 与 `.Get()` 的两种取值方式（`.cpp` 第 107 / 131 行）

```text
正向：Result.Instigator = Cast<AActor>(Message.Instigator);
├─ Message.Instigator 是 TObjectPtr<UObject>
├─ Cast<AActor> 接受 UObject*（TObjectPtr 可隐式转）
└─ 返回 AActor*

反向：Result.Instigator = Params.Instigator.Get();
├─ Params.Instigator 是 TWeakObjectPtr<AActor>
├─ .Get() 返回 AActor*
└─ 赋给 TObjectPtr<UObject>，靠「派生类指针 → 基类指针」的隐式转换
```

```text
为什么 Cue 参数用 TWeakObjectPtr 而不是 TObjectPtr：
├─ Cue 参数生命期短，且可能跨帧持有
├─ 弱指针不会阻止 GC 回收目标
└─ 所以取用时必须 .Get() 并自己判空（源项目这里没判，因为消息系统保证非空）
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 35 行 / 含注释 54 行 |
| `.cpp` 行数 | 代码 97 行 / 含注释 144 行 |
| `.h` 第 14 / 16 行 | `struct FGameplayCueParameters;` / `struct FLyraVerbMessage;` —— **struct 不是 class** |
| `.h` 前置声明数 | **6 个**（2 个 struct + 4 个 class/struct） |
| `.h` 第 31 行 | `class LYRAGAME_API ULyraVerbMessageHelpers` —— 宏在**类名前面** |
| `.h` UFUNCTION 数 | **4 个**（第 39/44/48/52 行），全部 `Category = "Lyra"` |
| `.cpp` 第 15 行 | `#include "Messages/LyraVerbMessage.h"` —— **带 Messages/ 前缀** |
| `.cpp` 第 25~34 行 | `FLyraVerbMessage::ToString()` 实现（**09 号的**） |
| `.cpp` 第 31 行 | `StaticStruct()->ExportText(...)` 六个参数齐全 |
| `.cpp` 第 37 行 | 分隔线后的空标题 —— `// ` 后面**没有字** |
| `.cpp` | 两处 `//@TODO`（第 114 / 138 行），**照抄不实现** |
| `.cpp` | 三段式 Cast 顺序：Controller → PlayerState → Pawn |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageHelpers.h:1-35`（全 35 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageHelpers.cpp:1-97`（全 97 行实查）
- `FGameplayCueParameters`：`GameplayAbilities\Public\GameplayEffectTypes.h`
- `UScriptStruct::ExportText`：`CoreUObject\Public\UObject\Class.h`
- `LyraGame.Build.cs:58` 已启用 `GameplayAbilities` 模块 ✅