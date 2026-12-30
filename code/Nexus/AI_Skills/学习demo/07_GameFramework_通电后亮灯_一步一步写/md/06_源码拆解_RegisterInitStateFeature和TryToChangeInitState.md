# 06 源码拆解 · 拆开看 RegisterInitStateFeature 和 TryToChangeInitState

[第 04 步 · 登记](./04_电源OnRegister_向管理器登记.md) · [第 06 步 · 请求切换](./06_电源BeginPlay_谁发起第一次检查.md) · [上一张调用图](./06_图解_从电源BeginPlay到写入Spawned.md) · [学习目录](./学习目录.md)

打开 [你写的 InitStateLamp.cpp](../Source/LyraGame/Tests/InitStateLamp.cpp)。假设关卡里的灯叫**灯 A**，它身上的 `Power` 组件叫**电源 A**。今天只看这两个方法，读完不用往工程里加代码。

| 你的调用 | UE 最后把什么写进管理器 | 执行完的结果 |
|---|---|---|
| [第 43 行 RegisterInitStateFeature()](../Source/LyraGame/Tests/InitStateLamp.cpp#L43) | `Implementer = 电源 A` | 已经知道谁负责 `LampPower`，阶段还是空的。 |
| [第 66 行 TryToChangeInitState(...Spawned)](../Source/LyraGame/Tests/InitStateLamp.cpp#L66) | 允许切换后，写入 `CurrentState = Spawned`，同时保存实现对象。 | 电源 A 的阶段变成 `Spawned`，灯仍然关着。 |

两个方法都由你在 [头文件第 24 行](../Source/LyraGame/Tests/InitStateLamp.h#L24) 继承的 `IGameFrameworkInitStateInterface` 提供。本文保留 UE 5.6 的原代码语句，把注释换成中文。行号对应你电脑上的原文件。

## 一、先拆 RegisterInitStateFeature()

### 1. 你一个参数都没传，UE 怎么知道要登记谁？

你在 `ULampPowerComponent::OnRegister()` 里写了这一句。

```cpp
// 当前正在执行这句的是灯 A 身上的电源组件。
RegisterInitStateFeature();
```

在这里，前面省略了 `this->`。用大白话读，就是“**让当前这个电源组件去登记自己**”。`this` 指电源 A，`GetOwner()` 才返回灯 A。

点进 [GameFrameworkInitStateInterface.cpp 第 172～184 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L172)，整个方法如下。

```cpp
// 第 172 行。没有入参和出参。void 表示不向调用者返回结果。
void IGameFrameworkInitStateInterface::RegisterInitStateFeature()
{
    // 第 174 行。拿到实现这个接口的对象，本例就是电源 A。
    UObject* ThisObject = Cast<UObject>(this);

    // 第 175 行。找到电源 A 属于哪一个 Actor，本例是灯 A。
    AActor* MyActor = GetOwningActor();

    // 第 176 行。根据灯 A 找到它所在游戏实例的组件管理器。
    UGameFrameworkComponentManager* Manager = UGameFrameworkComponentManager::GetForActor(MyActor);

    // 第 177 行。调用你自己写的 GetFeatureName，取得 LampPower。
    const FName MyFeatureName = GetFeatureName();

    // 第 179 行。灯和管理器都存在，才执行里面的登记。
    if (MyActor && Manager)
    {
        // 第 181～182 行。非游戏世界中管理器可能为空。有管理器时登记三个值。
        Manager->RegisterFeatureImplementer(MyActor, MyFeatureName, ThisObject);
    }
}
```

### 2. 把四个变量都换成灯 A 的实际情况

| 变量 | 等号右边干了什么 | 结果 |
|---|---|---|
| `ThisObject` | `Cast<UObject>(this)` 把当前接口对应的对象当作 `UObject` 使用。没有再创建一份电源。 | 电源 A |
| `MyActor` | [GetOwningActor 内部](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L12) 先看当前对象是不是 Actor。电源是组件，所以走到第 22 行的 `FoundComponent->GetOwner()`。 | 灯 A |
| `Manager` | [GetForActor 内部](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L136) 先通过灯找到世界，再从游戏实例取得管理器。 | 这局游戏的组件管理器 |
| `MyFeatureName` | 调到 [你写的 GetFeatureName 第 30～35 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L30)，把 `NAME_ActorFeatureName` 返回给 UE。 | `LampPower` |

因此第 182 行读起来就是下面这样。

```text
Manager->RegisterFeatureImplementer(MyActor, MyFeatureName, ThisObject)
                                      ↓           ↓             ↓
                                    灯 A      LampPower       电源 A
                                   谁身上       哪个功能        谁实现
```

这里的 `&&` 表示两边都得成立。如果灯或管理器不存在，直接走到右大括号，结束这次登记。比如普通编辑器预览中，[GetForActor 第 142～145 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L142) 可能返回空指针。

### 3. 再往里点，哪句真正保存了电源 A？

[GameFrameworkComponentManager.cpp 第 817～844 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L817) 的 `RegisterFeatureImplementer` 接收刚才三个值。读下面这段时，先把 `FoundState` 想成“刚刚找到的那一行记录”。

```cpp
// 三个入参依次是所属灯、功能名、实现对象。没有出参，返回登记是否成功。
bool UGameFrameworkComponentManager::RegisterFeatureImplementer(
    AActor* Actor, FName FeatureName, UObject* Implementer)
{
    // 没有灯，或者没有功能名，就无法定位记录。
    if (Actor == nullptr || FeatureName.IsNone())
    {
        return false;
    }

    // 找到灯 A 的全部功能记录。第一次来就给灯 A 建一份。
    FActorFeatureData& ActorStruct = FindOrAddActorData(Actor);

    // 刚开始还没找到 LampPower，用空指针表示。
    FActorFeatureState* FoundState = nullptr;

    // 逐条查看灯 A 已登记的功能。
    for (FActorFeatureState& State : ActorStruct.RegisteredStates)
    {
        // 找到同名功能，记住这条记录的地址。
        if (State.FeatureName == FeatureName)
        {
            FoundState = &State;
        }
    }

    // 第一次登记时找不到，就新增一条名叫 LampPower 的记录。
    if (!FoundState)
    {
        FoundState = &ActorStruct.RegisteredStates.Emplace_GetRef(FeatureName);
    }

    // 第 842 行。把电源 A 写进这条记录的 Implementer 字段。
    FoundState->Implementer = Implementer;
    return true;
}
```

`&State` 的 `&` 表示取这条记录的地址。`FoundState->Implementer` 表示沿着这个地址找到记录，访问里面保存实现对象的字段。

**这里有两层返回。** 里面的 `RegisterFeatureImplementer` 返回 `bool`。外面的 `RegisterInitStateFeature()` 没有接住这个值，它自己返回 `void`。你的 `OnRegister()` 不会收到一个 `true`。

登记完以后，管理器里是这样。

```text
灯 A
└── 功能名 LampPower
    ├── Implementer   电源 A
    └── CurrentState  空标签      ← 刚才没有给这个字段赋值
```

## 二、再拆 TryToChangeInitState(Spawned)

### 1. 你传进去的值去哪儿了？

[你手写的第 66 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L66) 在电源的 `BeginPlay()` 里。

```cpp
// 唯一的入参是想进入的阶段。本例没有保存这次调用返回的 bool。
TryToChangeInitState(LyraGameplayTags::InitState_Spawned);
```

`LyraGameplayTags::InitState_Spawned` 进入 UE 后就叫 `DesiredState`。下面把 [UE 第 64～99 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L64) 按执行顺序拆成四段。四段合起来是同一个方法。

### 2. 第 64～74 行，重新找到这盏灯

```cpp
// 传入目标阶段，无出参。返回值表示这次是否成功切换。
bool IGameFrameworkInitStateInterface::TryToChangeInitState(FGameplayTag DesiredState)
{
    // 找到电源 A。
    UObject* ThisObject = Cast<UObject>(this);

    // 找到电源 A 的拥有者，灯 A。
    AActor* MyActor = GetOwningActor();

    // 找到组件管理器。
    UGameFrameworkComponentManager* Manager = UGameFrameworkComponentManager::GetForActor(MyActor);

    // 再次调用你写的 GetFeatureName，得到 LampPower。
    const FName MyFeatureName = GetFeatureName();

    // 缺少管理器、实现对象或所属灯中的任意一个，就结束本次请求。
    if (!Manager || !ThisObject || !MyActor)
    {
        return false;
    }
```

前四行与登记时相同。为什么还要再找一次？上个方法里的四个名字都是局部变量，方法结束后就不能直接使用它们了。**留在管理器里的是电源记录。** 这里重新找到同一盏灯、同一个管理器，没有重新创建组件。

`!` 表示取反，`||` 表示“或者”。这三个指针只要有一个为空，就提前返回 `false`。此时还没执行你的 `CanChangeInitState`。

### 3. 第 76～82 行，先看自己现在在哪

```cpp
    // 用灯 A 和 LampPower 查出管理器中保存的当前阶段。
    FGameplayTag CurrentState = Manager->GetInitStateForFeature(MyActor, MyFeatureName);

    // 如果已经在要去的阶段，本次没有发生切换，直接返回 false。
    if (CurrentState == DesiredState)
    {
        return false;
    }
```

[GetInitStateForFeature 第 708 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L708) 查到记录就返回其中的 `CurrentState`，查不到返回空标签。这一例中已经有记录，阶段仍是空标签。

| 请求 | `CurrentState` | `DesiredState` | 接下来 |
|---|---|---|---|
| 第一次请求 | 空标签 | `Spawned` | 两者不同，继续问电源。 |
| 成功后再请求一次 | `Spawned` | `Spawned` | 两者相同，第 81 行直接返回 `false`。 |

所以即使 `TryToChangeInitState` 返回了 `false`，也有可能是已经到达目标了。

### 4. 第 84～92 行，UE 调用你的判断

```cpp
    // 第 84 行。调用电源组件重写的判断。只有不允许时才进入大括号。
    if (!CanChangeInitState(Manager, CurrentState, DesiredState))
    {
        // 第 86～87 行。记录哪盏灯、哪个功能、网络角色，以及被拒绝的起点和目标。
        UE_LOG(LogModularGameplay, Verbose, TEXT("TryToChangeInitState: Cannot transition %s:%s (role %d) from %s to %s"),
            *MyActor->GetName(), *MyFeatureName.ToString(), MyActor->GetLocalRole(), *CurrentState.ToString(), *DesiredState.ToString());

        // 第 88 行。退出 TryToChangeInitState，管理器的阶段不变。
        return false;
    }

    // 第 91～92 行。记录即将执行的切换。
    UE_LOG(LogModularGameplay, Verbose, TEXT("TryToChangeInitState: Transitioning %s:%s (role %d) from %s to %s"),
        *MyActor->GetName(), *MyFeatureName.ToString(), MyActor->GetLocalRole(), *CurrentState.ToString(), *DesiredState.ToString());
```

两段 `UE_LOG` 只负责记录信息。`Verbose` 是详细日志级别，默认未必能看到。先把日志遮住，沿着实际值读一遍。

```text
UE 第 84 行发问
    │ Manager = 这局游戏的管理器，CurrentState = 空，DesiredState = Spawned
    ▼
你的 InitStateLamp.cpp 第 47 行  CanChangeInitState(...)
    │ 第 51 行  当前为空，并且目标是 Spawned → 成立
    │ 第 53 行  GetOwner() != nullptr → 找得到灯 A，返回 true
    ▼
回到 UE 第 84 行  if (!true) → if (false)
    │ 跳过第 88 行的 return false
    ▼
继续执行第 95 行
```

这里能调用你写的版本，是因为 [接口把它声明为 virtual](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L47)，而 [你的电源类用 override 重写了它](../Source/LyraGame/Tests/InitStateLamp.h#L34)。第 84 行调用和第 53 行返回是一来一回。[点开你写的判断](../Source/LyraGame/Tests/InitStateLamp.cpp#L47)。

### 5. 第 95～99 行，先让电源处理，再让管理器保存

```cpp
    // 第 95 行。让当前组件先执行自己的切换逻辑。
    HandleChangeInitState(Manager, CurrentState, DesiredState);

    // 第 98 行。把新的阶段交给管理器记录，并发出状态变化通知。
    return ensure(Manager->ChangeFeatureInitState(MyActor, MyFeatureName, ThisObject, DesiredState));
}
```

`HandleChangeInitState` 接收管理器、当前阶段、目标阶段，无返回值。你没重写它，所以这里执行 [UE 接口第 50 行的空方法](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L50)，马上回来。

最后一句从里面往外读。

1. `ChangeFeatureInitState` 收到四个值，依次是**灯 A、LampPower、电源 A、Spawned**。比登记时多出来的第四个值，就是这次要保存的阶段。
2. `ensure(...)` 检查这次写入的结果。失败时在支持诊断的构建中可以报告问题。结果仍然是布尔值。
3. `return` 把这个结果交回你的 `BeginPlay()`。第 66 行没有另存返回值，已经写入的阶段仍然保存在管理器里。

### 6. 最后再点进去，究竟哪里写入了 Spawned？

[管理器的 ChangeFeatureInitState 第 784～815 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L784) 先检查灯、功能名和目标阶段，再按“灯 A + LampPower”找记录。和登记时一样，没找到也会新建。重点看方法最后这四行。

```cpp
// 第 809 行。把第四个入参 FeatureState 写入记录，本例是 Spawned。
FoundState->CurrentState = FeatureState;

// 第 810 行。保存当前实现对象，本例仍是电源 A。
FoundState->Implementer = Implementer;

// 第 812 行。把变化交给通知流程，供已登记的监听者处理。
ProcessFeatureStateChange(Actor, FoundState);

// 第 814 行。本次写入成功，把结果返回给外层的 ensure。
return true;
```

## 三、把两次调用并排放在一起

```text
你的 OnRegister() 第 43 行                  你的 BeginPlay() 第 66 行
RegisterInitStateFeature()                 TryToChangeInitState(Spawned)
          ↓                                          ↓
找电源、灯、管理器、功能名                    找电源、灯、管理器、功能名
          │                                          ↓
          │                                 读取当前阶段，检查能不能去
          ↓                                          ↓
RegisterFeatureImplementer(...)            ChangeFeatureInitState(...)
          ↓                                          ↓
登记  Implementer = 电源 A                   更新  CurrentState = Spawned
          ↓                                          ↓
外层没有返回值                              外层返回本次切换是否成功
```

**如果只想回源码抓住差别，就看这两行。** [第 842 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L842) 保存“谁负责”，[第 809 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 保存“到哪了”。到第 06 步，电源已经进入 `Spawned`，`bHasPower` 仍是 `false`，灯也仍然关着。
