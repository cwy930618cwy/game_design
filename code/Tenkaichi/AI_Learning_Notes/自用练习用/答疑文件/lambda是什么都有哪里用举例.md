# lambda 是什么、都有哪里用（举例子）

> 疑问来源：上一份答疑 `STARTUP_JOB宏是干嘛的有它没它区别.md` 里的 `[this](...){JobFunc;}`
>
> **一句话结论**：lambda 就是**"写在当场、不用起名字的小函数"**——能直接当参数传给别的函数、也能存进变量以后再调用，还能顺手把身边的变量带进去用。

---

## 一、先讲为什么：为什么需要 lambda

假设你要遍历一个 Actor 上所有网格组件，给它们设置材质参数。

**没有 lambda**：你得在类里单独写一个成员函数 `SetParamOnComponent(...)`，然后传函数指针进去。问题是——这个函数要用 `ParameterName`、`ParameterValue` 这两个**调用时才有**的值，怎么办？只能把它们塞进类成员、或者写成全局静态函数，代码就散开了。

**有 lambda**：直接在调用的地方写一个小函数，把周围的变量**就地带进去**：

```cpp
// LyraSystemStatics.cpp:122
TargetActor->ForEachComponent<UMeshComponent>(bIncludeChildActors, [=](UMeshComponent* InComponent)
{
    // 这里直接用外面的 ParameterName / ParameterValue，不用传参、不用塞成员
    InComponent->SetScalarParameterValueOnMaterials(ParameterName, ParameterValue);
});
```

> 🔑 lambda 的价值：**函数写在用的地方，自动带着周围的变量**，不用另外起名、不用改类结构。

---

## 二、语法长什么样：三部分

```cpp
[捕获列表](参数列表) { 函数体 }
 ↑         ↑         ↑
 │         │         └─ 要执行的代码（和普通函数体一样）
 │         └─ 调用时传进来的参数（和普通函数一样）
 └─ 把外面的哪些变量带进来（lambda 独有，普通函数没有）
```

对照真实代码（`LyraAssetManager.cpp:317`）：

```cpp
[This = this, AccumulatedJobValue, JobValue, TotalJobValue](float NewProgress)
{
    const float SubstepAdjustment = FMath::Clamp(NewProgress, 0.0f, 1.0f) * JobValue;
    const float OverallPercentWithSubstep = (AccumulatedJobValue + SubstepAdjustment) / TotalJobValue;
    This->UpdateInitialGameContentLoadPercent(OverallPercentWithSubstep);
}
```

- 捕获：`This`、`AccumulatedJobValue`、`JobValue`、`TotalJobValue`（把外面的 4 个值带进来）
- 参数：`float NewProgress`（调用时传进来的进度值）
- 函数体：算进度并更新加载界面

---

## 三、捕获列表的分类（都有什么写法）

方括号里写什么，决定"能用到外面的哪些变量"。工程里 5 种写法全出现了：

| 写法 | 含义 | 真实例子 |
|---|---|---|
| `[]` | **什么都不带**，纯独立小函数 | `LyraGameInstance.cpp:91` 控制台命令回调 |
| `[=]` | **按值带全部**外面的变量（复制一份） | `LyraSystemStatics.cpp:122,137` 遍历组件 |
| `[this]` | **带整个当前对象**，能调它的成员函数 | `LyraAssetManager.cpp:50` 启动任务；`LyraExperienceManagerComponent.cpp:629` |
| `[变量名]` | **按值带指定的那一个** | `LyraExperienceManagerComponent.cpp:318` `[OnAssetsLoadedDelegate]` |
| `[新名 = 旧名]` | 按值带，并**改名**（C++14 初始化捕获） | `LyraAssetManager.cpp:317` `[This = this, ...]` |

> 还有 `[&]`（按引用带全部）、`[&变量]`（按引用带指定）——本工程没用到，但语法一样。区别：按值是**复制一份**（原值改了不影响它），按引用是**用原变量**（原值改了它也变）。

**为什么 `LyraAssetManager.cpp:317` 要写 `[This = this]` 而不是 `[this]`**：它要**把当时的 this 指针值复制保存**进 lambda；写 `[this]` 语义不同（捕获的是对象本身）。这里顺手改了个名，读起来更清楚。

---

## 四、都有哪里用它（4 类真实用法）

### 4.1 传给"遍历/算法"函数当回调

`LyraSystemStatics.cpp:122,137` — `ForEachComponent`（遍历每个组件时调一次 lambda）：

```cpp
TargetActor->ForEachComponent<UMeshComponent>(bIncludeChildActors, [=](UMeshComponent* InComponent)
{
    InComponent->SetScalarParameterValueOnMaterials(ParameterName, ParameterValue);
});
```

**为什么用**：每个组件都要做同样的事，但又要用外层函数的两个参数——lambda 就地带上最方便。

### 4.2 绑到委托上当回调（最常见）

| 场景 | 文件:行号 | 写法 |
|---|---|---|
| 控制台命令回调 | `LyraGameInstance.cpp:91` | `FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([] (...){...})` |
| 加载取消时回调 | `LyraExperienceManagerComponent.cpp:318` | `FStreamableDelegate::CreateLambda([OnAssetsLoadedDelegate](){...})` |
| 进度更新回调 | `LyraAssetManager.cpp:317` | `SubstepProgressDelegate.BindLambda([...](float NewProgress){...})` |

**为什么用**：委托需要一个"将来被调用的函数"。lambda 可以直接写在绑定处，不用先定义函数再取地址。

### 4.3 存进 `TFunction`，延迟执行

`LyraAssetManager.cpp:50`（你最初疑问的那行）：

```cpp
[this](const FLyraAssetManagerStartupJob& StartupJob, TSharedPtr<FStreamableHandle>& LoadHandle){JobFunc;}
```

这个 lambda **此刻不执行**，被存进 `FLyraAssetManagerStartupJob::JobFunc`（`LyraAssetManagerStartupJob.h:22`，类型是 `TFunction`），等 `DoJob()` 时才跑（`StartupJob.cpp:20`）。

`LyraGameplayCueManager.cpp:65-67` 也是：`TFunction<void()> TheTask;` 存任务，之后执行。

**为什么用**：要把"一段逻辑"当数据存起来、排队、以后再跑——普通函数做不到，lambda 可以。

### 4.4 一次性上下文回调

`LyraExperienceManagerComponent.cpp:629`：

```cpp
FGameFeatureDeactivatingContext Context(TEXT(""), [this](FStringView) { this->OnActionDeactivationCompleted(); });
```

**为什么用**：构造 `Context` 时要给它一个"停用时通知我"的回调，就一句话的事，就地写完，不用为它单起一个函数名。

---

## 五、有它没它区别

| 方面 | 没有 lambda | 有 lambda |
|---|---|---|
| 写在哪 | 要在别处另写函数（成员/静态/全局），调用处只留个函数指针 | 就在调用的地方写，一眼看到"传进去干什么" |
| 用外面的变量 | 得改成类成员、全局变量、或手动塞进结构体 | 捕获列表直接带进来 |
| 起名字 | 必须起函数名，可能只为用一次而起名字 | 匿名，不用起名 |
| 代码位置 | 函数定义在别处，读代码要来回跳 | 逻辑就在调用点，一眼看全 |
| 存起来以后跑 | 要写函数对象/函数指针+单独传状态 | `TFunction` 直接存，状态跟着 lambda 走（`StartupJob.h:22`） |
| 代价 | — | 捕获的变量有生命周期问题：按值捕获的对象若被销毁，以后调用的 lambda 会访问失效数据（`[this]` 尤其要注意对象还活着） |

**关键**：lambda 不是"必须的语法"——上面的事用类成员函数都能做到，但会把代码散到好几个地方。lambda 是**让一次性回调就近写、少起名字、自动带变量**的工具。

---

## 六、几个要记住的点

1. **lambda = 匿名小函数**，写在用的地方，语法 `[捕获](参数){函数体}`。
2. **捕获列表是 lambda 独有的**——这是它和普通函数最大的区别（能带外面的变量）。
3. **`[]` 空捕获**=不带变量；`[=]` 按值带全部；`[this]` 带对象；`[x]` 带指定变量；`[y = x]` 带并改名。
4. **4 类用途**：传给遍历/算法当回调、绑定委托回调、存进 `TFunction` 延迟执行、临时小逻辑就地写。
   - 遍历回调：`LyraSystemStatics.cpp:122`
   - 委托回调：`LyraExperienceManagerComponent.cpp:318`、`LyraGameInstance.cpp:91`、`LyraAssetManager.cpp:317`
   - 存起来延迟执行：`LyraAssetManager.cpp:50`、`LyraAssetManagerStartupJob.h:22`
   - 临时小逻辑：`LyraExperienceManagerComponent.cpp:629`
5. **lambda 本身不是 UE 的东西**，是 C++11 语法；UE 里常配合 `TFunction`、`CreateLambda`、`BindLambda` 使用。
   - `TFunction<void()>` 是"能装 lambda 的盒子"（`LyraGameplayCueManager.cpp:65`）
   - `CreateLambda` / `BindLambda` 把 lambda 变成委托（`LyraGameInstance.cpp:91`、`LyraAssetManager.cpp:317`）

---

## 依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManager.cpp:50` —— `[this]` 启动任务（上一份答疑的疑问处）
- 同文件 `:317-327` —— `[This = this, ...]` 初始化捕获 + `BindLambda`
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraSystemStatics.cpp:122-126,137-141` —— `[=]` 传给遍历函数
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameInstance.cpp:91-114` —— `[]` 空捕获 + `CreateLambda` 控制台命令
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraExperienceManagerComponent.cpp:318-323` —— `[OnAssetsLoadedDelegate]` 委托回调
- 同文件 `:629` —— `[this]` 暂停完成回调
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManagerStartupJob.h:22,35` —— `TFunction` 存 lambda
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraGameplayCueManager.cpp:65-67` —— `TFunction<void()>` 存任务

**相关答疑**
- `STARTUP_JOB宏是干嘛的有它没它区别.md` —— `[this]` 和 `[This = this]` 出现的上下文
