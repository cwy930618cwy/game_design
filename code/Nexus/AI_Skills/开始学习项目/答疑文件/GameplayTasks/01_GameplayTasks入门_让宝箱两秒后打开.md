# 第 1 课 · GameplayTasks 能做什么？让宝箱两秒后打开

> UE 5.6.1 · 单机 C++ · 只用 GameplayTasks。第一次读，先看 [三句核心代码](#three) 和 [完整例子](#demo)。

[为什么会回调](#flow) · [有哪些任务和常用函数](#reference) · [动手练习](#exercises) · [本机源码](#source)

## 1. 先看结果，游戏会停下来等两秒吗？

假设你做了一个宝箱。游戏开始时它上着锁，两秒后自动打开。等待期间，玩家还能走动，游戏也可以执行其他代码。我们先用一个布尔变量 `bIsOpen` 代表箱盖是否打开，观察它什么时候从 `false` 变成 `true`。

```text
游戏刚开始    [GT01] 1. Start waiting
紧接着        [GT01] 2. Still running, open=0
约两秒后      [GT01] 3. OpenChest, open=1
```

**最值得看的是第 2 行。** 启动等待任务后，下一行代码马上执行了，此时宝箱还关着。两秒后，任务再通知宝箱执行 `OpenChest()`。所以，凡是要等时间到了才做的事情，都应该写进回调里。

**GameplayTasks 是 UE 管理游戏任务的模块。** 你可以把一件事做成一个对象，交给组件管理。这个对象可以等待、在符合条件时开始、通知别人、被提前取消，最后结束。有多件事抢着控制同一项资源时，组件还可以根据优先级安排先后。

这里的“任务”指一段有开始和结束的游戏逻辑。创建一个任务不会自动开一条后台线程。这个例子靠游戏世界的计时器，到时间再执行回调。

**实测结果。** 本机 UE 5.6.1 临时工程中，前两行在同一帧打印，经过 2.00014 秒游戏时间后触发一次开箱回调，第三秒查询时等待任务已清理。这里计量的是游戏世界经过的时间，启动加载、暂停等情况都会影响你在现实中等了多久。测试工程只替换了示例头文件里的模块导出名。

### 这次具体是谁在做什么？

```text
ATaskChestDemo（关卡里的宝箱 Actor）
├── bIsOpen    记住箱盖是否已经打开
├── Tasks      宝箱身上的任务组件，负责管理任务
└── OpenChest  宝箱自己写的函数，负责把 bIsOpen 改成 true

UGameplayTask_WaitDelay（这一次临时创建的等待任务）
└── OnFinish   时间到了，通知提前登记的函数
```

一个宝箱可以只创建一份任务组件。以后每次想重新等两秒，就创建一个新的等待任务。这个区别对应了两个很像的名字。

| 名字 | 含义 | 在本例里活多久 |
| --- | --- | --- |
| `UGameplayTasksComponent` | 管理多个任务的组件，`Tasks` 有一个 s | 随宝箱创建，一直挂在它身上 |
| `UGameplayTask` | 单个任务的基类，`Task` 没有 s | 本例实际创建它的子类 `UGameplayTask_WaitDelay`，只用这一次 |

<a id="three"></a>

## 2. 先读懂最重要的三句

下面从完整代码里抽出主线，省略了失败检查。先别复制，完整文件在下一节。

```cpp
UGameplayTask_WaitDelay* Delay =
    UGameplayTask_WaitDelay::TaskWaitDelay(*Tasks, 2.0f);

Delay->OnFinish.AddDynamic(this, &ATaskChestDemo::OpenChest);

Delay->ReadyForActivation();
```

### 第一句，创建一份等待任务

把 `TaskWaitDelay(*Tasks, 2.0f)` 读成“给这个任务组件创建一份等待两秒的任务”。

| 写法 | 从哪里来的 | 在这里有什么用 |
| --- | --- | --- |
| `UGameplayTask_WaitDelay` | 引擎已经实现的类 | 专门负责等待一段时间 |
| `::TaskWaitDelay` | 这个类提供的静态函数 | 直接通过类名调用，创建并初始化一个任务 |
| `Tasks` | 宝箱构造函数中创建的组件 | 让任务能找到管理它的组件和游戏世界 |
| `*Tasks` | 对组件指针解引用 | 取到它指向的组件对象，交给接收引用的参数 |
| `2.0f` | 我们自己填的数 | 等待 2 秒，`f` 表示这是一个 `float` 浮点数 |
| `UGameplayTask_WaitDelay* Delay` | 等号左边新声明的局部变量 | 接住函数返回的任务指针，后面用 `->` 访问它的成员 |

注意两处星号。`UGameplayTask_WaitDelay* Delay` 里的 `*` 说明变量保存指针，`*Tasks` 里的 `*` 则是在使用指针，取出它指向的对象。

**为什么这里传组件，不能照着别的代码直接写 `this`？** 看本机 `Classes/Tasks/GameplayTask_WaitDelay.h` 第 33 行。省略模块导出标记后，本例调用的版本如下。

```cpp
static UGameplayTask_WaitDelay* TaskWaitDelay(
    IGameplayTaskOwnerInterface& InTaskOwner,
    float Time,
    const uint8 Priority = FGameplayTasks::DefaultPriority);
```

- 第一个参数需要一个实现了 `IGameplayTaskOwnerInterface` 的对象。这个接口约定了“去哪里找任务组件、对应哪个 Actor”等问题。`UGameplayTasksComponent` 已经实现了它，普通的 `ATaskChestDemo` 没有实现它，所以传 `*Tasks`。
- 第二个参数接到 `2.0f`。引擎把它保存到这次等待任务里。
- 第三个参数没有写，编译器就使用默认值。本机这个 C++ 重载的默认优先级是 `127`，定义在 `Public/GameplayTaskTypes.h` 第 16 行。头文件第 31 行的另一个版本默认写着 `192`，两行的第一个参数类型不同。

执行完这句，任务已经创建好，**还没有开始计时**。

### 第二句，告诉任务到点后找谁

```cpp
Delay->OnFinish.AddDynamic(this, &ATaskChestDemo::OpenChest);
```

把这句读成“这份等待任务完成时，请调用当前这个宝箱的 `OpenChest`”。

| 写法 | 用白话怎么读 |
| --- | --- |
| `Delay->` | 找到刚才创建的那份任务 |
| `OnFinish` | 这份任务上专门用来发送完成通知的委托变量 |
| `AddDynamic` | 把一个对象和它的一个成员函数登记进去 |
| `this` | 当前这个宝箱实例。假如场上有十个宝箱，这里就能确定要打开哪个 |
| `&ATaskChestDemo::OpenChest` | 指定到时候要调用的成员函数。这里的 `&` 是取成员函数地址 |

为什么不写 `OpenChest()`？加括号调用就会**现在开箱**。这里先登记对象和函数，到时间才调用。熟悉 JavaScript 的话，可以把它理解成先注册一个事件监听函数。

`OnFinish` 接收的是无参数、无返回值的回调。因此宝箱里写 `void OpenChest();`，并在上方加 `UFUNCTION()`，让 UE 的动态委托能找到它。这里的 `OnFinish` 由等待任务这个子类自己定义，其他种类的任务可以有不同的通知。

### 第三句，准备好了，请开始

```cpp
Delay->ReadyForActivation();
```

前两句把时间和回调都设好了，这句才提交启动请求。这个简单的等待任务不抢资源，通常马上进入 `Activate()`，里面设置计时器。设置完计时器就返回，`BeginPlay()` 接着打印第 2 行。

**记住这个顺序就能读懂本例。** 创建任务 → 绑定回调 → 请求启动。先绑定可以避免错过那些一激活就立即完成的任务。

<a id="demo"></a>

## 3. 完整示例，跟着文件一行一行看

这两个文件在本课的 [示例文件夹](./示例/) 中，方便你边读边改。只想看原理，可以直接往下读。要在 Nexus 里亲手运行，按本节末尾的步骤操作。

### [TaskChestDemo.h](./示例/TaskChestDemo.h) 定义宝箱拥有什么

```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TaskChestDemo.generated.h"

class UGameplayTasksComponent;

UCLASS()
class NEXUS_API ATaskChestDemo : public AActor
{
    GENERATED_BODY()

public:
    ATaskChestDemo();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Demo")
    TObjectPtr<UGameplayTasksComponent> Tasks;

    UPROPERTY(VisibleInstanceOnly, Category = "Demo")
    bool bIsOpen = false;

    UFUNCTION()
    void OpenChest();
};
```

| 从上往下读 | 作用 |
| --- | --- |
| `#pragma once` | 防止同一个头文件在一次编译中反复展开 |
| `CoreMinimal.h`、`GameFramework/Actor.h` | 引入基础类型和父类 `AActor` 的定义 |
| `TaskChestDemo.generated.h` | UE 为这个头文件生成的代码。它要放在本头文件所有 `#include` 的最后 |
| `class UGameplayTasksComponent;` | 先告诉编译器存在这个类。这里只声明指向它的成员，完整定义留到 `.cpp` 里引入 |
| `UCLASS()`、`GENERATED_BODY()` | 让 UE 的反射系统认识这个类，生成相应的支持代码 |
| `class NEXUS_API ATaskChestDemo : public AActor` | 在 Nexus 模块里定义一个能放进关卡的 Actor。`NEXUS_API` 是模块的导出标记 |
| `public:` 下的 `ATaskChestDemo();` | 构造函数的声明。创建对象时会用到它 |
| `protected:` 下的 `BeginPlay() override` | 重写父类的开始游戏函数。运行时由引擎调用，`override` 让编译器核对你有没有写对 |
| `private:` | 下面的成员只供这个类内部直接使用。三个访问标记后都要有英文冒号 |
| `TObjectPtr<UGameplayTasksComponent> Tasks;` | 保存组件引用，构造函数和 `BeginPlay` 都能用它。上面的 `UPROPERTY` 让 UE 跟踪并显示这个属性 |
| `bool bIsOpen = false;` | 每个新宝箱默认关闭。`VisibleInstanceOnly` 方便在运行时观察这个实例的值 |
| `UFUNCTION() void OpenChest();` | 声明一个能被动态委托调用的开箱函数，实际逻辑写在下一份文件里 |

### [TaskChestDemo.cpp](./示例/TaskChestDemo.cpp) 决定什么时候做事

```cpp
#include "TaskChestDemo.h"

#include "Components/SceneComponent.h"
#include "GameplayTasksComponent.h"
#include "Tasks/GameplayTask_WaitDelay.h"

ATaskChestDemo::ATaskChestDemo()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
    Tasks = CreateDefaultSubobject<UGameplayTasksComponent>(TEXT("Tasks"));
}

void ATaskChestDemo::BeginPlay()
{
    Super::BeginPlay();

    UGameplayTask_WaitDelay* Delay =
        UGameplayTask_WaitDelay::TaskWaitDelay(*Tasks, 2.0f);

    if (!Delay)
    {
        UE_LOG(LogTemp, Error, TEXT("[GT01] Cannot create delay task"));
        return;
    }

    Delay->OnFinish.AddDynamic(this, &ATaskChestDemo::OpenChest);

    UE_LOG(LogTemp, Display, TEXT("[GT01] 1. Start waiting"));
    Delay->ReadyForActivation();
    UE_LOG(LogTemp, Display, TEXT("[GT01] 2. Still running, open=%d"), bIsOpen ? 1 : 0);
}

void ATaskChestDemo::OpenChest()
{
    bIsOpen = true;
    UE_LOG(LogTemp, Display, TEXT("[GT01] 3. OpenChest, open=%d"), bIsOpen ? 1 : 0);
}
```

把这三个函数分开读，就知道哪些代码只做准备，哪些代码会晚一点发生。

| 函数 | 谁调用 | 它具体做了什么 |
| --- | --- | --- |
| `ATaskChestDemo::ATaskChestDemo()` | UE 构造对象时调用 | 创建一个用于摆放位置的根组件 `Root`，再创建任务组件 `Tasks` |
| `ATaskChestDemo::BeginPlay()` | 关卡开始运行或运行中生成这个 Actor 时，由引擎调用 | `Super::BeginPlay()` 先执行父类逻辑，然后创建任务。`!Delay` 表示没拿到任务。遇到这种情况就打印错误并返回。正常时绑定、启动并继续执行 |
| `ATaskChestDemo::OpenChest()` | 等待任务到点后，通过 `OnFinish` 调用 | 把 `bIsOpen` 改成 `true`，打印第 3 条日志 |

`UE_LOG` 把消息写进输出日志。`%d` 是整数占位符，`bIsOpen ? 1 : 0` 表示“开了就填 1，关着就填 0”。本例只模拟开关状态，没有给 Actor 添加宝箱模型，运行时请看日志或详情面板。

### 怎么放进 Nexus 运行？

1. 我检查了 [Nexus.Build.cs](../../../../Source/Nexus/Nexus.Build.cs)，现有的 `PrivateDependencyModuleNames` 已包含 `"GameplayTasks"`。这一步已经完成，无需重复添加。
2. 将本课 `示例` 中的 `TaskChestDemo.h` 和 `TaskChestDemo.cpp` 一起复制到 `Source/Nexus/GameplayTasksDemo/`。文件夹可以新建。课程目录里的文件本身不会被 UE 自动编译。
3. 保存编辑内容并关闭 UE 编辑器。新增了反射类，建议在 `Nexus.sln` 中选 `Development Editor / Win64`，生成 Nexus 项目。若看不到新文件，可右键 `Nexus.uproject` 重新生成项目文件。
4. 编译通过后打开项目。单机播放，点一下游戏画面，按 `~` 打开游戏控制台，输入下面这一行。每执行一次就临时生成一个宝箱，不用保存关卡。

```text
Summon /Script/Nexus.TaskChestDemo
```

5. 在「输出日志」里搜索 `GT01`。如果当前游戏模式不支持这条命令，也可以停止播放，在内容浏览器显示「C++ 类」，找到 `TaskChestDemo`，拖一个到关卡再播放。两种方法选一种，避免出现两套日志。

<a id="flow"></a>

## 4. BeginPlay 已经结束了，为什么两秒后还会调用 OpenChest？

`Delay` 是一个局部变量，它只在 `BeginPlay` 里可见。`Delay` 指向的任务对象与这个局部变量有各自的生命周期。任务激活后，组件会在 `KnownTasks` 中保存对它的引用。`BeginPlay` 返回后，等待任务依然可以活着。

顺着本机源码，整件事可以分成两段。

```text
现在，宝箱开始运行
  BeginPlay()
    ├─ TaskWaitDelay(*Tasks, 2.0f)       创建任务，记住任务主人和时间
    ├─ OnFinish.AddDynamic(...)          记住要通知哪个对象的哪个函数
    ├─ 打印第 1 行
    ├─ ReadyForActivation()
    │    └─ PerformActivation()
    │         ├─ 把任务状态设为 Active
    │         ├─ Activate()              向游戏世界登记一个一次性计时器
    │         └─ 通知组件跟踪仍在运行的任务
    └─ 打印第 2 行，BeginPlay 返回

约两秒后，游戏世界的计时器到点
  OnTimeFinish()
    ├─ OnFinish.Broadcast()
    │    └─ 这个宝箱的 OpenChest()       改状态，打印第 3 行
    └─ EndTask()                         结束本次任务，通知组件清理
```

最关键的是 `Private/Tasks/GameplayTask_WaitDelay.cpp` 第 56～60 行。这是引擎给等待任务写好的结束逻辑。

```cpp
void UGameplayTask_WaitDelay::OnTimeFinish()
{
    OnFinish.Broadcast();
    EndTask();
}
```

现在就能回答三个常见问题。

- **为什么我没有写 `OpenChest();`，它还是执行了？** 你之前通过 `AddDynamic` 登记了它。计时器到点后，`Broadcast()` 会调用登记好的函数。
- **开箱时任务已经结束了吗？** 在本例的 `OpenChest()` 执行期间，广播还没返回，下一句 `EndTask()` 还没开始。等回调返回，任务才结束。
- **我要在 `OpenChest()` 里再写一遍 `EndTask()` 吗？** 不用。这个等待任务已经负责收尾。只调用 `EndTask()` 本身也不会替你发送 `OnFinish` 通知。

任务状态的定义在 `Classes/GameplayTask.h` 第 22～29 行。普通的两秒等待沿着下面的箭头走。

```text
Uninitialized  →  AwaitingActivation  →  Active  →  Finished
刚创建             已初始化，等启动          运行中      已结束
```

另外还有一个状态 `Paused`，表示暂停。例如有资源冲突时，已经激活的任务可能先暂停，稍后恢复到 `Active`。宝箱等待的两秒里任务处于 `Active`，它正在执行的事情恰好就是等时间过去。

<a id="reference"></a>

## 5. 这个模块还提供了什么？

### 5.1 什么时候值得写成任务？

- 想立刻改一个值，例如开箱时把 `bIsOpen` 设为 `true`，在普通函数里完成就够了。
- 只想过两秒调用一次函数，直接用 UE 的计时器也可以。本例特意选用最简单的等待任务，让你能看清任务从创建到结束的每一步。
- 需要在多处复用同一段等待逻辑、途中取消、限制子任务用时，或协调多件事的执行顺序时，任务对象和组件就能派上用场。

下面按你在引擎源码中会看到的名字整理。

| 想了解什么 | 名字 | 你会在什么时候遇到它 |
| --- | --- | --- |
| 怎么写一类新任务 | `UGameplayTask` | 例如做一个“按住按钮两秒，中途松手就取消”的任务，可以从这个基类派生 |
| 谁管理这些任务 | `UGameplayTasksComponent` | 挂在 Actor 上，跟踪任务，按需进行资源调度，给需要逐帧更新的任务分发 Tick |
| 任务怎么找到自己的组件 | `IGameplayTaskOwnerInterface` | 提供 `GetGameplayTasksComponent`、`GetGameplayTaskOwner` 等约定。组件和任务基类都实现了它，因此任务也可以拥有子任务 |
| 多个任务要抢的是哪样东西 | `UGameplayTaskResource` | 定义一种供调度使用的资源类别，例如“控制机械臂” |
| 一组资源怎么记录 | `FGameplayResourceSet` | 记录某个任务需要或者声明占用的若干种资源 |
| 当前走到哪一步了 | `EGameplayTaskState` | 读取任务的当前状态，例如 `Active`、`Paused` |
| 这次提交任务得到什么结果 | `EGameplayTaskRunResult` | 使用组件的 `RunGameplayTask` 时可能得到 `Success_Active`、`Success_Paused`、`Success_Finished` 等结果。它和当前状态是两种信息 |

### 5.2 本机 `Classes/Tasks` 目录下的四种现成任务

| 类名 | 能做什么 | 举个例子 |
| --- | --- | --- |
| **`UGameplayTask_WaitDelay`** | 等指定时长，到点广播 `OnFinish` | 本课的宝箱等两秒打开 |
| `UGameplayTask_TimeLimitedExecution` | 给一个子任务设置最长执行时间。子任务先结束会收到 `OnFinished`，超时会收到 `OnTimeExpired` | 等设备回应，最多等五秒。如果第二秒就收到回应，可以提前结束 |
| `UGameplayTask_ClaimResource` | 声明占用一种或多种任务资源，直到任务释放它们 | 维修期间占用机械臂的控制权，让也需要该资源的搬运任务等待 |
| `UGameplayTask_SpawnActor` | 通过开始生成、完成生成两个阶段创建 Actor，提供成功和失败通知 | 在指定位置生成奖励道具。可以看 `BeginSpawningActor` 和 `FinishSpawningActor` 的分工 |

**等待两秒和最多等两秒有区别。** 前者是到时间就通知你。后者还要有一件真正要做的事，也就是子任务。子任务可以先完成。只给 `TimeLimitedExecution` 填一个时间而没有子任务，本机实现会直接结束。

### 5.3 常用函数按使用场景查

| 你要做的事 | 找哪个成员 | 谁在用 |
| --- | --- | --- |
| 创建等待任务 | `UGameplayTask_WaitDelay::TaskWaitDelay(...)` | 宝箱 |
| 订阅完成通知 | `Delay->OnFinish.AddDynamic(...)` | 宝箱，针对这个等待任务 |
| 让初始化好的任务开始 | `ReadyForActivation()` | 调用者。它会判断可否直接激活、是否需要排队 |
| 查看进度 | `GetState()`、`IsActive()`、`IsPaused()`、`IsFinished()` | 持有有效任务引用的代码 |
| 查看组件是否正跟踪某类任务 | `Tasks->HasActiveTasks(UGameplayTask_WaitDelay::StaticClass())` | 想检查是否已有等待任务的宝箱。它按类查询，同类的其他等待任务也会算进去 |
| 提前取消 | `ExternalCancel()` | 外部发出取消请求。基类默认调用 `EndTask()`，子类可以自定义处理 |
| 在任务内部收尾 | `EndTask()` | 通常由任务自己在工作完成后调用。结束后要重新执行就新建一份 |
| 编写自定义任务的开始逻辑 | 重写 `Activate()` | 写任务类的人。比如在这里设定计时器或开始监听输入 |
| 编写每帧更新逻辑 | 启用 `bTickingTask` 并重写 `TickTask(float DeltaTime)` | 需要逐帧更新的任务。`WaitDelay` 直接用计时器 |
| 清理自己绑定的监听、计时器等 | 重写 `OnDestroy(bool bInOwnerFinished)` | 自定义任务负责清理，最后调用 `Super::OnDestroy(bInOwnerFinished)` |

本课直接对已初始化的任务调用 `ReadyForActivation()`。读到其他源码里的 `UGameplayTasksComponent::RunGameplayTask(...)`，可以把它理解成另一种提交入口。这个函数内部也会调用 `ReadyForActivation()`，同一个任务不用手动提交两次。

### 5.4 两件事同时发生，谁先做？

假设工厂里同一台机械臂既要搬箱子，又要执行紧急避障。两件事都交给同一个任务组件管理，并在任务里声明它们需要和占用同一种“机械臂控制”资源。

| 时刻 | 组件看到了什么 | 调度结果 |
| --- | --- | --- |
| ① | 只有搬运任务，优先级 50 | 搬运开始 |
| ② | 避障任务加入，优先级 200，也占用机械臂控制 | 默认调度下，搬运暂停，避障开始 |
| ③ | 避障结束，释放该资源 | 如果没有别的冲突，搬运恢复 |

`RequiredResources` 表示“我开始或继续工作前，需要哪些资源可用”。`ClaimedResources` 表示“我声明占用哪些资源，会影响后面的任务”。优先级数字越大，排得越靠前。同一优先级下，新任务排在前面还是后面，还要看 `ResourceOverlapPolicy`。

要让这个例子真的控制机械臂，还得在任务暂停和恢复时处理机械臂的运动。组件看得懂资源声明和任务状态，实际控制机械臂的代码由你写。

**回到宝箱。** 两个普通的 `WaitDelay` 没有声明要争抢资源。你同时启动一个两秒和一个五秒的等待任务，它们可以一起计时。给五秒任务填一个更大的优先级，也不会自动让两秒任务排到它后面。

<a id="exercises"></a>

## 6. 做两个改动，验证你真的看懂了

每次只改一个地方，测试完恢复原样。下面两种情况都在临时工程中用相同的任务接口验证过。

### 实验 A，把时间改为零

把 `TaskWaitDelay(*Tasks, 2.0f)` 改成 `TaskWaitDelay(*Tasks, 0.0f)`。先猜一下第 2、3 行谁先打印。

本机 UE 5.6.1 对小于等于零的时间使用 `SetTimerForNextTick`，回调留到计时器下一次处理时执行，顺序依然是 1 → 2 → 3。实测启动那一帧没有同步触发回调，下一帧触发了一次。去 `Private/Tasks/GameplayTask_WaitDelay.cpp` 第 44～52 行就能看到这个分支。

### 实验 B，时间没到就取消

恢复两秒，在 `Delay->ReadyForActivation();` 后紧接着加一行。

```cpp
Delay->ExternalCancel();
```

预期只看到第 1、2 行，宝箱保持关闭。等待任务沿用基类的取消处理，提前结束。正常完成通知是在 `OnTimeFinish()` 中发出的，取消时没有走这个函数。实测三秒后，被取消的任务共触发了 0 次完成回调。

如果以后要等玩家走远了再取消，可以把任务保存成成员弱指针 `TWeakObjectPtr<UGameplayTask_WaitDelay>`，取消之前用 `Get()` 确认任务仍有效。别把本例里的局部裸指针长期留着使用。

### 出现问题，按日志排查

| 现象 | 第一步查什么 |
| --- | --- |
| 一条 `GT01` 都没有 | 文件是不是还在笔记目录？项目是否编译通过？关卡中有没有真正生成 `TaskChestDemo`？ |
| 提示找不到头文件 | 核对 `GameplayTasks` 模块依赖，以及 `#include "Tasks/GameplayTask_WaitDelay.h"` 中的 `Tasks/` 目录 |
| 提示绑定函数有问题 | 确认 `OpenChest` 上面有 `UFUNCTION()`，返回值是 `void`，没有参数 |
| 有 1、2，没有 3 | 确认已经绑定回调、调用了 `ReadyForActivation()`，没有提前取消或停止播放，游戏也没暂停 |
| 刚开始就打开了 | 检查有没有在 `BeginPlay` 里直接调用 `OpenChest()`，或者把开箱代码写在 `ReadyForActivation()` 后面 |
| 每条消息出现两次 | 先检查是否在关卡里放了一份，又用 `Summon` 生成了一份 |

<a id="source"></a>

## 7. 想亲自读源码，按这条顺序看

在本机打开下面的目录。表中行号按 UE 5.6.1 核对，换版本后可直接搜函数名。

```text
D:\ue5\Epic Games\UE_5.6\Engine\Source\Runtime\GameplayTasks
```

| 顺序 | 相对路径和行号 | 只追一个问题 |
| --- | --- | --- |
| ① | `Classes/Tasks/GameplayTask_WaitDelay.h` 第 16～33 行 | `OnFinish` 是什么类型？`TaskWaitDelay` 需要几个参数？ |
| ② | `Private/Tasks/GameplayTask_WaitDelay.cpp` 第 28～60 行 | 时间存在哪里？谁设了计时器？谁广播并结束？ |
| ③ | `Private/GameplayTask.cpp` 第 58～100、277～298 行 | 初始化与启动有什么区别？谁调用了 `Activate()`？ |
| ④ | `Classes/GameplayTasksComponent.h` 第 97～116、145～154 行 | 运行中的任务存在哪里？这个组件为什么能做任务主人？ |
| ⑤ | `Private/GameplayTask.cpp` 第 167～223 行 | 取消和正常结束各自会走到哪里？ |
| ⑥ | `Private/GameplayTasksComponent.cpp` 第 471～520、536～586 行 | 任务怎么按优先级排序？资源冲突时怎么选？ |

还可以查 Epic 的 [GameplayTasks 模块索引](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/GameplayTasks?lang=en-US)、[UGameplayTask 接口](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/GameplayTasks/UGameplayTask) 和 [TaskWaitDelay 的两个重载](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/GameplayTasks/UGameplayTask_WaitDelay/TaskWaitDelay)。在线页面可能默认显示更新版本，本课用的是本机源码。

**最后自测一句。** 如果想让宝箱打开时播放声音，应该把播放代码写在哪里？

写进 `OpenChest()`。写在 `ReadyForActivation()` 的下一行，声音会在宝箱还关着的时候就响。
