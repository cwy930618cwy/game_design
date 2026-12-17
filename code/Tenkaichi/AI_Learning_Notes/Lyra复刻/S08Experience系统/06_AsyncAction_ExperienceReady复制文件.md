# 06 — `GameModes\AsyncAction_ExperienceReady.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\AsyncAction_ExperienceReady.h`（**45 行**）+ `.cpp`（**95 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\AsyncAction_ExperienceReady.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 6 轮**。
> ⚠️ **全工程首次**：`UBlueprintAsyncActionBase`（蓝图异步节点基类）、`DECLARE_DYNAMIC_MULTICAST_DELEGATE`、`GENERATED_UCLASS_BODY()`、`BlueprintAssignable` / `BlueprintInternalUseOnly`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`AsyncAction_ExperienceReady.h`（45 行代码 / 68 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入蓝图异步节点基类头；UBlueprintAsyncActionBase（本类的父类）在这里
#include "Kismet/BlueprintAsyncActionBase.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "AsyncAction_ExperienceReady.generated.h"

// 前置声明游戏状态基类；第 39 / 40 行的形参类型
class AGameStateBase;
// 前置声明 Experience 定义；第 41 行的形参类型
class ULyraExperienceDefinition;
// 前置声明世界；第 44 行的 TWeakObjectPtr 模板实参
class UWorld;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

// 声明动态多播委托（可加到蓝图事件上）；★ 无参数版本
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FExperienceReadyAsyncDelegate);

/**
 * 异步等待游戏状态就绪且有效，然后调用 OnReady 事件。
 * 如果游戏状态已经有效，则立刻调用 OnReady。
 */
// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承蓝图异步节点基类；★ 没有 LYRAGAME_API
class UAsyncAction_ExperienceReady : public UBlueprintAsyncActionBase
{
	// UHT 生成的样板代码；★ GENERATED_UCLASS_BODY 不是 GENERATED_BODY —— 源项目原文
	GENERATED_UCLASS_BODY()

// 访问修饰符 public
public:
	// 等待 Experience 被确定并加载完毕
	// ★ meta 里两项：WorldContext 自动取世界；BlueprintInternalUseOnly 隐藏本函数不让蓝图直接调
	UFUNCTION(BlueprintCallable, meta=(WorldContext = "WorldContextObject", BlueprintInternalUseOnly="true"))
	// 静态工厂函数：返回新建的异步节点对象
	static UAsyncAction_ExperienceReady* WaitForExperienceReady(UObject* WorldContextObject);

	// 覆写：节点被激活时自动调用（父类 UBlueprintAsyncActionBase 的虚函数）
	virtual void Activate() override;

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:

	// Experience 已确定并加载完毕时调用（蓝图可绑事件）
	UPROPERTY(BlueprintAssignable)
	// 字段本体：无参动态多播委托
	FExperienceReadyAsyncDelegate OnReady;

// 访问修饰符 private
private:
	// 第 1 步：游戏状态被设置的回调
	void Step1_HandleGameStateSet(AGameStateBase* GameState);
	// 第 2 步：开始监听 Experience 加载
	void Step2_ListenToExperienceLoading(AGameStateBase* GameState);
	// 第 3 步：Experience 加载完成回调
	void Step3_HandleExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience);
	// 第 4 步：广播 OnReady
	void Step4_BroadcastReady();

	// 弱引用世界（防止世界销毁后还挂着）
	TWeakObjectPtr<UWorld> WorldPtr;
};
```

---

## 二、`AsyncAction_ExperienceReady.cpp`（95 行代码 / 134 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件（★ 带 GameModes/ 前缀）
#include "GameModes/AsyncAction_ExperienceReady.h"

// 引入引擎头；GEngine 需要
#include "Engine/Engine.h"
// 引入世界头；UWorld 需要
#include "Engine/World.h"
// 引入 Experience 管理器组件头（S08 第 5 轮已建）
#include "GameModes/LyraExperienceManagerComponent.h"
// 引入定时器管理器头；SetTimerForNextTick 需要
#include "TimerManager.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(AsyncAction_ExperienceReady)

// 构造函数：由 GENERATED_UCLASS_BODY 自动声明，这里给定义
UAsyncAction_ExperienceReady::UAsyncAction_ExperienceReady(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 UBlueprintAsyncActionBase
	: Super(ObjectInitializer)
{
}

// 静态工厂函数：蓝图调这个创建节点（形参名是 InWorldContextObject，与 .h 里的 WorldContextObject 不同）
UAsyncAction_ExperienceReady* UAsyncAction_ExperienceReady::WaitForExperienceReady(UObject* InWorldContextObject)
{
	// 结果节点，默认空
	UAsyncAction_ExperienceReady* Action = nullptr;

	// 从上下文对象取世界（取不到就打日志并返回空）
	if (UWorld* World = GEngine->GetWorldFromContextObject(InWorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		// 新建异步节点对象
		Action = NewObject<UAsyncAction_ExperienceReady>();
		// 记下弱引用世界
		Action->WorldPtr = World;
		// 注册到游戏实例（★ 父类的方法：让节点跟 GameInstance 生命周期绑定）
		Action->RegisterWithGameInstance(World);
	}

	// 返回节点（可能为空）
	return Action;
}

// 覆写 Activate：节点激活时开始流程
void UAsyncAction_ExperienceReady::Activate()
{
	// 世界还在
	if (UWorld* World = WorldPtr.Get())
	{
		// 游戏状态已经有了
		if (AGameStateBase* GameState = World->GetGameState())
		{
			// 直接进第 2 步
			Step2_ListenToExperienceLoading(GameState);
		}
		// 游戏状态还没有
		else
		{
			// 监听「游戏状态被设置」事件
			World->GameStateSetEvent.AddUObject(this, &ThisClass::Step1_HandleGameStateSet);
		}
	}
	// 世界已经没了
	else
	{
		// 没有世界就永远等不到，直接标为可销毁
		SetReadyToDestroy();
	}
}

// 第 1 步：游戏状态被设置时的回调
void UAsyncAction_ExperienceReady::Step1_HandleGameStateSet(AGameStateBase* GameState)
{
	// 世界还在
	if (UWorld* World = WorldPtr.Get())
	{
		// 解绑本对象的所有监听
		World->GameStateSetEvent.RemoveAll(this);
	}

	// 进第 2 步
	Step2_ListenToExperienceLoading(GameState);
}

// 第 2 步：开始监听 Experience 加载
void UAsyncAction_ExperienceReady::Step2_ListenToExperienceLoading(AGameStateBase* GameState)
{
	// 游戏状态必须非空
	check(GameState);
	// 在游戏状态上找 Experience 管理器组件
	ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
	// 组件必须存在
	check(ExperienceComponent);

	// Experience 已经加载完毕
	if (ExperienceComponent->IsExperienceLoaded())
	{
		// 取世界
		UWorld* World = GameState->GetWorld();
		// 必须非空
		check(World);

		// Experience 碰巧已经加载好了，但仍要延迟一帧，
		// 以防有人写出「依赖这里总是立刻」的代码
		//@TODO: 考虑对动态生成的东西、或加载界面消失之后不再延迟？
		//@TODO: 也许干脆在 Experience 加载本身注入 0~1 秒随机延迟？
		World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ThisClass::Step4_BroadcastReady));
	}
	// 还没加载完
	else
	{
		// 注册回调：加载完调 Step3
		ExperienceComponent->CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::Step3_HandleExperienceLoaded));
	}
}

// 第 3 步：Experience 加载完成回调
void UAsyncAction_ExperienceReady::Step3_HandleExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience)
{
	// 直接进第 4 步
	Step4_BroadcastReady();
}

// 第 4 步：广播 OnReady 并标为可销毁
void UAsyncAction_ExperienceReady::Step4_BroadcastReady()
{
	// 广播 OnReady（蓝图绑的事件会被调用）
	OnReady.Broadcast();

	// 标记本节点可销毁
	SetReadyToDestroy();
}
```
---

## 本段新元素

### ① `UBlueprintAsyncActionBase`（`.h` 第 21 行 / `#include "Kismet/BlueprintAsyncActionBase.h"`）★

```cpp
class UAsyncAction_ExperienceReady : public UBlueprintAsyncActionBase
```

```text
★ 全工程第一次继承「蓝图异步节点」基类

├─ UBlueprintAsyncActionBase 是什么：蓝图里的「异步节点」的 C++ 基类
├─ 蓝图里拖出一个节点 → 执行到它时调用 Activate()（本文件第 30 行 override）
├─ 完事之后节点自己调 SetReadyToDestroy() 销毁自己（.cpp 第 47 / 93 行）
├─ 配套：工厂函数（static 返回本类指针）+ BlueprintCallable + WorldContext meta
│   → 蓝图里看到的就是这个工厂函数生成的节点
└─ ★ 本文件是「四步走」的异步流程（Step1 → Step2 → Step3 → Step4）
```

### ② `DECLARE_DYNAMIC_MULTICAST_DELEGATE(FExperienceReadyAsyncDelegate)`（`.h` 第 14 行）★

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FExperienceReadyAsyncDelegate);
```

```text
★ 对比 05 号（S08 第 5 轮）的 DECLARE_MULTICAST_DELEGATE_OneParam：

| | 05 号 | 06 号（本轮） |
|---|---|---|
| 宏 | `DECLARE_MULTICAST_DELEGATE_OneParam` | **`DECLARE_DYNAMIC_MULTICAST_DELEGATE`** |
| 参数 | 1 个（const ULyraExperienceDefinition*） | **0 个（无参）** |
| 有 DYNAMIC | 否（纯 C++ 委托） | **是（可反射到蓝图）** |
| 用途 | C++ 内部回调 | **蓝图可绑事件**（`UPROPERTY(BlueprintAssignable)`） |

├─ DYNAMIC：可被蓝图 / 反射系统看到
├─ 第 35 行 `UPROPERTY(BlueprintAssignable)` + 第 36 行 `FExperienceReadyAsyncDelegate OnReady;`
├─ 蓝图里表现为「节点上的一个事件引脚（白色方块）」
└─ 广播：OnReady.Broadcast()（.cpp 第 91 行，**无参数**）
```

### ③ `GENERATED_UCLASS_BODY()`（`.h` 第 23 行）★ 全工程首次

```cpp
class UAsyncAction_ExperienceReady : public UBlueprintAsyncActionBase
{
	GENERATED_UCLASS_BODY()
```

```text
★ 与之前所有轮次的 GENERATED_BODY() 不同：

| 宏 | 特点 |
|---|---|
| `GENERATED_BODY()` | 现代写法：默认成员是 private，要自己写 public: |
| **`GENERATED_UCLASS_BODY()`** | 老写法：**自动生成一个 public: 区和构造函数声明** |

├─ ★ 所以 .cpp 第 12 行才有构造函数定义（UAsyncAction_ExperienceReady::UAsyncAction_ExperienceReady(...)）
│   —— 这个构造函数声明是 GENERATED_UCLASS_BODY() 自动给的，.h 里**没有**手动写
├─ ★ 本 .h 里 `public:` 出现两次（第 25 / 32 行）
└─ ★ 源项目原文：本文件用老写法，其它文件用新写法 —— 照抄别统一
```

### ④ `UFUNCTION(BlueprintCallable, meta=(WorldContext = "WorldContextObject", BlueprintInternalUseOnly="true"))`（`.h` 第 27 行）

```cpp
UFUNCTION(BlueprintCallable, meta=(WorldContext = "WorldContextObject", BlueprintInternalUseOnly="true"))
static UAsyncAction_ExperienceReady* WaitForExperienceReady(UObject* WorldContextObject);
```

```text
├─ `WorldContext = "WorldContextObject"`：蓝图自动取世界上下文（与 S08 03 号同款）
├─ ★ `BlueprintInternalUseOnly="true"`：这个函数**不在蓝图里直接显示**
│   —— 它只给蓝图节点内部（比如自定义的异步节点）调，不能直接拖出来
├─ ★ 注意 meta 里 `=` 两边：`WorldContext = "..."` **有空格**，`BlueprintInternalUseOnly="true"` **无空格**
└─ 工厂函数是 static（与 05 号 CallOrRegister 的成员函数不同）
```

### ⑤ `RegisterWithGameInstance(World)`（`.cpp` 第 25 行）★

```cpp
Action = NewObject<UAsyncAction_ExperienceReady>();
Action->WorldPtr = World;
Action->RegisterWithGameInstance(World);
```

```text
├─ UBlueprintAsyncActionBase 的方法：把节点注册到 GameInstance
├─ 作用：GameInstance 存活期间节点不会被 GC；GameInstance 销毁时节点跟着销毁
├─ ★ 传 World 而不是 GameInstance —— 引擎会自动取它的 GameInstance
└─ 与 SetReadyToDestroy()（.cpp 47 / 93 行）成对：注册 ↔ 标记可销毁
```

### ⑥ `EGetWorldErrorMode::LogAndReturnNull`（`.cpp` 第 21 行）

```cpp
if (UWorld* World = GEngine->GetWorldFromContextObject(InWorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
```

```text
★ 对比 S08 03 号用的是 ReturnNull：这里用的是 LogAndReturnNull

| 枚举值 | 行为 |
|---|---|
| `ReturnNull`（03 号） | 取不到世界 → 静默返回 nullptr |
| **`LogAndReturnNull`**（本轮） | 取不到世界 → **打一条日志**再返回 nullptr |

├─ 为什么用 LogAndReturnNull：这个函数要真开一局，取不到世界是错误
└─ .h 的形参名是 `WorldContextObject`，.cpp 的形参名是 `InWorldContextObject` —— 源项目原文，参数名可以不同
```

### ⑦ 四步流程（`.cpp` 31~94）★

```text
WaitForExperienceReady(InWorldContextObject)
  └─ NewObject + WorldPtr = World + RegisterWithGameInstance(World)

Activate()                                    ← 节点激活
  ├─ 世界还在？
  │   ├─ 否 → SetReadyToDestroy()（永远等不到，直接结束）
  │   └─ 是 → GameState 有了？
  │       ├─ 是 → Step2_ListenToExperienceLoading(GameState)
  │       └─ 否 → World->GameStateSetEvent.AddUObject(this, &ThisClass::Step1_HandleGameStateSet)
  │
Step1_HandleGameStateSet(GameState)           ← 游戏状态刚被设置
  ├─ World->GameStateSetEvent.RemoveAll(this)  ← 解绑（只等一次）
  └─ Step2_ListenToExperienceLoading(GameState)
  │
Step2_ListenToExperienceLoading(GameState)    ← 找组件，判断是否已加载
  ├─ findComponentByClass<ULyraExperienceManagerComponent>()
  ├─ 已加载 → SetTimerForNextTick(Step4_BroadcastReady)  ← 延迟一帧
  └─ 未加载 → CallOrRegister_OnExperienceLoaded(Step3_HandleExperienceLoaded)
  │
Step3_HandleExperienceLoaded(CurrentExperience)
  └─ Step4_BroadcastReady()
  │
Step4_BroadcastReady()
  ├─ OnReady.Broadcast()
  └─ SetReadyToDestroy()
```

### ⑧ `SetTimerForNextTick`（`.cpp` 第 76 行）

```cpp
World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ThisClass::Step4_BroadcastReady));
```

```text
├─ 下一帧才执行（不是等 N 秒）—— ★ 与 S08 05 号的 SetTimer(..., DelaySecs, ...) 不同
├─ 注释解释了为什么「碰巧已加载」也要延迟一帧：
│   防止有人写出「依赖这里总是立刻同步」的代码
├─ FTimerDelegate::CreateUObject(this, &ThisClass::Step4_BroadcastReady)
└─ ★ 用的是 CreateUObject（绑成员函数），不是 CreateStatic
```

### ⑨ `GameStateSetEvent`（`.cpp` 第 41 / 55 行）★

```cpp
World->GameStateSetEvent.AddUObject(this, &ThisClass::Step1_HandleGameStateSet);
...
World->GameStateSetEvent.RemoveAll(this);
```

```text
├─ UWorld 的事件：游戏状态被设置时触发
├─ AddUObject 监听；RemoveAll(this) 解绑（只等一次就解绑）
├─ ★ 与 S07 06 号（LyraGameInstance）的 SessionSubsystem->OnPreClientTravelEvent 同款用法
└─ 回调形参是 AGameStateBase* GameState
```

### ⑩ `TWeakObjectPtr<UWorld> WorldPtr`（`.h` 第 44 行）

```cpp
TWeakObjectPtr<UWorld> WorldPtr;
```

```text
├─ 弱引用世界：不阻止世界被销毁
├─ 取值：WorldPtr.Get()（.cpp 第 33 / 53 行，可能返回 nullptr）
├─ 对比 UPROPERTY 的 TObjectPtr（强引用）：那个会阻止 GC
└─ ★ 第 44 行字段没有 UPROPERTY（弱引用不需要反射）
```

### ⑪ `.cpp` 第 3 / 7 行：include 带 `GameModes/` 前缀 ★

```cpp
#include "GameModes/AsyncAction_ExperienceReady.h"
#include "GameModes/LyraExperienceManagerComponent.h"
```

```text
├─ 自己头文件带 `GameModes/` 前缀（对比 S08 01~05 号多数是直接 `#include "XXX.h"`）
├─ ★ 源项目原文（Epic 习惯混用），照抄别改成一致的
└─ 组件头也带前缀（与 S07 06 号 `System/LyraAssetManager.h` 同款）
```

### ⑫ `//@TODO:` 两行（`.cpp` 74~75 行）已译中文

```cpp
//@TODO: 考虑对动态生成的东西、或加载界面消失之后不再延迟？
//@TODO: 也许干脆在 Experience 加载本身注入 0~1 秒随机延迟？
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 45 行 / 含注释 68 行 |
| `.cpp` 行数 | 代码 95 行 / 含注释 134 行 |
| `.h` 第 14 行 | `DECLARE_DYNAMIC_MULTICAST_DELEGATE(FExperienceReadyAsyncDelegate);` ★ 无参 |
| `.h` **第 23 行** | **`GENERATED_UCLASS_BODY()`** ★ 全工程首次（不是 GENERATED_BODY） |
| `.h` 第 25 / 32 行 | `public:` 出现**两次** |
| `.h` 第 27 行 | `meta=(WorldContext = "WorldContextObject", BlueprintInternalUseOnly="true")` ★ 空格不等、照抄 |
| `.h` 第 28 行 | `static UAsyncAction_ExperienceReady* WaitForExperienceReady(UObject* WorldContextObject);` |
| `.h` 第 35 行 | `UPROPERTY(BlueprintAssignable)` |
| `.h` 第 36 行 | `FExperienceReadyAsyncDelegate OnReady;` |
| `.h` 第 44 行 | `TWeakObjectPtr<UWorld> WorldPtr;` |
| `.cpp` 第 3 / 7 行 | include **带 `GameModes/` 前缀** |
| `.cpp` 第 12~15 行 | 构造函数定义（★ .h 里没有手动声明 —— GENERATED_UCLASS_BODY 自动给的） |
| `.cpp` 第 17 行 | 形参名 `InWorldContextObject`（与 .h 的 `WorldContextObject` 不同，照抄） |
| `.cpp` 第 21 行 | `EGetWorldErrorMode::LogAndReturnNull` |
| `.cpp` 第 25 行 | `Action->RegisterWithGameInstance(World);` |
| `.cpp` 第 76 行 | `SetTimerForNextTick(...)` |
| `.cpp` 第 91 / 93 行 | `OnReady.Broadcast();` / `SetReadyToDestroy();` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\AsyncAction_ExperienceReady.h:1-45`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\AsyncAction_ExperienceReady.cpp:1-95`
- `UBlueprintAsyncActionBase`：`Kismet/BlueprintAsyncActionBase.h`
- `DECLARE_DYNAMIC_MULTICAST_DELEGATE`：`Delegates/DelegateCombinations.h`
- `ULyraExperienceManagerComponent`：S08 第 5 轮
- `FOnLyraExperienceLoaded`：S08 第 5 轮 `.h` 第 14 行