# GameplayTasks 常用 API

UE 5.6.1 · C++　`[入]` 表示调用方传入的值。带默认值的参数可省略。`void` 表示无返回值。委托回调在事件发生时执行，不属于函数出参。

## UGameplayTask_WaitDelay · 延时任务

`Tasks/GameplayTask_WaitDelay.h` · 以下为第 33 行的 C++ 引用重载。

```cpp
// 创建并初始化等待任务。调用完成时尚未开始计时。
static UGameplayTask_WaitDelay* TaskWaitDelay(
    IGameplayTaskOwnerInterface& InTaskOwner,  // [入] 任务所有者，传有效的对象引用。
    float Time,                                // [入] 等待时长，单位为秒，按游戏时间计算。
    const uint8 Priority = FGameplayTasks::DefaultPriority  // [入] 调度优先级，默认 127。
);
```

| 参数或结果 | 详细说明 |
| --- | --- |
| `InTaskOwner` | 任务通过该接口取得 `UGameplayTasksComponent`。组件自身也实现了该接口。 |
| `Time` | 大于 0 时，任务激活后开始计时。小于或等于 0 时，安排在计时器下一次处理时回调。 |
| `Priority` | `uint8` 的范围为 0～255。参与优先级调度时，数值越大越靠前。默认值见 `GameplayTaskTypes.h` 第 16 行。 |
| 返回值 `UGameplayTask_WaitDelay*` | 成功时指向已初始化的等待任务，创建失败时可能为 `nullptr`。这个返回值不表示等待已经完成。 |
| `FTaskDelayDelegate OnFinish` · 16、22 | 动态多播委托。回调签名 `void()`，无入参、无返回值。计时到期后先广播，再执行 `EndTask()`。提前取消不会广播完成通知。 |

## UGameplayTask · 任务基类

`GameplayTask.h` · 以下公开接口均无入参。

| 接口 | 返回值与行为 |
| --- | --- |
| `void ReadyForActivation()` · 157 | 提交启动请求。无需调度时直接激活，需要调度时交给组件排队。若没有有效的任务组件，任务结束。 |
| `virtual void ExternalCancel()` · 177 | 从外部请求取消。基类默认调用 `EndTask()`，子类可重写取消行为。 |
| `void EndTask()` · 229 | 结束并清理任务，通知组件停止跟踪。仅调用该函数不会自动广播子类的完成委托。 |
| `EGameplayTaskState GetState() const` · 244 | 返回当前状态。枚举值见下表。 |
| `bool IsActive() const` · 245 | 仅在 `Active` 状态返回 `true`，暂停和等待激活时均为 `false`。 |
| `bool IsPaused() const` · 246 | 仅在 `Paused` 状态返回 `true`。 |
| `bool IsFinished() const` · 247 | 在 `Finished` 状态返回 `true`。正常结束和取消都可能到达该状态。 |

### EGameplayTaskState · 第 22～29 行

| 枚举值 | 状态含义 |
| --- | --- |
| `Uninitialized` | 已创建，尚未完成任务初始化。 |
| `AwaitingActivation` | 已初始化，等待首次激活。 |
| `Active` | 已激活，正在运行。延时任务计时期间也处于此状态。 |
| `Paused` | 已经激活过，当前暂停，可恢复。 |
| `Finished` | 本次任务已经结束。状态本身不记录是否成功。 |

### 生命周期虚函数

| 函数声明与访问级别 | 入参说明 | 调用时机与行为 |
| --- | --- | --- |
| `virtual void Activate()` · `protected` · 162 | 无 | 引擎首次激活任务时调用。调用前任务状态已设为 `Active`。 |
| `virtual void TickTask(float DeltaTime)` · `public` · 171 | **[入]** `DeltaTime` 由组件传入，表示本次更新的时间间隔，单位为秒。 | 任务启用 `bTickingTask` 且处于运行状态时，组件按帧调用。 |
| `virtual void OnDestroy(bool bInOwnerFinished)` · `protected` · 295 | **[入]** `true` 表示任务所有者已结束，`false` 表示经任务自身的结束流程进入清理。这个值不能判断是否取消。 | 任务结束时释放绑定和资源。重写时最后调用父类实现，由父类标记结束并通知组件。 |

## UGameplayTasksComponent · 任务组件

`GameplayTasksComponent.h` · 第 145 行 · `public`

```cpp
// 在组件跟踪的任务列表中按类查询。
bool HasActiveTasks(
    UClass* TaskClass  // [入] 要查询的任务类，传有效的类对象。匹配该类及其子类。
) const;
```

**返回值**　组件的 `KnownTasks` 列表中至少有一个匹配项时返回 `true`，没有匹配项时返回 `false`。UE 5.6.1 的实现按类型检查，未逐个调用 `IsActive()`。如果需要确定某个具体任务此刻是否运行，应看该任务的 `IsActive()`。

## 最简单的使用例子 · 两秒后打开宝箱

这段代码放在 `ATaskChestDemo::BeginPlay()` 里。假设 `Tasks` 是已创建的任务组件，宝箱类已用 `UFUNCTION()` 声明了无参函数 `void OpenChest()`。

```cpp
// 创建等待两秒的任务，此时还没开始计时。
UGameplayTask_WaitDelay* Delay =
    UGameplayTask_WaitDelay::TaskWaitDelay(*Tasks, 2.0f);

if (Delay)
{
    // 先登记回调，两秒后由任务调用当前宝箱的 OpenChest。
    Delay->OnFinish.AddDynamic(this, &ATaskChestDemo::OpenChest);

    // 开始计时，后面的代码可以继续执行。
    Delay->ReadyForActivation();
}
```
