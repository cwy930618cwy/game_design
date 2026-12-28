# ModularGameplay 关键方法 · 入参、出参与返回值

[回到加灯 Demo](03_ModularGameplay是干嘛的_给角色加一盏灯.md) · [学习目录](../../../00_学习目录.md)

## 先看图 · 谁给角色装上了灯？

**角色告诉管理器“我在这里”，活动告诉管理器“给这类角色加灯”。管理器把两边对上，给每个角色各装一盏灯。**

从上往下读，箭头从调用者指向接收者，虚线表示返回值。图里的活动管理 Actor 是教学例子，角色 A 和 B 都继承了 `ALyraCharacter`。

```mermaid
sequenceDiagram
    participant E as 活动管理 Actor
    participant M as 组件管理器
    participant A as 角色 A
    participant B as 角色 B

    Note over M,A: ① 角色 A 先进入场景
    A->>M: AddGameFrameworkComponentReceiver(this)
    A->>M: SendGameFrameworkComponentExtensionEvent
    Note over M,A: A 发出 NAME_GameActorReady 就绪通知，此时还没有灯

    Note over E,M: ② 活动开始，只提一次请求
    E->>M: GetForActor(this)
    M-->>E: 返回管理器指针 Manager
    E->>M: AddComponentRequest(角色类, 点光源类)
    M->>A: 给 A 装一盏灯
    M-->>E: 返回请求句柄，保存到 LightRequest

    Note over M,B: ③ 角色 B 晚一点进入场景
    B->>M: AddGameFrameworkComponentReceiver(this)
    M->>B: 已有请求生效，给 B 装一盏灯
    Note over A,B: A 和 B 各有一盏灯

    Note over M,B: ④ 只有角色 A 离场
    A->>M: RemoveGameFrameworkComponentReceiver(this)
    M->>A: 移除 A 的灯，注销 A
    Note over B: B 的灯仍然亮着

    Note over E,M: ⑤ 活动结束
    E->>E: LightRequest.Reset()
    Note over E,M: 最后一份句柄释放，自动撤销请求
    M->>B: 收回 B 的灯
    Note over B: B 仍在场景里，灯没了
```

**图里有两个容易混淆的地方。**

- **同样写 `this`，指的是谁？** 看箭头从哪边出发。A 登记时是角色 A，B 登记时是角色 B，活动调用 `GetForActor(this)` 时是活动管理 Actor。
- **B 为什么不用再申请一次？** 活动申请时传的是 `ALyraCharacter::StaticClass()`，所以后来登记的 B 也符合条件。给 B 装灯的是登记时匹配到的请求，`NAME_GameActorReady` 只负责通知监听者。

| 时刻 | 角色 A | 角色 B | 活动的请求 |
| --- | --- | --- | --- |
| A 刚出生 | 没灯 | 还没出生 | 尚未发出 |
| 活动开始 | 有灯 | 还没出生 | 生效中 |
| B 也出生了 | 有灯 | 有灯 | 仍是同一条 |
| A 离场 | 已离场 | 有灯 | 仍然生效 |
| 活动结束 | 已离场 | 没灯，仍在场景 | 已撤销 |

## 对照图中第 ② 步看参数

先看懂这一句。假设你在活动管理 Actor 里，已经拿到了组件管理器 `Manager`。

```cpp
// 把添加请求保存在活动管理 Actor 的成员变量里。
LightRequest = Manager->AddComponentRequest(
    ALyraCharacter::StaticClass(),       // [入] 给哪一类角色加？所有 Lyra 角色及其子类。
    UPointLightComponent::StaticClass()  // [入] 加哪一类组件？点光源。
);
```

**这一句传了两个值，省略了一个有默认值的参数，接住了一个返回值。** 它没有出参。

| 术语 | 看代码的哪里 | 在这句话里是什么 |
| --- | --- | --- |
| 入参 | 调用时放进圆括号的值 | 角色类、点光源类 |
| 出参 | 函数通过参数把结果写回调用者的变量 | 这次没有 |
| 返回值 | 函数执行后交回的结果 | 请求句柄，由等号左边的 `LightRequest` 保存 |

## 1. AddComponentRequest · 给一类角色加组件

这是 UE 5.6 的方法声明，省略了模块导出宏。**阅读声明时看参数名，自己调用时填上面的实际值。**

```cpp
// [返回] 保存这次请求的共享指针。相同的类组合已有有效请求时，可能返回空。
TSharedPtr<FComponentRequestHandle> AddComponentRequest(
    // [入 1] 接收者的类。传角色类，管理器会寻找符合条件的角色实例。
    const TSoftClassPtr<AActor>& ReceiverClass,

    // [入 2] 要创建的组件类。它必须是 UActorComponent 或其子类。
    TSubclassOf<UActorComponent> ComponentClass,

    // [入 3] 添加规则。默认 None，不额外检查角色身上是否已有同类组件。
    const EGameFrameworkAddComponentFlags AdditionFlags = EGameFrameworkAddComponentFlags::None
);
```

### 这几个值从哪来？

| 参数名 | 你实际传的值 | 值的来源 |
| --- | --- | --- |
| `ReceiverClass` | `ALyraCharacter::StaticClass()` | [LyraCharacter.h](../../../../../Source/LyraGame/Character/LyraCharacter.h) 声明了角色类。UE 提供 `StaticClass()` 来取得它的类型信息 |
| `ComponentClass` | `UPointLightComponent::StaticClass()` | UE 自带的点光源类，头文件为 `Components/PointLightComponent.h` |
| `AdditionFlags` | 上例省略，使用 `None` | 默认值写在方法声明里。如果角色已有同类灯就想跳过，可传 `EGameFrameworkAddComponentFlags::AddUnique` |

`StaticClass()` 只提供类型信息。场景里有角色 A、B、C 时，你只传一个角色类，管理器就能按类型找到它们，并为后续登记的同类角色处理请求。

**返回的为什么是一个句柄？** 一次请求可能影响三个角色、创建三盏灯。你保存的是这次请求，后面可以一次撤销。

## 2. GetForActor · 拿到上面的 Manager

```cpp
// [返回] 这个 Actor 所属游戏实例的组件管理器。找不到时返回 nullptr。
static UGameFrameworkComponentManager* GetForActor(
    // [入 1] 场景中已有的 Actor，UE 通过它找到所在世界。
    const AActor* Actor,

    // [入 2] 默认 true，只在游戏世界中查找，跳过预览世界。
    bool bOnlyGameWorlds = true
);
```

在活动管理 Actor 的成员方法中，可以这样拿。

```cpp
// this 是正在执行这段代码的活动管理 Actor，Manager 接收返回值。
auto* Manager = UGameFrameworkComponentManager::GetForActor(this);
```

上篇 Demo 通过 `GetWorld() → GetGameInstance() → GetSubsystem` 获取管理器。这里的 `GetForActor(this)` 把这几步封装好了，两种写法选一种即可。

## 3. AddGameFrameworkComponentReceiver · 单个角色登记

```cpp
// [返回] void。管理器登记这个角色，没有出参。
static void AddGameFrameworkComponentReceiver(
    // [入 1] 要登记的角色实例。角色在自己的成员方法里传 this。
    AActor* Receiver,

    // [入 2] 默认 true，只在游戏世界里登记。
    bool bAddOnlyInGameWorlds = true
);
```

在 [ModularCharacter.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp) 的 `PreInitializeComponents()` 中已有这句。

```cpp
// 角色 A 执行时，this 就是 A。角色 B 执行时，this 就是 B。
UGameFrameworkComponentManager::AddGameFrameworkComponentReceiver(this);
```

| 容易混淆的参数 | 传什么 | 举例 |
| --- | --- | --- |
| `Receiver` | 场景里的一个具体对象 | 角色 A 在自己的方法里传 `this` |
| `ReceiverClass` | 一种角色类型 | 活动传 `ALyraCharacter::StaticClass()` |

`ALyraCharacter` 已经继承了这段登记逻辑。新建英雄子蓝图时无需再登记一次。

## 4. Reset 和 RemoveGameFrameworkComponentReceiver · 分清谁要退出

### 活动结束，所有角色都不用这次加的灯了

```cpp
// [成员变量] 写在活动管理 Actor 的类里，保留请求。
TSharedPtr<FComponentRequestHandle> LightRequest;

// [调用] 写在活动结束的方法里。无入参、无出参，返回 void。
LightRequest.Reset();
```

`Reset()` 是 `TSharedPtr` 的方法。它释放当前这份引用。在本例中，只有这一份请求、这一份引用，释放后管理器会撤销请求，收回这次添加的灯。角色仍能接收其他组件。

### 只有角色 A 离开场景，活动继续

```cpp
// [返回] void。注销一个角色，没有出参。
static void RemoveGameFrameworkComponentReceiver(
    // [入] 正在离场的角色实例。
    AActor* Receiver
);
```

```cpp
// AModularCharacter 已在 EndPlay 中调用。这里只注销当前角色。
UGameFrameworkComponentManager::RemoveGameFrameworkComponentReceiver(this);
```

角色 B、C 仍然带着灯。以后新登记的同类角色也能收到灯。

## 5. SendGameFrameworkComponentExtensionEvent · 通知监听者角色准备好了

这是你在 `ModularCharacter.cpp` 的 `BeginPlay()` 里还会看到的一句。它负责发通知，加灯请求本身不需要你额外调用它。

```cpp
// [返回] void。将指定事件发给已注册的监听者，没有出参。
static void SendGameFrameworkComponentExtensionEvent(
    // [入 1] 哪一个角色发出通知。
    AActor* Receiver,

    // [入 2] 通知的名字。这里使用引擎定义的角色就绪事件。
    const FName& EventName,

    // [入 3] 默认 true，只在游戏世界中发送。
    bool bOnlyInGameWorlds = true
);
```

```cpp
// 当前角色开始运行，通知监听者这个角色已经就绪。
UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(
    this,                                                   // [入 1] 当前角色实例。
    UGameFrameworkComponentManager::NAME_GameActorReady      // [入 2] 引擎提供的事件名。
);
```

## 最后串起来看一次

假设活动由场景中的一个 Actor 管理，执行时已经进入游戏世界，管理器有效。角色端使用项目已有的 `AModularCharacter`。下面只列活动端的代码片段，每段按注释放到对应位置。

```cpp
// ① 活动管理 Actor 的类里。保存请求，让开灯方法结束后灯仍然存在。
TSharedPtr<FComponentRequestHandle> LightRequest;

// ② 活动开始的方法里。通过当前 Actor 获取组件管理器。
auto* Manager = UGameFrameworkComponentManager::GetForActor(this);

// ③ 紧接上一步。指定角色类和组件类，保存返回的请求句柄。
LightRequest = Manager->AddComponentRequest(
    ALyraCharacter::StaticClass(),
    UPointLightComponent::StaticClass()
);

// ④ 活动结束的方法里。释放本例唯一保存的请求。
LightRequest.Reset();
```

**第一次看只记住三种值。** `this` 指当前对象，`StaticClass()` 取得类型，`LightRequest` 保存请求。

---

UE 5.6 源码位于 `D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\ModularGameplay\Source\ModularGameplay`。

- `Public/Components/GameFrameworkComponentManager.h` 第 102～127 行声明了获取管理器、登记角色和添加请求的方法，第 161 行声明了发送事件的方法。
- `Private/Components/GameFrameworkComponentManager.cpp` 中搜索 `FComponentRequestHandle::~FComponentRequestHandle`，可以看到最后一份句柄释放时如何撤销请求。
