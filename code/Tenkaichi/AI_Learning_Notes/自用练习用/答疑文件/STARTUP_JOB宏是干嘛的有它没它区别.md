# `STARTUP_JOB` / `STARTUP_JOB_WEIGHTED` 是干嘛的（举例子 + 有它没它区别）

> 疑问来源：`LyraAssetManager.cpp:49-52`
> ```cpp
> #define STARTUP_JOB_WEIGHTED(JobFunc, JobWeight) StartupJobs.Add(FLyraAssetManagerStartupJob(#JobFunc, [this](const FLyraAssetManagerStartupJob& StartupJob, TSharedPtr<FStreamableHandle>& LoadHandle){JobFunc;}, JobWeight))
> #define STARTUP_JOB(JobFunc) STARTUP_JOB_WEIGHTED(JobFunc, 1.f)
> ```
>
> **一句话结论**：这两个宏是**"把一条启动任务排队登记"的快捷写法**——写一行，就等于往 `StartupJobs` 数组里塞一条任务（带名字、带权重、带可执行的 lambda），等后面 `DoAllStartupJobs()` 统一跑。

---

## 一、先讲为什么：为什么需要"排队"而不是直接调用

游戏启动时要做几件耗时的事：

- 初始化 GAS 的 Cue 管理器（`InitializeGameplayCueManager()`）
- 加载全局游戏数据资产（`GetGameData()`）

这些事有个共同特点：**耗时不确定**（可能 0.1 秒，也可能 3 秒），而且**加载界面要显示进度条**。

如果直接挨个调用：

```cpp
InitializeGameplayCueManager();   // 跑完才继续
GetGameData();                    // 跑完才继续
```

能跑通，但**进度条只能"0% → 100%"跳一下**——因为没人告诉加载界面"现在进行到哪一步了、每一步占多少比例"。

Lyra 的解法：不直接调用，先**排队登记**，再把队列统一执行，执行时按**权重**算进度：

```cpp
STARTUP_JOB(InitializeGameplayCueManager());          // 权重 1
STARTUP_JOB_WEIGHTED(GetGameData(), 25.f);            // 权重 25
DoAllStartupJobs();                                   // 统一跑 + 算进度
```

（`LyraAssetManager.cpp:165,169,173`）总权重 = 1 + 25 = 26，所以 Cue 初始化占 1/26 ≈ 3.8%，GameData 加载占 25/26 ≈ 96.2%——**加载界面就能按这个比例平滑推进**。

> 🔑 核心动机：**把"做什么"和"什么时候做、进度怎么算"分开**。宏负责登记，`DoAllStartupJobs()` 负责调度。

---

## 二、宏展开：写一行，实际干了三件事

拿你工程里的真实调用 `STARTUP_JOB(InitializeGameplayCueManager())` 展开看（`STARTUP_JOB` 先转成 `STARTUP_JOB_WEIGHTED(..., 1.f)`）：

```cpp
// 展开后（等价形式）
StartupJobs.Add(
    FLyraAssetManagerStartupJob(
        "InitializeGameplayCueManager()",                  // ① 任务名：#JobFunc 把源码文本变成字符串
        [this](const FLyraAssetManagerStartupJob& StartupJob,
               TSharedPtr<FStreamableHandle>& LoadHandle)
        {
            InitializeGameplayCueManager();                // ② 任务本体：包成 lambda，此刻【不执行】
        },
        1.f                                                // ③ 权重
    )
);
```

一个宏干了三件普通代码写起来很啰嗦的事：

| # | 干了什么 | 靠什么语法 |
|---|---|---|
| ① | 自动把 `InitializeGameplayCueManager()` 这段**源码文字**变成任务名字符串 | `#JobFunc`（宏的字符串化操作符） |
| ② | 把函数调用**包成 lambda 存起来**，现在不执行，等 `DoJob()` 时才跑 | `[this](...){ JobFunc; }` + `TFunction` |
| ③ | 把权重一起塞进 `FLyraAssetManagerStartupJob` 构造参数 | `JobWeight` |

存进的地方 `StartupJobs` 是 `TArray<FLyraAssetManagerStartupJob>`（`LyraAssetManager.h:149`）。

任务本体 `JobFunc` 的类型（`LyraAssetManagerStartupJob.h:22`）：

```cpp
TFunction<void(const FLyraAssetManagerStartupJob&, TSharedPtr<FStreamableHandle>&)> JobFunc;
```

执行时（`LyraAssetManagerStartupJob.cpp:20`）才真正调用：`JobFunc(*this, Handle);`

---

## 三、两个宏的区别：就差一个权重

| 宏 | 权重 | 用途 | 例子 |
|---|---|---|---|
| `STARTUP_JOB_WEIGHTED(JobFunc, JobWeight)` | 你指定 | 耗时差异大的任务，按真实耗时给权重 | `GetGameData()` 给 25（`LyraAssetManager.cpp:169`） |
| `STARTUP_JOB(JobFunc)` | 固定 `1.f` | 普通任务，不讲究进度占比 | `InitializeGameplayCueManager()`（`:165`） |

`STARTUP_JOB` 只是 `STARTUP_JOB_WEIGHTED` 的简写（`LyraAssetManager.cpp:52` 里直接转发，权重写死 `1.f`），**没有第二套逻辑**。

权重怎么用：

```
Cue 初始化    权重 1   → 占总进度 1/26
GetGameData   权重 25  → 占总进度 25/26
                             ↓
DoAllStartupJobs() 第一遍累加总权重（:303-307）
第二遍每跑完一个，按权重算百分比喂给加载界面（:312-339）
```

---

## 四、有它没它区别（重点）

**没它**：直接在 `StartInitialLoading()` 里调用两个函数。

```cpp
void ULyraAssetManager::StartInitialLoading()
{
    Super::StartInitialLoading();
    InitializeGameplayCueManager();   // 直接跑
    GetGameData();                    // 直接跑
}
```

**有它**：用宏排队 + `DoAllStartupJobs()` 统一跑。

| 方面 | 没它（直接调用） | 有它（STARTUP_JOB 排队） |
|---|---|---|
| **进度条** | 只能 0% → 100% 跳变，中间不知道进行到哪 | 按权重算出 3.8% / 96.2%，还能读流式句柄的子进度（`:317-327`） |
| **任务名日志** | 得手写 `UE_LOG`，改函数名要同步改字符串 | `#JobFunc` 自动取源码文本，日志直接打印 `Startup job "GetGameData()" starting`（`StartupJob.cpp:18`） |
| **延迟执行** | 写在哪就立刻跑在哪 | 登记时不跑，`DoJob()` 时才跑（`StartupJob.cpp:20`），顺序和时机可统一控制 |
| **异步等待** | 每个函数自己处理 `FStreamableHandle` | 框架统一绑回调 + `WaitUntilComplete` + 解绑（`StartupJob.cpp:23-32`） |
| **耗时统计** | 每个函数自己记 | 框架统一打 "took X seconds"（`StartupJob.cpp:35`） |
| **服务器/客户端分流** | 每个函数自己判断 | 服务器直接跑、客户端带进度回调，统一在 `DoAllStartupJobs()` 里分流（`:285-348`） |
| **空队列处理** | 没这个需求 | 没任务时直接报 100%（`:343-347`） |

**最关键的一条**：如果用普通函数 `AddStartupJob(InitializeGameplayCueManager(), 1.f)`，`InitializeGameplayCueManager()` 会**当场执行**，而且函数内部**拿不到 `"InitializeGameplayCueManager()"` 这个源码文本当名字**。只有宏的 `#` 能在编译前把源码文字变成字符串，只有宏的 lambda 包装能把"调用"变成"稍后执行的任务"。

> ⚠️ 注意：这里的"没它"不是"程序跑不起来"——直接调用两个函数**功能上也能加载成功**，丢的是**进度显示、统一调度、自动日志和异步等待**。宏是为了启动体验和可维护性，不是为了编译通过。

---

## 五、几个要记住的点

1. **宏 = 排队登记**，不是立即执行；真正执行在 `DoAllStartupJobs()`（`:173`）→ `DoJob()`（`StartupJob.cpp:10`）。
2. **`#JobFunc` 是字符串化**，把调用处的源码文本变成任务名——这是必须用宏、不能用普通函数的根本原因。
3. **lambda 捕获 `this`**，所以任务里能调用 `ULyraAssetManager` 的成员函数。
4. **`STARTUP_JOB` 是权重=1 的简写**，两个宏共用一个实现，没有第二套逻辑。
5. **权重决定进度占比**：`GetGameData()` 给 25，说明它比 Cue 初始化重得多。
6. **有它没它的差别在"进度/日志/调度"**，不在"能不能加载成功"。

---

## 依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManager.cpp:49-52` —— 疑问处（两个宏定义）
- 同文件 `:156-174` —— `StartInitialLoading()` 里的两处调用 + `DoAllStartupJobs()`
- 同文件 `:277-355` —— `DoAllStartupJobs()` 完整调度（权重累加、进度回调、服务器分流、清空队列）
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManager.h:149` —— `StartupJobs` 队列声明
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManagerStartupJob.h:16-72` —— 任务结构体（构造函数、`TFunction`、进度委托、限频）
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManagerStartupJob.cpp:10-39` —— `DoJob()` 执行与异步句柄处理
