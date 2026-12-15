# 11 — `Messages\LyraVerbMessageHelpers.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageHelpers.h`（**35 行**）+ `.cpp`（**97 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\LyraVerbMessageHelpers.h` + `.cpp`
> **⚠️ S06 第 11 个文件**，**09 号的 `ToString()` 实现就在本轮 `.cpp` 第 16~21 行** —— 不建这个文件，09 号会报 `LNK2019`。
> **✅ 本轮可独立编译**：`GameplayAbilities` 模块已在 `Build.cs` 里启用（第 58 行），`GameplayEffectTypes.h` 直接用。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是 **verb message 与 GAS 之间的翻译官** —— 一边是游戏逻辑的消息（`FLyraVerbMessage`），一边是 GAS 的 Cue 参数（`FGameplayCueParameters`），它负责双向转换，顺带把「任意 UObject」剥出「是哪个玩家」。

```text
三个函数各自解决一件事：

├─ GetPlayerStateFromObject(UObject*)
│   传入 Controller / PlayerState / Pawn / 任意对象
│   → 统一返回「这是哪个玩家的 PlayerState」
│   用途：消息里 Instigator 存的是 UObject，UI 想知道「是哪个玩家的名字」
│
├─ GetPlayerControllerFromObject(UObject*)
│   同上，但返回 PlayerController
│   用途：需要给某个玩家的客户端发 RPC / 弹 UI 时
│
├─ VerbMessageToCueParameters(FLyraVerbMessage)
│   消息 → Cue 参数
│   用途：把「击杀事件」转成「播放 Cue 所需的参数」，交给 GAS 放特效
│
└─ CueParametersToVerbMessage(FGameplayCueParameters)
     Cue 参数 → 消息（反向）
    用途：Cue 里拿到参数后，想反查「这是哪次击杀」
```

**为什么需要双向转换**：

```text
GAS 的 GameplayCue 系统要求参数是 FGameplayCueParameters：
├─ OriginalTag（原标签）
├─ Instigator（发起者 AActor）
├─ EffectCauser（效果来源 AActor）
├─ AggregatedSourceTags / AggregatedTargetTags
└─ RawMagnitude

而 Lyra 的消息系统用 FLyraVerbMessage。
两套字段名不同、类型不同（UObject vs AActor），所以要一层映射。
```

---

## 二、七个设计要点

### ① `struct FGameplayCueParameters;` / `struct FLyraVerbMessage;`（第 14 / 16 行）

```cpp
struct FGameplayCueParameters;
struct FLyraVerbMessage;
```

```text
├─ 两个都是 USTRUCT 的「前置声明」，写法用 struct 不是 class
├─ 为什么能只前置声明：
│   ├─ 第 49 行形参是 const FLyraVerbMessage&（引用）
│   ├─ 第 53 行形参是 const FGameplayCueParameters&（引用）
│   ├─ 第 49 行返回 FGameplayCueParameters（★ 按值返回！）
│   └─ 第 53 行返回 FLyraVerbMessage（★ 按值返回！）
├─ ⚠️ 严格来说按值返回需要完整定义，但这里是「函数声明」不是定义：
│   声明处只需知道「有这么个结构体」，真正的 sizeof 检查发生在调用点与实现处
│   调用方自己 include 了完整定义，实现处（.cpp 第 15 行）也 include 了
└─ 这是 UE 代码里非常常见的「头文件只前置声明、把 include 推给 .cpp」的写法
```

### ② `#include "Messages/LyraVerbMessage.h"`（`.cpp` 第 9 行）

```cpp
#include "Messages/LyraVerbMessage.h"
```

```text
├─ 注意路径带 Messages/ 前缀
├─ 为什么能这样写：LyraGame.Build.cs 里模块名是 LyraGame，
│   UBT 会把 Source\LyraGame\ 加入 include 路径
│   所以 Messages\LyraVerbMessage.h → "Messages/LyraVerbMessage.h"
└─ 这是本工程第一次出现「带子目录的 include」，前面都是同目录直接 include
```

### ③ `FString FLyraVerbMessage::ToString() const`（`.cpp` 第 25~34 行）

```cpp
FString FLyraVerbMessage::ToString() const
{
	FString HumanReadableMessage;
	FLyraVerbMessage::StaticStruct()->ExportText(/*out*/ HumanReadableMessage, this, /*Defaults=*/ nullptr, /*OwnerObject=*/ nullptr, PPF_None, /*ExportRootScope=*/ nullptr);
	return HumanReadableMessage;
}
```

```text
★ 这是 09 号 LyraVerbMessage.h 第 60 行声明的实现！

├─ 不自己拼字符串，而是调用 UE 的反射导出功能：
│   FLyraVerbMessage::StaticStruct() → 拿到 UScriptStruct*
│   ->ExportText(out, this, ...)     → 把结构体的所有字段按 UE 文本格式导出
├─ 输出长这样（示意）：
│   (Verb=Lyra.Verb.Kill,Instigator=BP_Hero_C_0,Target=BP_Enemy_C_1,
│    InstigatorTags=(GameplayTags=((TagName="Status.Burning"))),
│    TargetTags=(),ContextTags=(),Magnitude=37.5)
├─ 为什么用 ExportText 而不是手写：
│   ├─ 零维护：加字段不用改这个函数
│   ├─ 格式统一：与 UE 的「复制粘贴属性」文本完全一致
│   └─ 调试时能直接看出哪个字段是什么值
└─ PPF_None：导出标志，不美化、不加额外信息
```

### ④ 两个「从对象找玩家」函数的三段式结构（`.cpp` 第 40~96 行）

```cpp
// GetPlayerStateFromObject
if (APlayerController* PC = Cast<APlayerController>(Object))  return PC->PlayerState;
if (APlayerState* TargetPS = Cast<APlayerState>(Object))      return TargetPS;
if (APawn* TargetPawn = Cast<APawn>(Object))                  return TargetPawn->GetPlayerState();
return nullptr;
```

```text
├─ 顺序有意义：Controller → PlayerState → Pawn
│   ├─ 先判 Controller（最常见，且它有直接的 PlayerState 成员）
│   ├─ 再判 PlayerState（已经是目标类型，直接返回）
│   └─ 最后判 Pawn（要走 GetPlayerState()，AI 控制的 Pawn 会返回 null）
├─ 三个都是「成功即返回」，失败继续下一个
├─ 末尾 return nullptr 兜底
└─ 为什么不用 switch on GetClass()：Cast 内部就是 UClass 比较，且支持父子类
```

```text
两个函数的细微差别：
├─ GetPlayerStateFromObject 第三个分支：
│   TargetPawn->GetPlayerState() —— 可能返回 null（AI Pawn），所以要再判一次
└─ GetPlayerControllerFromObject 第三个分支：
    Cast<APlayerController>(TargetPawn->GetController()) —— Controller 可能是 AIController，所以要 Cast
```

### ⑤ `FGameplayCueParameters` 的几个字段（`.cpp` 第 99~120 行）

```text
Result.OriginalTag            ← Message.Verb                 （标签，直接赋值）
Result.Instigator             ← Cast<AActor>(Message.Instigator)  （UObject → AActor）
Result.EffectCauser           ← Cast<AActor>(Message.Target)      （UObject → AActor）
Result.AggregatedSourceTags   ← Message.InstigatorTags        （容器，直接赋值）
Result.AggregatedTargetTags   ← Message.TargetTags            （容器，直接赋值）
                              ← Message.ContextTags           （★ 注释掉了，见下）
Result.RawMagnitude           ← Message.Magnitude             （数值，直接赋值）
```

```text
字段名对不上的地方：
├─ Message.Instigator → Result.Instigator（同名）
├─ Message.Target     → Result.EffectCauser（★ 改名！Target 在 Cue 里叫 EffectCauser）
└─ Message.Verb       → Result.OriginalTag（★ 改名！Verb 在 Cue 里叫 OriginalTag）

为什么要 Cast：
├─ Message 里存的是 TObjectPtr<UObject>（最宽）
└─ Cue 参数里要求 AActor*，所以必须 Cast，Cast 失败就是 nullptr
```

### ⑥ 两处 `//@TODO` 注释（`.cpp` 第 114 / 138 行）

```cpp
//@TODO: = Message.ContextTags;
...
//@TODO: Result.ContextTags = ???;
```

```text
★ 源项目遗留 TODO，两处都关于 ContextTags

├─ 第 114 行：正向转换时，Message.ContextTags 没有对应的 Cue 字段可以装
├─ 第 138 行：反向转换时，Cue 参数里也没有 ContextTags 的来源
├─ 含义：FGameplayCueParameters 本身缺这个槽位，作者留待以后解决
└─ ★ 铁律：TODO 注释原样保留（英文），不许删、不许改、不许自己加实现
```

### ⑦ `.cpp` 里的分隔注释 `//////////`（第 20~21 / 36~37 行）

```cpp
//////////////////////////////////////////////////////////////////////
// FLyraVerbMessage
...
//////////////////////////////////////////////////////////////////////
// 
```

```text
├─ 70 个斜线组成的水平分隔线（数了才知道是 70 个，源项目原文）
├─ 第 21 行说明下面这组属于 FLyraVerbMessage 的实现
└─ 第 37 行是空标题（只有 `// ` 后面什么都没有）——
    ★ 源项目就是空的，照抄不补文字
```

---

## 三、内部结构全景

```text
LyraVerbMessageHelpers.h（35 行代码 / 54 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "Kismet/BlueprintFunctionLibrary.h"（7）
├─ #include "LyraVerbMessageHelpers.generated.h"（10）★ 必须最后
├─ struct FGameplayCueParameters;（14）
├─ struct FLyraVerbMessage;（16）
├─ class APlayerController;（19）
├─ class APlayerState;（21）
├─ class UObject;（23）
├─ struct FFrame;（25）
├─ UCLASS()（29）
├─ class LYRAGAME_API ULyraVerbMessageHelpers : public UBlueprintFunctionLibrary（31）
│  ├─ GENERATED_BODY()（34）
│  ├─ public:（36）
│  ├─ UFUNCTION + GetPlayerStateFromObject（39~40）
│  ├─ UFUNCTION + GetPlayerControllerFromObject（44~45）
│  ├─ UFUNCTION + VerbMessageToCueParameters（48~49）
│  └─ UFUNCTION + CueParametersToVerbMessage（52~53）
└─ };（54）

LyraVerbMessageHelpers.cpp（97 行代码 / 144 行含注释）
├─ 版权注释（1）
├─ #include "LyraVerbMessageHelpers.h"（4）
├─ #include "GameFramework/Pawn.h"（7）
├─ #include "GameFramework/PlayerController.h"（9）
├─ #include "GameFramework/PlayerState.h"（11）
├─ #include "GameplayEffectTypes.h"（13）
├─ #include "Messages/LyraVerbMessage.h"（15）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（18）
├─ 分隔线 + FLyraVerbMessage 标题（20~21）
├─ FLyraVerbMessage::ToString（25~34）★ 09 号的实现
├─ 分隔线 + 空标题（36~37）
├─ GetPlayerStateFromObject（40~68）
├─ GetPlayerControllerFromObject（71~96）
├─ VerbMessageToCueParameters（99~120）
└─ CueParametersToVerbMessage（123~144）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 |
|---|---|---|
| `UBlueprintFunctionLibrary` | 蓝图函数库基类 | 引擎 |
| `FGameplayCueParameters` | GAS 的 Cue 参数结构 | `GameplayAbilities\Public\GameplayEffectTypes.h` |
| `FLyraVerbMessage` | 09 号建的消息结构 | **S06 第 9 轮已建 ✅** |
| `APlayerController` / `APlayerState` / `APawn` | 三个查找目标 | 引擎 `GameFramework` |
| `AActor` | Cue 参数要求 AActor* | 引擎 |
| `ExportText` | 反射结构体导出文本 | `UScriptStruct`（CoreUObject） |

> ✅ **本轮零悬空依赖** —— `GameplayAbilities` 已在 `Build.cs` 第 58 行启用，09 号也已还原。
> ⚠️ **本轮建完，09 号的 `LNK2019` 才能解掉** —— 因为 `ToString()` 的实现就在这里。

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp`：总 md + 复制文件 md + 2 个 json。
2. ⚠️ **`.cpp` 第 15 行 include 带 `Messages/` 前缀** —— 本工程第一次出现子目录 include。
3. ⚠️ **`.cpp` 第 25~34 行是 09 号的 `ToString()` 实现** —— 讲清楚它为什么不在 09 号自己的 `.cpp` 里（09 号根本没有 `.cpp`）。
4. ⚠️ **`.cpp` 第 37 行是空标题** `// ` 后面什么都没写 —— 源项目原文，不许补字。
5. ⚠️ **两处 `//@TODO` 照抄，不实现**。
6. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 12 `Messages\LyraVerbMessageReplication.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：一个还没人调的翻译层
往后：
├─ 12 号 VerbMessageReplication：网络复制消息时用它转 Cue 参数
├─ 13 号 GameplayMessageProcessor：收到消息后用它找玩家、转参数
├─ S17 表现层：收到 Lyra.Verb.Kill → 转 Cue 参数 → 播放击杀特效
└─ S18 UI：拿到 Instigator 的 UObject → GetPlayerStateFromObject → 显示玩家名
```

---

**下一步**：第 12 个文件 `Source\LyraGame\Messages\LyraVerbMessageReplication.h` + `.cpp`（87 + 60 行，第二个 FastArray 复制结构体）。