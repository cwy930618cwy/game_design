# 01 — `System\LyraAssetManagerStartupJob.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraAssetManagerStartupJob.h`（**46 行**）+ `.cpp`（**25 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManagerStartupJob.h` + `.cpp`
> **⚠️ S07 第 1 个文件**（12 轮中的第 1 轮），目录 `Source\LyraGame\System\` **已存在**（S06 建）。
> **⚠️ 全工程第一次：`DECLARE_DELEGATE_OneParam` + `TFunction` + `mutable`**。
> **⚠️ 第 12 行宏参数里的 `/*新进度*/` 块注释**（源项目原文 `/*NewProgress*/`）—— 不能删。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是 **AssetManager 启动加载流水线上「一个工位」的描述 + 执行器**。

```text
游戏启动时，AssetManager 要加载一大堆资产（地图、UI、数据表…）
├─ 每个加载步骤就是一个「StartupJob」
├─ 它有个 JobWeight（权重）→ 决定占整个进度条的多少
├─ 它有个 JobFunc（任务本体）→ 真正干活的那个 lambda
└─ 每完成一点就报进度 → 主菜单上那个加载进度条往前走

FLyraAssetManagerStartupJob 就是这个「工位」的数据结构：
┌─ 配置：JobName（名字）/ JobWeight（权重）/ JobFunc（干什么）
├─ 进度：SubstepProgressDelegate（往上报的回调）
├─ 状态：LastUpdate（上次更新时间，用于限频）
└─ 行为：DoJob()（执行）/ UpdateSubstepProgress()
```

**为什么不是 USTRUCT**：

```text
├─ 没有 UPROPERTY / UFUNCTION / 反射需求
├─ 纯 C++ 结构体，能被 Lambda 捕获、能在栈上快速创建
└─ 对比 24/25/26 号那些 USTRUCT —— 那是有反射需求的
```

---

## 二、九个设计要点

### ① `DECLARE_DELEGATE_OneParam`（`.h` 第 12 行）★ 全工程首次

```cpp
DECLARE_DELEGATE_OneParam(FLyraAssetManagerStartupJobSubstepProgress, float /*新进度*/);
```

```text
★ 与 22 号 DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams 是两种不同委托

| 宏 | 特点 | 蓝图可绑 | 多播 |
|---|---|---|---|
| DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams（22 号） | 动态、多播 | ✅ | ✅ |
| DECLARE_DELEGATE_OneParam（本轮） | 普通、单播 | ❌ 仅 C++ | ❌ |

为什么选普通单播：
├─ 只往引擎内部回报进度，只在 C++ 里流转
├─ 不需要反射 → 更轻量
└─ 单播够用：一个任务只有一个进度回调

宏参数（2 个）：
├─ 第 1 个：委托类型名  FLyraAssetManagerStartupJobSubstepProgress
└─ 第 2 个：参数类型 + 参数名注释  float /*新进度*/

★ 参数名写在块注释里：
  C++ 宏参数不能带变量名 → UE 惯例是 `类型 /*参数名*/`
  ★ 这个注释不能删（既是文档又是语义提示）
```

### ② `TFunction<...>`（`.h` 第 22 行）★ 全工程首次

```cpp
TFunction<void(const FLyraAssetManagerStartupJob&, TSharedPtr<FStreamableHandle>&)> JobFunc;
```

```text
★ 全工程第一次用 TFunction（≈ std::function）

├─ 可存放「任意可调用对象」（lambda / 函数指针 / 仿函数）的类型擦除容器
├─ 模板参数是函数签名
├─ 为什么用它：每个启动任务要做的事各不相同
└─ ★ 形参 2 是**非 const 引用**：任务可以从这里面「塞进」它创建的句柄

用法（.cpp 第 20 行）：
    JobFunc(*this, Handle);
    ★ 第一个实参是 *this（const 引用），第二个是 Handle 的引用
```

### ③ `mutable double LastUpdate = 0;`（`.h` 第 29 行）★ 全工程首次

```cpp
mutable double LastUpdate = 0;
```

```text
为什么必须 mutable：
├─ 这个字段在 **const 成员函数**里被改写（第 68 行）
├─ C++ 规则：const 成员函数不能改普通成员
└─ 用 mutable 就能「在 const 函数里合法地改它」

为什么需要这样：
├─ UpdateSubstepProgressFromStreamable 语义上是「读句柄进度并通知」
├─ 调用方不该关心内部改了个时间戳
└─ 所以函数标 const、字段标 mutable
```

### ④ `TSharedPtr` vs `TSharedRef`（`.h` 第 43 / 54 行）

| | `TSharedPtr<T>` | `TSharedRef<T>` |
|---|---|---|
| 可以为空 | ✅ 可以 | ❌ 不能 |
| 用在本文件 | `DoJob()` 返回值 | `UpdateSubstepProgressFromStreamable` 形参 |

```text
为什么 UpdateSubstep 用 TSharedRef：
├─ 由 BindUpdateDelegate 回调，引擎保证回调时句柄一定有效
└─ 用 TSharedRef 省掉判空

为什么 DoJob 返回 TSharedPtr：
└─ 「任务可能没创建句柄」→ 必须能返回空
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
★ 函数体 `{}` 写一行（与 24 号的 `{` 换行 `}` 不同）
★ 三个形参写在同一行（源项目原文，不换行）

★ 两个字段没在初始化列表里：
├─ SubstepProgressDelegate（默认构造后是空委托）
└─ LastUpdate（声明处已给 = 0）
```

### ⑥ `ExecuteIfBound` vs `Execute`（`.h` 第 49 / 66 行）

```cpp
SubstepProgressDelegate.ExecuteIfBound(NewProgress);                // 第 49 行
SubstepProgressDelegate.Execute(StreamableHandle->GetProgress());   // 第 66 行
```

```text
├─ ExecuteIfBound：内部先 IsBound() 再执行，没绑定就跳过
├─ Execute：直接调（内部会 assert 已绑定）

为什么两处不同：
├─ 第 49 行用 ExecuteIfBound —— 简单、安全
├─ 第 66 行前面第 57 行已有 `if (SubstepProgressDelegate.IsBound())` 挡了一道，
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
★ 两个反直觉之处（源项目原文）

① `LastUpdate - Now` 而不是 `Now - LastUpdate`：
   ├─ 正常应是「现在 - 上次」
   ├─ 源项目写成「上次 - 现在」→ 结果恒为负 → if 实际永远为真
   └─ ★ Epic 原文笔误，铁律：照抄，不许修正

② 注释原文提到 `StreamableHandle::GetProgress traverses() a large graph ...`
   └─ 括号写法照译中文
```

### ⑧ `FStreamableUpdateDelegate::CreateRaw`（`.cpp` 第 27 行）

```cpp
Handle->BindUpdateDelegate(FStreamableUpdateDelegate::CreateRaw(this, &FLyraAssetManagerStartupJob::UpdateSubstepProgressFromStreamable));
```

```text
① CreateRaw(this, &类::成员函数)：
   ├─ 第一个实参：对象裸指针（this）
   ├─ 第二个：成员函数地址
   └─ 「Raw」= 不持有智能引用

② 为什么用 CreateRaw：
   ├─ 本结构体是普通 struct（不是 UObject、没有智能指针管理）
   ├─ 不能用 CreateUObject（不是 UObject）
   └─ 只有裸 this → 用 CreateRaw

③ 绑定与解绑成对（第 27 / 31 行）：
   ├─ 第 27 行：绑上
   ├─ 第 29 行：WaitUntilComplete（阻塞等）
   └─ 第 31 行：解绑（传空委托 FStreamableUpdateDelegate()）
```

### ⑨ `WaitUntilComplete(0.0f, false)`（`.cpp` 第 29 行）

```text
├─ 第一个 0.0f：超时秒数 → 0 = 无限等
├─ 第二个 false：超时是否抛异常 → false = 不抛，直接返回
└─ 阻塞式同步等待 —— 启动阶段必须等资源加载完
```

---

## 三、内部结构全景

```text
LyraAssetManagerStartupJob.h（46 行代码 / 72 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "Engine/StreamableManager.h"（7）
├─ DECLARE_DELEGATE_OneParam(...)（12）★ 普通单播委托
├─ /** 负责从可流式句柄上报进度 */（14）★ 已译中文
├─ struct FLyraAssetManagerStartupJob（16）★ 普通 struct
│  ├─ SubstepProgressDelegate（19）
│  ├─ JobFunc（22）★ TFunction
│  ├─ JobName（24）
│  ├─ JobWeight（26）
│  ├─ mutable double LastUpdate = 0;（29）★ mutable
│  ├─ 构造函数（35~39）★ 逗号行首 + {} 单行
│  ├─ DoJob() const 声明（43）
│  ├─ UpdateSubstepProgress（46~50）
│  └─ UpdateSubstepProgressFromStreamable（53~70）
└─ };（71）

LyraAssetManagerStartupJob.cpp（25 行代码 / 39 行含注释）
├─ 版权注释（1）
├─ #include "LyraAssetManagerStartupJob.h"（4）
├─ #include "LyraLogChannels.h"（7）★ S00 已建
├─ DoJob 实现（10~38）
│  ├─ JobStartTime（13）
│  ├─ Handle（16）
│  ├─ UE_LOG 开始（18）
│  ├─ JobFunc(*this, Handle)（20）★ *this
│  ├─ if (Handle.IsValid())（23）
│  │  ├─ BindUpdateDelegate(CreateRaw)（27）
│  │  ├─ WaitUntilComplete(0.0f, false)（29）
│  │  └─ BindUpdateDelegate(空委托)（31）★ 解绑
│  ├─ UE_LOG 结束 + 耗时（35）
│  └─ return Handle（38）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `Engine/StreamableManager.h` | `FStreamableHandle` / `FStreamableUpdateDelegate` / `FPlatformTime` | 引擎 | ✅ |
| `LyraLogChannels.h` | `LogLyra` 日志通道 | **S00 已建** | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），无 json。
2. ⚠️ **`DECLARE_DELEGATE_OneParam`** 是普通单播委托（对比 22 号的动态多播）。
3. ⚠️ **第 12 行 `/*新进度*/`** 块注释（源项目 `/*NewProgress*/` 已译），不能删。
4. ⚠️ **`TFunction` 第二个形参是非 const 引用**（任务往里面塞句柄）。
5. ⚠️ **`mutable`** —— 在 const 函数里改 `LastUpdate`。
6. ⚠️ **`TSharedPtr` / `TSharedRef`** 同时出现 —— 一个可空、一个不可空。
7. ⚠️ **`.h` 第 63 行 `LastUpdate - Now`** 顺序照抄（源项目原文，不要「修正」）。
8. ⚠️ **`.cpp` 第 20 行 `JobFunc(*this, Handle)`** —— `*this` 不是 `this`。
9. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 S07 第 2 轮 `AbilitySystem\LyraGameplayCueManager.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：启动加载流水线上的一个「工位」描述
往后：
├─ S07 第 3 轮 LyraAssetManager 用它：
│   把一组 StartupJob 排队执行，汇总进度更新到 LoadingScreen
└─ S07 12 轮依赖链：
   01 LyraAssetManagerStartupJob  ← 本轮
    ↓
   02 LyraGameplayCueManager
    ↓
   03 LyraAssetManager（用它 → DoJob() 逐个跑）
    ↓
   04~06 GameEngine / GameSession / GameInstance
```

---

**下一步**：S07 第 2 轮 `Source\LyraGame\AbilitySystem\LyraGameplayCueManager.h` + `.cpp`。