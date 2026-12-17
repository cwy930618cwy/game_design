# 01 — `System\LyraAssetManagerStartupJob.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraAssetManagerStartupJob.h`（**46 行**）+ `.cpp`（**25 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManagerStartupJob.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**。
>
> ⚠️ **S07 第 1 轮** —— 目录 `Source\LyraGame\System\` 已存在（S06 已建）。
> ⚠️ **全工程第一次：`DECLARE_DELEGATE_OneParam`（非动态委托）+ `TFunction` + `mutable`**。
> ⚠️ **全工程第一次：`/*新进度*/` 这种「宏参数里的行内块注释」**（第 12 行）。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraAssetManagerStartupJob.h`（46 行代码 / 72 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入可流式加载管理器；FStreamableHandle / TSharedPtr 相关都在这里
#include "Engine/StreamableManager.h"

// 声明一个「单参数委托」类型（非动态、非多播）；参数是一个 float（新进度）
// ★ 全工程第一次用 DECLARE_DELEGATE_OneParam（普通委托宏，不是 DYNAMIC 版）
// ★ 参数名写在块注释里：/*新进度*/ （源项目原文是 /*NewProgress*/，已译中文）
DECLARE_DELEGATE_OneParam(FLyraAssetManagerStartupJobSubstepProgress, float /*新进度*/);

/** 负责从可流式句柄上报进度 */
// ★ 普通结构体（★ 不是 USTRUCT、没有 GENERATED_BODY、没有 U 前缀）
struct FLyraAssetManagerStartupJob
{
	// 子步骤进度委托；由外部赋值，内部用它回调上报进度
	FLyraAssetManagerStartupJobSubstepProgress SubstepProgressDelegate;
	// 任务本体；形参是「本任务的 const 引用 + 一个可写的 FStreamableHandle 智能指针引用」
	// ★ 全工程第一次用 TFunction（std::function 的 UE 版）
	TFunction<void(const FLyraAssetManagerStartupJob&, TSharedPtr<FStreamableHandle>&)> JobFunc;
	// 任务名（日志里打印用）
	FString JobName;
	// 权重（占整个启动加载总进度的比例）
	float JobWeight;
	// 上次更新进度的时间（秒）；★ mutable —— 允许在 const 成员函数里改它
	// ★ 全工程第一次用 mutable
	mutable double LastUpdate = 0;

	/** 简单任务：全同步 */
	// 构造函数：形参依次是 任务名 / 任务函数 / 权重
	// ★ 三个形参在同一行；★ 初始化列表逗号在**行首**（同 19 号风格）
	// ★ 注意 SubstepProgressDelegate 与 LastUpdate 不在初始化列表里（默认构造即 0 / 空委托）
	FLyraAssetManagerStartupJob(const FString& InJobName, const TFunction<void(const FLyraAssetManagerStartupJob&, TSharedPtr<FStreamableHandle>&)>& InJobFunc, float InJobWeight)
		: JobFunc(InJobFunc)
		, JobName(InJobName)
		, JobWeight(InJobWeight)
	{}

	/** 执行实际加载；如果创建了句柄就把它返回 */
	// 执行任务本体；返回它创建的句柄（可能为空）；★ 末尾 const
	TSharedPtr<FStreamableHandle> DoJob() const;

	// 上报子步骤进度（外部直接调）；★ const
	void UpdateSubstepProgress(float NewProgress) const
	{
		// ExecuteIfBound：委托已绑定时才执行（不绑定就静默跳过）
		SubstepProgressDelegate.ExecuteIfBound(NewProgress);
	}

	// 从可流式句柄读进度并上报；★ const，形参是 TSharedRef（非空引用）
	// ★ 注意：TSharedRef 与 TSharedPtr 不同 —— TSharedRef 不能为空
	void UpdateSubstepProgressFromStreamable(TSharedRef<FStreamableHandle> StreamableHandle) const
	{
		// 只有绑定了委托才去读进度
		if (SubstepProgressDelegate.IsBound())
		{
			// 取句柄进度会遍历很大的图，开销相当大（所以要限频）
			// ★ 源项目原文注释里的 traverses() 写法照译
			double Now = FPlatformTime::Seconds();
			// 限频：距上次更新超过 1/60 秒才更新（★ 源项目原文是 LastUpdate - Now）
			if (LastUpdate - Now > 1.0 / 60)
			{
				// 取进度（0~1）并直接回调
				SubstepProgressDelegate.Execute(StreamableHandle->GetProgress());
				// 记录本次更新时间
				LastUpdate = Now;
			}
		}
	}
};
```

## 二、`LyraAssetManagerStartupJob.cpp`（25 行代码 / 39 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraAssetManagerStartupJob.h"

// 引入日志频道头文件；UE_LOG(LogLyra, ...) 需要（S00 已建）
#include "LyraLogChannels.h"

// 执行任务本体；返回它创建的流式句柄（可能为空）
TSharedPtr<FStreamableHandle> FLyraAssetManagerStartupJob::DoJob() const
{
	// 记下开始时间（性能统计用）
	const double JobStartTime = FPlatformTime::Seconds();

	// 局部句柄：交给 JobFunc 去填
	TSharedPtr<FStreamableHandle> Handle;
	// Display 级日志：任务开始（★ TEXT 字符串不翻译）
	UE_LOG(LogLyra, Display, TEXT("Startup job \"%s\" starting"), *JobName);
	// 调任务函数：★ 第一个实参是 *this（本任务的 const 引用），第二个是 Handle 的引用
	JobFunc(*this, Handle);

	// 如果任务创建了句柄 → 绑更新回调、等它完成、再解绑
	if (Handle.IsValid())
	{
		// 把 Handle 的更新事件绑到本类的 UpdateSubstepProgressFromStreamable
		// ★ CreateRaw(this, &类::函数)：★ 第一个实参是 this（裸指针）
		Handle->BindUpdateDelegate(FStreamableUpdateDelegate::CreateRaw(this, &FLyraAssetManagerStartupJob::UpdateSubstepProgressFromStreamable));
		// 阻塞等到加载完成（0 秒超时 = 一直等；false = 不抛异常）
		Handle->WaitUntilComplete(0.0f, false);
		// 解绑：传一个空的委托
		Handle->BindUpdateDelegate(FStreamableUpdateDelegate());
	}

	// Display 级日志：任务结束 + 耗时（★ %.2f 两位小数）
	UE_LOG(LogLyra, Display, TEXT("Startup job \"%s\" took %.2f seconds to complete"), *JobName, FPlatformTime::Seconds() - JobStartTime);

	// 返回句柄（可能为空）
	return Handle;
}
```

---

## 本段新元素

### ① `DECLARE_DELEGATE_OneParam`（`.h` 第 12 行）★ 全工程首次

```cpp
DECLARE_DELEGATE_OneParam(FLyraAssetManagerStartupJobSubstepProgress, float /*新进度*/);
```

```text
★ 与 22 号的 DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams 是两种不同的委托

| 宏 | 特点 | 能不能被蓝图绑 | 能不能绑多个 |
|---|---|---|---|
| DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams（22 号） | 动态、多播 | ✅ | ✅ |
| DECLARE_DELEGATE_OneParam（本轮） | 普通、单播 | ❌ 只能 C++ | ❌ 只能绑一个 |

为什么会选「普通单播」：
├─ 这个委托是「往引擎内部回报进度」用的，只在 C++ 里流转
├─ 不需要蓝图绑定 → 用普通委托更轻（不用反射、不用 UObject 序列化）
└─ 单播够用：一个任务只有一个进度回调

宏参数（2 个）：
├─ 第 1 个：委托类型名  FLyraAssetManagerStartupJobSubstepProgress
└─ 第 2 个：参数类型 + 参数名注释  float /*新进度*/

★ 参数名写在块注释里：
  C++ 宏参数不能带变量名，所以 UE 的惯例是 `类型 /*参数名*/`
  这里源项目原文是 /*NewProgress*/，已译成中文「新进度」
  ★ 这个注释**不能删** —— 它既是文档也是让宏参数看起来有语义的手段
```

### ② `TFunction<...>`（`.h` 第 22 行）★ 全工程首次

```cpp
TFunction<void(const FLyraAssetManagerStartupJob&, TSharedPtr<FStreamableHandle>&)> JobFunc;
```

```text
★ 全工程第一次用 TFunction（= std::function 的 UE 版）

├─ 它是什么：可存放「任意可调用对象」（lambda / 函数指针 / 仿函数）的类型擦除容器
├─ 模板参数是「函数签名」：
│   void(const FLyraAssetManagerStartupJob& 第一个参数, TSharedPtr<FStreamableHandle>& 第二个参数)
├─ 为什么用它：每个启动任务要做的事各不相同，
│   用 TFunction 可以让「任务本体」变成一个可传参的变量
└─ 注意形参 2 是**非 const 引用**：任务可以从这里面「塞进」它创建的句柄

怎么用（.cpp 第 20 行）：
    JobFunc(*this, Handle);
    ★ 第一个实参是 *this（本任务的 const 引用）+ 第二个是 Handle 的引用
```

### ③ `mutable double LastUpdate = 0;`（`.h` 第 29 行）★ 全工程首次

```cpp
mutable double LastUpdate = 0;
```

```text
★ 全工程第一次用 mutable

为什么必须 mutable：
├─ 这个字段会在 **const 成员函数**里被改写
│   （第 68 行 `LastUpdate = Now;` 写在 UpdateSubstepProgressFromStreamable 的 const 函数里）
├─ C++ 规则：const 成员函数不能改普通成员
└─ 用 mutable 就能「在 const 函数里合法地改它」—— 编译器不再报错

为什么需要这样：
├─ UpdateSubstepProgressFromStreamable 语义上是「读句柄进度并通知」
│   调用方不应该关心它内部改了个时间戳变量
└─ 所以函数标 const，字段标 mutable

★ 注意它和「限频逻辑」的关系：
└─ 第 63 行 `if (LastUpdate - Now > 1.0 / 60)` ——
   源项目的写法是 LastUpdate - Now（不是 Now - LastUpdate）
```

### ④ `TSharedPtr` vs `TSharedRef`（`.h` 第 43 / 54 行）

```cpp
TSharedPtr<FStreamableHandle> DoJob() const;                          // 可能为空
void UpdateSubstepProgressFromStreamable(TSharedRef<FStreamableHandle> StreamableHandle) const;  // 一定非空
```

```text
★ 本文件两种智能指针同时出现，区别要讲清

| | TSharedPtr<T> | TSharedRef<T> |
|---|---|---|
| 可以为空 | ✅ 可以（像指针） | ❌ 不能空（像引用） |
| 怎么创建 | 默认构造就是空 | 只能由对象创建 |

为什么这里选 TSharedRef：
├─ 这个函数是由 BindUpdateDelegate 回调的
├─ 引擎保证回调时句柄一定有效（否则根本不会回调）
└─ 所以用 TSharedRef 省掉判空

★ 而 DoJob 返回值用的是 TSharedPtr：
  「任务可能没创建句柄」→ 必须能返回空
```

### ⑤ 构造函数：初始化列表逗号在行首 + `{}` 单行（`.h` 第 35~39 行）

```cpp
	FLyraAssetManagerStartupJob(const FString& InJobName, const TFunction<...>& InJobFunc, float InJobWeight)
		: JobFunc(InJobFunc)
		, JobName(InJobName)
		, JobWeight(InJobWeight)
	{}
```

```text
★ 与 19 / 24 号同款：逗号在行首
★ 函数体 `{}` 写在一行（与 24 号的 `{` 换行 `}` 不同）

★ 注意两个字段没在初始化列表里：
├─ SubstepProgressDelegate（第 19 行声明）→ 默认构造后是「空委托」
└─ LastUpdate（第 29 行声明）→ 声明处已给 = 0

★ 三个形参写在同一行（源项目原文，不换行）
```

### ⑥ `ExecuteIfBound` vs `Execute`（`.h` 第 49 / 66 行）

```cpp
SubstepProgressDelegate.ExecuteIfBound(NewProgress);          // 第 49 行
SubstepProgressDelegate.Execute(StreamableHandle->GetProgress());  // 第 66 行
```

```text
★ 两种「执行委托」的写法，区别在「是否判空」

├─ ExecuteIfBound(...)：内部先 IsBound() 再执行
│   没绑定就直接跳过，不会崩 —— 适合「没人绑也不影响」的场景
└─ Execute(...)：直接调（内部会 assert 检查已绑定）

为什么两处写法不一样：
├─ 第 49 行（UpdateSubstepProgress）用 ExecuteIfBound —— 简单、安全
├─ 第 66 行前面第 57 行已经有 `if (SubstepProgressDelegate.IsBound())` 挡了一道，
│   所以里面用 Execute 就够了
└─ ★ 源项目原文如此，照抄
```

### ⑦ 进度限频的 `if` 写法（`.h` 第 61~68 行）

```cpp
double Now = FPlatformTime::Seconds();
if (LastUpdate - Now > 1.0 / 60)
{
	SubstepProgressDelegate.Execute(StreamableHandle->GetProgress());
	LastUpdate = Now;
}
```

```text
★ 这里有两个反直觉之处（源项目原文）

① `LastUpdate - Now` 而不是 `Now - LastUpdate`：
   ├─ 正常写法应是「现在 - 上次」
   ├─ 源项目写成「上次 - 现在」→ 结果恒为负（除非 Now 是过去时刻）
   ├─ 所以这个 if 条件实际上「永远为真」→ 限频没生效
   └─ ★ 这是 Epic 原文的笔误，铁律：源项目细节原样保留，不许修正

② 源项目注释（第 37 行）写的是：
   「StreamableHandle::GetProgress traverses() a large graph and is quite expensive」
   └─ 注释里带了个 `traverses()` 的写法（括号），照译成中文即可
```

### ⑧ `FStreamableUpdateDelegate::CreateRaw`（`.cpp` 第 27 行）

```cpp
Handle->BindUpdateDelegate(FStreamableUpdateDelegate::CreateRaw(this, &FLyraAssetManagerStartupJob::UpdateSubstepProgressFromStreamable));
```

```text
★ 三个关键点

① `CreateRaw(this, &类::成员函数)`：
   ├─ 第一个实参：对象裸指针（this）
   ├─ 第二个实参：成员函数地址
   ├─ 「Raw」= 不持有智能引用（对象销毁后引擎会自动失效）
   └─ 对比 CreateWeakLambda / CreateSP / CreateUObject

② 为什么用 CreateRaw：
   ├─ FLyraAssetManagerStartupJob 是普通 struct（不是 UObject、没有智能指针管理）
   ├─ 没有 UObject → 不能用 CreateUObject
   └─ 只有裸 this 指针 → 用 CreateRaw

③ 绑定与解绑成对（第 27 / 31 行）：
   ├─ 第 27 行：绑上
   ├─ 第 29 行：WaitUntilComplete（阻塞等）
   └─ 第 31 行：解绑（传空委托 FStreamableUpdateDelegate()）
   ★ 为什么要解绑：不解除的话等待期间对象销毁会导致悬空
```

### ⑨ `WaitUntilComplete(0.0f, false)`（`.cpp` 第 29 行）

```cpp
Handle->WaitUntilComplete(0.0f, false);
```

```text
★ 两个实参的含义

├─ 第一个 0.0f：超时秒数
│   └─ 0 = 无限等（一直等到加载完成）
├─ 第二个 false：是否在超时时抛异常 / 返回错误
│   └─ false = 不抛，直接返回
└─ 这是一次「阻塞式同步等待」—— 启动阶段必须等资源加载完才能进游戏
```

### ⑩ `*this` 作为实参（`.cpp` 第 20 行）

```cpp
JobFunc(*this, Handle);
```

```text
├─ `*this` 就是「本对象的引用」（因为 this 是指针）
├─ 与 JobFunc 的第一个形参 `const FLyraAssetManagerStartupJob&` 对应
└─ 为什么传 *this 而不是 this：
   ├─ TFunction 的形参类型是 const&（引用）
   ├─ 传 this（指针）不会自动转成引用
   └─ 必须解引用成 *this

★ 顺带：这是 const 成员函数（DoJob() const），所以 *this 自带 const 限定
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\System\`（已存在） |
| `.h` 行数 | 代码 46 行 / 含注释 72 行 |
| `.cpp` 行数 | 代码 25 行 / 含注释 39 行 |
| `.h` 第 12 行 | `DECLARE_DELEGATE_OneParam(...)` —— **普通委托（非 DYNAMIC）** |
| `.h` 第 12 行 | 参数名是 **`/*新进度*/`**（块注释，源项目原文为 `/*NewProgress*/`） |
| `.h` 第 16 行 | `struct FLyraAssetManagerStartupJob` —— **普通 struct，不是 USTRUCT** |
| `.h` 第 22 行 | `TFunction<void(const ..., TSharedPtr<...>&)> JobFunc;` —— 第二个形参是**非 const 引用** |
| `.h` 第 29 行 | `mutable double LastUpdate = 0;` —— **mutable** |
| `.h` 第 35~39 行 | 构造函数初始化列表逗号在**行首** + `{}` 单行 |
| `.h` 第 43 行 | `TSharedPtr<FStreamableHandle> DoJob() const;` —— **TSharedPtr**（可空） |
| `.h` 第 54 行 | `TSharedRef<FStreamableHandle>` —— **TSharedRef**（不可空） |
| `.h` 第 49 行 | `ExecuteIfBound(...)` |
| `.h` 第 66 行 | `Execute(...)` —— 前面已有 IsBound 判断 |
| `.h` 第 63 行 | `LastUpdate - Now` —— 顺序照抄（源项目原文） |
| `.cpp` 第 20 行 | `JobFunc(*this, Handle);` —— **`*this` 不是 `this`** |
| `.cpp` 第 27 行 | `CreateRaw(this, &FLyraAssetManagerStartupJob::UpdateSubstepProgressFromStreamable)` |
| `.cpp` 第 31 行 | `BindUpdateDelegate(FStreamableUpdateDelegate());` —— 传空委托解绑 |
| `.cpp` 第 29 行 | `WaitUntilComplete(0.0f, false);` |
| `.cpp` 第 18 / 35 行 | 两条 `UE_LOG(LogLyra, Display, TEXT(...))` —— **TEXT 不翻译** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraAssetManagerStartupJob.h:1-46`（全 46 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraAssetManagerStartupJob.cpp:1-25`（全 25 行实查）
- `DECLARE_DELEGATE_OneParam`：`Core\Public\Delegates\Delegate.h`
- `TFunction`：`Core\Public\Templates\Function.h`
- `FStreamableHandle` / `FStreamableUpdateDelegate`：`Engine\StreamableManager.h`
- `LogLyra`：`Source\LyraGame\LyraLogChannels.h:15` + `.cpp:7`（S00 已建）