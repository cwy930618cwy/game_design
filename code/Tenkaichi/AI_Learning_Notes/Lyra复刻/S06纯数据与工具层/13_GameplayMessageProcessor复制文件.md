# 13 — `GameplayMessageProcessor.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\GameplayMessageProcessor.h`（**43 行**）+ `.cpp`（**57 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\GameplayMessageProcessor.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（英文块注释与 `//~` 章节标记要保留）。
> ⚠️ **`.h` 第 16 行是命名空间+枚举的前置声明**，不能简写成 `class EEndPlayReason;`。
> ⚠️ **`.h` 第 31 行有 `Blueprintable` + `BlueprintSpawnableComponent`** —— 前面所有 UCLASS 都没有。
> ⚠️ **`.h` 第 60 行 `ListenerHandles` 没有 UPROPERTY()** —— 加了会编译报错。

---

## 一、`GameplayMessageProcessor.h`（43 行代码 / 60 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入组件基类；UActorComponent 在这里
#include "Components/ActorComponent.h"
// 引入消息子系统；FGameplayMessageListenerHandle 与 UGameplayMessageSubsystem 在这里（S01 插件）
#include "GameFramework/GameplayMessageSubsystem.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "GameplayMessageProcessor.generated.h"

// 前置声明「命名空间 + 枚举」；★ 全工程第一次出现这种写法
// EEndPlayReason 是命名空间，里面套一个 enum Type，所以声明也要拆成两层
namespace EEndPlayReason { enum Type : int; }

// 前置声明 UObject；源项目原文保留，本文件实际不需要它的完整定义
class UObject;

/**
 * UGameplayMessageProcessor（消息处理器基类）
 * 
 * 这是所有「观察其它游戏消息、并可能再次发出更新」的处理器基类
 * （例如检测到连招 / 连锁时再发一条消息）
 * 
 * 注意：这些处理器在服务端只生成一份（不是每个玩家一份）
 * 若只与部分玩家相关，需要自己在内部做过滤
 */
UCLASS(BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))
// ★ LYRAGAME_API 在类名前面；★ 三个说明符：蓝图可用 + 可被继承 + 可添加到蓝图
class LYRAGAME_API UGameplayMessageProcessor : public UActorComponent
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	//~UActorComponent 接口开始
	// 组件开始运行时调一次；这里调 StartListening
	virtual void BeginPlay() override;
	// 组件停止时调一次；这里调 StopListening 并统一退订
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~UActorComponent 接口结束

	// 开始监听的钩子；派生类重写它注册订阅（基类是空实现）
	virtual void StartListening();
	// 停止监听的钩子；派生类重写它做清理（基类是空实现）
	virtual void StopListening();

protected:
	// 派生类注册监听时调；把句柄存进基类数组，等 EndPlay 统一退订
	// ★ 形参是右值引用 &&，配合 MoveTemp 零拷贝转移
	void AddListenerHandle(FGameplayMessageListenerHandle&& Handle);
	// 取服务器世界时间；派生类判断「3 秒内连杀」这类逻辑时用
	double GetServerTime() const;

private:
	// 所有已注册的监听句柄；★ 没有 UPROPERTY()（它不是 UObject，加了会编译报错）
	TArray<FGameplayMessageListenerHandle> ListenerHandles;
};
```

---

## 二、`GameplayMessageProcessor.cpp`（57 行代码 / 78 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "GameplayMessageProcessor.h"

// 引入 World；GetWorld() 与 GetGameState() 需要
#include "Engine/World.h"
// 引入 GameState 基类；GetServerWorldTimeSeconds() 需要
#include "GameFramework/GameStateBase.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(GameplayMessageProcessor)

// 组件开始运行
void UGameplayMessageProcessor::BeginPlay()
{
	// 先调父类，保证组件自身初始化完成
	Super::BeginPlay();

	// 调虚钩子，派生类在这里注册订阅
	StartListening();
}

// 组件停止
void UGameplayMessageProcessor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 先调父类
	Super::EndPlay(EndPlayReason);

	// 调虚钩子，派生类在这里做自己的清理
	StopListening();

	// 移除所有监听器句柄
	// 统一退订本组件注册的所有监听，避免消息来时组件已销毁导致崩溃
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	// 遍历所有句柄逐个退订
	for (FGameplayMessageListenerHandle& Handle : ListenerHandles)
	{
		// 从子系统注销该监听
		MessageSubsystem.UnregisterListener(Handle);
	}
	// 清空数组；Empty 保留已分配的容量以便复用
	ListenerHandles.Empty();
}

// 基类空实现；派生类重写
void UGameplayMessageProcessor::StartListening()
{

}

// 基类空实现；派生类重写
void UGameplayMessageProcessor::StopListening()
{
}

// 把句柄存进数组
void UGameplayMessageProcessor::AddListenerHandle(FGameplayMessageListenerHandle&& Handle)
{
	// MoveTemp 把临时对象的内部资源直接转过来，避免拷贝
	ListenerHandles.Add(MoveTemp(Handle));
}

// 取服务器世界时间
double UGameplayMessageProcessor::GetServerTime() const
{
	// 局部变量：从 World 取 GameState
	if (AGameStateBase* GameState = GetWorld()->GetGameState())
	{
		// 服务器世界时间（秒），所有客户端与服务端同步的同一个时钟
		return GameState->GetServerWorldTimeSeconds();
	}
	else
	{
		// 拿不到 GameState 时返回 0，避免未定义行为
		return 0.0;
	}
}
```

---

## 本段新元素

### ① `namespace EEndPlayReason { enum Type : int; }`（`.h` 第 16 行）

```text
★ 全工程第一次出现这种「命名空间 + 嵌套枚举」的前置声明

UE 里 EEndPlayReason 的完整定义（在 Engine/EngineTypes.h）：
    namespace EEndPlayReason
    {
        enum Type : int
        {
            Destroyed,
            LevelTransition,
            EndPlayInEditor,
            RemovedFromWorld,
            Quit,
        };
    }

├─ 为什么不直接写 enum EEndPlayReason：
│   它是**命名空间**，不是枚举
├─ 为什么命名空间里还要套 enum Type：
│   UE 的老习惯（C++11 前没有 enum class），
│   用「命名空间 + Type」模拟强类型枚举，避免值名污染全局
├─ 前置声明怎么拆：
│   ├─ namespace EEndPlayReason    ← 声明命名空间存在
│   └─ { enum Type : int; }        ← 声明里面的枚举
│   ★ : int 不能省，必须与原定义一致
├─ 为什么能只前置声明：
│   第 43 行 const EEndPlayReason::Type EndPlayReason 是**按值形参**
│   但这里是函数**声明**，编译器只需知道类型名；
│   sizeof 与实参传递发生在调用点与实现处
└─ 对比其他前置声明：
    class UObject;                        ← 普通类
    struct FGameplayCueParameters;        ← USTRUCT
    namespace EEndPlayReason { ... }      ← 命名空间 + 枚举（本行）
```

### ② `UCLASS(BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))`（`.h` 第 31 行）

```text
三个说明符，逐个拆：

├─ BlueprintType
│   └─ 能被蓝图当变量类型用（与 04/05/09/10/12 号相同）
├─ Blueprintable
│   └─ ★ 全新：允许蓝图继承本类
│      没有它 → 蓝图里无法「Create Blueprint Class based on ...」
│      前面 12 个文件全都没有它，因为它们都不需要被继承
└─ meta=(BlueprintSpawnableComponent)
    └─ ★ 全新：让组件出现在「Add Component」下拉列表
       没有它 → 蓝图里加不了这个组件，只能 C++ 里 CreateDefaultSubobject

三个组合 = 「可被蓝图继承、可在蓝图中添加的组件」
```

### ③ `//~UActorComponent 接口开始/结束` 章节标记（`.h` 第 39 / 44 行）

```cpp
//~UActorComponent 接口开始
virtual void BeginPlay() override;
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
//~UActorComponent 接口结束
```

```text
├─ 与 12 号 `//~FFastArraySerializer 接口契约` 同款习惯
├─ 语义：这两个是「对父类接口的覆写」，不是自己的新函数
├─ 效果：Visual Studio 大纲视图折叠
└─ ★ 照抄，不简写成普通注释
```

### ④ `virtual void StartListening();` 空实现（`.cpp` 第 47~50 行）

```cpp
void UGameplayMessageProcessor::StartListening()
{

}
```

```text
★ 注意 `{` 与 `}` 之间有一个**空行**（源项目原文）

├─ 对比 StopListening（第 53~55 行）：`{` 与 `}` 紧邻，没有空行
├─ 源项目两个空实现写得不一样，照抄
├─ 为什么不是纯虚（= 0）：
│   Lyra 想让纯 C++ 处理器能直接实例化做测试，不强迫必须重写
└─ 派生类重写它就能注册订阅
```

### ⑤ `TArray<FGameplayMessageListenerHandle> ListenerHandles;` 无 UPROPERTY（`.h` 第 60 行）

```text
├─ 为什么**不加** UPROPERTY()：
│   FGameplayMessageListenerHandle 不是 UObject，也没有 USTRUCT 标记
│   UPROPERTY 只接受 UObject* / USTRUCT / 容器等反射类型
│   加了直接编译报错「不支持的属性类型」
├─ 为什么不需要 GC 追踪：句柄内部只是一个 ID 与弱引用，不持有 UObject 强引用
└─ 对比 cpp 第 37 行的 &Handle 引用：遍历时用非 const 引用（UnregisterListener 需要）
```

### ⑥ `MoveTemp(Handle)` + 右值引用（`.cpp` 第 58~62 行）

```cpp
void UGameplayMessageProcessor::AddListenerHandle(FGameplayMessageListenerHandle&& Handle)
{
	ListenerHandles.Add(MoveTemp(Handle));
}
```

```text
├─ && 是右值引用：只接临时对象（或 std::move 过的对象）
├─ 调用方写法：AddListenerHandle(MessageSystem.RegisterListener<...>(...))
│   RegisterListener 返回临时对象 → 直接绑到 &&
├─ MoveTemp = std::move 的 UE 版
│   └─ 把句柄内部的资源「搬」给数组元素，不拷贝
├─ 为什么用 Add 而不是 Emplace：
│   MoveTemp 已经避免了拷贝，Add 足够简洁
└─ 对比 07 号 FindComponentsByClass：那里是 return MoveTemp(Components) 返回
```

### ⑦ `UGameplayMessageSubsystem::Get(this)`（`.cpp` 第 35 行）

```text
├─ 与 12 号 cpp 第 78 行 UGameplayMessageSubsystem::Get(Owner) 同理
├─ 但这里形参是 `this`（组件自己）
│   └─ 因为本类是 UActorComponent，本身就在 World 里
│       不需要像 12 号那样借 Owner
├─ Get(UObject*) 内部会调 ContextObject->GetWorld()
└─ 这就是「组件比 USTRUCT 方便」的地方
```

### ⑧ `AGameStateBase::GetServerWorldTimeSeconds()`（`.cpp` 第 71 行）

```text
┌─ 是什么：服务器世界时间（秒），从关卡开始累计
├─ 与 GetWorld()->GetTimeSeconds() 的区别：
│   ├─ GetTimeSeconds()       → 本地时间，各客户端不同
│   └─ GetServerWorldTimeSeconds() → 服务器时间，全网同步
├─ 为什么派生类需要它：
│   「3 秒内连杀 3 人」这类判定必须用统一时钟
├─ 返回值是 double（不是 float）：与 UE5 LWC 一致（对比 09 号 Magnitude 也是 double）
└─ 兜底 return 0.0：GameState 不存在时（如 CDO、编辑器预览）返回 0
```

### ⑨ `virtual ... override` 的必要性（`.h` 第 41 / 43 行）

```text
├─ virtual：标记可被子类重写（父类 UActorComponent 里已是 virtual）
├─ override：编译期检查「父类真有这个虚函数」
│   └─ 拼错函数名 / 参数不对 → 直接编译报错
│       而不是「悄悄变成新函数、父类逻辑仍在跑」
├─ 只写 virtual 不写 override 也能编过，但失去保护
└─ ★ Lyra 与 UE 主流风格都要求两个都写
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 43 行 / 含注释 60 行 |
| `.cpp` 行数 | 代码 57 行 / 含注释 78 行 |
| `.h` 第 16 行 | `namespace EEndPlayReason { enum Type : int; }` —— **命名空间+枚举**，`{ }` 与 `;` 都要 |
| `.h` 第 31 行 | `UCLASS(BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))` —— **三样** |
| `.h` 第 33 行 | `class LYRAGAME_API UGameplayMessageProcessor : public UActorComponent` |
| `.h` 第 39 / 44 行 | `//~UActorComponent 接口开始` / `//~UActorComponent 接口结束` |
| `.h` 第 41 / 43 行 | 两个 `virtual ... override`（BeginPlay / EndPlay） |
| `.h` 第 47 / 49 行 | `virtual void StartListening();` / `StopListening();` —— **不带 override** |
| `.h` 第 60 行 | `TArray<FGameplayMessageListenerHandle> ListenerHandles;` —— **没有 UPROPERTY()** |
| `.cpp` 第 49 行 | `StartListening` 的 `{` 与 `}` 之间**有一个空行** |
| `.cpp` 第 54~55 行 | `StopListening` 的 `{` 与 `}` **紧邻，无空行** |
| `.cpp` 第 58 行 | `AddListenerHandle(FGameplayMessageListenerHandle&& Handle)` —— **右值引用 &&** |
| `.cpp` 第 76 行 | `return 0.0;` —— **0.0 不是 0** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Messages\GameplayMessageProcessor.h:1-43`（全 43 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\Messages\GameplayMessageProcessor.cpp:1-57`（全 57 行实查）
- `EEndPlayReason`：`Engine\Classes\Engine\EngineTypes.h`
- `FGameplayMessageListenerHandle`：`Plugins\GameplayMessageRouter\Source\GameplayMessageRuntime\Public\GameFramework\GameplayMessageSubsystem.h`
- `AGameStateBase::GetServerWorldTimeSeconds`：`GameFramework\GameStateBase.h`