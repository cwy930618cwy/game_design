# UAbilitySystemComponent 能做什么？从 Hello 技能读懂常用接口和委托

> 对照 Nexus 和本机 UE 5.6.1 的 `AbilitySystemComponent.h`，共 2,011 行。文中单独写的行号都指这个头文件。标了 `.cpp` 的行号才是实现代码。
>
> `D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\GameplayAbilities\Source\GameplayAbilities\Public\AbilitySystemComponent.h`

**第一次读，先看 [Hello 的三个调用](#hello)，再看你贴的 [类声明](#class) 和 [三条委托宏](#delegates)。**

随用随查　[常用接口](#api) · [组件存了什么](#data) · [两个小练习](#practice) · [头文件行号索引](#map)

<a id="hello"></a>

## 1. 先回答最重要的问题，谁学会了 Hello？

假设场景里有两个演示对象 A 和 B，都能使用同一份 `UGA_Hello` 技能代码。A 已经学会，B 还没学会。这件事记在哪里？

```text
演示对象 A
└── 自己的 AbilitySystem 组件
    └── 已授予的技能列表里有 Hello，等级 1

演示对象 B
└── 自己的 AbilitySystem 组件
    └── 已授予的技能列表是空的
```

**`UAbilitySystemComponent` 是管理某个对象的技能、状态和效果的组件，通常简称 ASC。** A 学会 Hello，意味着 A 的 ASC 里多了一条授予记录。至于 Hello 施放后打印哪句话，写在技能类 `UGA_Hello` 里。

### 这几个名字为什么看起来差不多？

打开 [HelloAbilityDemo.cpp](../../../../Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/HelloAbilityDemo.cpp) 第 10 行。

```cpp
AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
```

| 名字 | 它是什么 | 这行里怎么读 |
| --- | --- | --- |
| `UAbilitySystemComponent` | UE 已经写好的 C++ 类 | 尖括号里指定要创建哪种组件 |
| `AbilitySystem` | 你在 Actor 上声明的成员变量 | 左边的变量保存新组件的引用，后面通过它调用函数 |
| `"AbilitySystem"` | 这份子对象在 UE 里的名字 | 右边引号里的文字是创建时传的名字 |
| `ASC` | Ability System Component 的简称 | 教程里为了方便称呼，当前代码中的变量仍叫 `AbilitySystem` |

读到 `AbilitySystem->GiveAbility(...)` 时，在心里念成“**让这个对象身上的能力系统组件，给它登记一招技能**”。

### 第一遍记住这三个函数就可以

| 顺序 | 你想做的事 | 项目里的调用 | 去头文件哪一行 |
| --- | --- | --- | --- |
| ① | 告诉组件谁持有能力、谁实际施放 | `AbilitySystem->InitAbilityActorInfo(this, this)` | 1551 |
| ② | 学会一招，拿到它的标识 | `AbilitySystem->GiveAbility(...)` | 977 |
| ③ | 拿标识，请求使用这招 | `AbilitySystem->TryActivateAbility(HelloHandle)` | 1068 |

按上一课的**完整示例**，把这三步挨着看。这里为了便于阅读省略了构造函数和权威端判断。下面是对照用的片段，已写过的代码不用再加一次。

```cpp
// ① 两个 this 都是当前演示 Actor。
AbilitySystem->InitAbilityActorInfo(this, this);

// ② 登记 1 级 Hello，返回一个能找到这条记录的标识。
const FGameplayAbilitySpecHandle HelloHandle =
    AbilitySystem->GiveAbility(FGameplayAbilitySpec(UGA_Hello::StaticClass(), 1));

// ③ 只有真正发出使用请求，GAS 才会尝试进入技能。
if (HelloHandle.IsValid())
{
    AbilitySystem->TryActivateAbility(HelloHandle);
}
```

**对照你当前的练习进度。** 写这篇时，项目 `HelloAbilityDemo.cpp` 的 `BeginPlay` 在检查 `HelloHandle.IsValid()` 后结束，写到了第 ② 步。第 ③ 步和 `UGA_Hello::ActivateAbility` 的打印逻辑都没有出现在当时的源文件里。只走到第 ② 步，正常情况下不会出现绿色的 Hello。

另一个容易漏掉的细节是 [HelloAbilityDemo.h](../../../../Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/HelloAbilityDemo.h) 的 `UGA_Hello` 里有一行单独的 `protected`。如果保留这个访问标记，需要写成 `protected:`，多一个英文冒号。这里只提示你检查，没改动练习源码。

### HelloHandle 到底是哪来的？把第 977 行和第 1068 行放在一起

```cpp
// 为了看清输入和返回值，这里略去 UE_API 并重新换行。
FGameplayAbilitySpecHandle GiveAbility(const FGameplayAbilitySpec& AbilitySpec);

bool TryActivateAbility(FGameplayAbilitySpecHandle AbilityToActivate,
                        bool bAllowRemoteActivation = true);
```

先找函数名，再往左右读。左边写“调用完交还给你什么”，括号里写“调用时要交给它什么”。

1. 在项目里，`UGA_Hello::StaticClass()` 取得 Hello 的类信息。`FGameplayAbilitySpec(..., 1)` 用这份类信息和等级 1 组成一条技能记录。
2. `GiveAbility` 接收这条记录。参数 `const FGameplayAbilitySpec&` 表示它可以通过只读引用查看你传入的数据。授予成功后，ASC 保存自己的记录，返回这条记录的**句柄**。先把句柄理解为以后用来查这条记录的标识。
3. 项目用 `HelloHandle` 这个变量接住返回值。第二个函数的第一个参数正好也要求 `FGameplayAbilitySpecHandle`，所以直接把 `HelloHandle` 传过去。引擎把它叫 `AbilityToActivate`，名字可以不同。
4. 第二个参数 `bAllowRemoteActivation` 有默认值 `true`，所以示例只传一个参数。它决定是否允许向另一端请求激活，单机练习先沿用默认值。
5. `TryActivateAbility` 返回 `bool`。第 1064 行提醒，即使返回 `true`，后续仍有可能失败。要知道技能是否真的进入了自己的逻辑，可以在 `UGA_Hello::ActivateAbility` 里打断点。

**和上一课连起来看。** 你把一个句柄交给 ASC，ASC 据此查出技能记录，用已经初始化的角色资料，在通过激活检查后调用技能。于是你在 `UGA_Hello::ActivateAbility` 里能收到 `Handle` 和 `ActorInfo` 等参数。技能冷却中或消耗不够时，即使记录还在，配置了相应检查的技能也可能无法激活。

### 为什么还要有一个 UGA_Hello？

| 你想做什么 | 去哪里找 |
| --- | --- |
| 让 A 学会、尝试施放、取消或忘掉 Hello | A 的 `UAbilitySystemComponent` |
| 决定 Hello 执行时打印什么 | `UGA_Hello::ActivateAbility` |
| 提交本次技能配置的消耗和冷却 | 技能里的 `CommitAbility` |
| 结束本次施放 | 技能里的 `EndAbility` |

上一课重写的 `ActivateAbility` 属于技能类。它声明在另一个文件 `Public/Abilities/GameplayAbility.h` 第 598 行。组件负责发起和协调，技能负责执行具体行为。

<a id="class"></a>

## 2. 你贴的 class 那一行，为什么后面跟了三个名字？

先把第 108～111 行重新排版，方便逐项看。

```cpp
UCLASS(ClassGroup=AbilitySystem,
       hidecategories=(Object,LOD,Lighting,Transform,Sockets,TextureStreaming),
       editinlinenew, meta=(BlueprintSpawnableComponent), MinimalAPI)
class UAbilitySystemComponent
    : public UGameplayTasksComponent,
      public IGameplayTagAssetInterface,
      public IAbilitySystemReplicationProxyInterface
{
    GENERATED_UCLASS_BODY()
```

`class` 后面是正在定义的类。冒号后列出它继承的基类和实现的接口。这里的 `public` 表示公开继承。一个是有实际实现的组件父类，另外两个是接口。**接口可以先理解为一组约定，告诉其他代码可以向这个对象提出哪些请求。**

| 代码 | 它让 ASC 具备什么能力 | 能想到的场景 |
| --- | --- | --- |
| `UGameplayTasksComponent` | 提供玩法任务的管理能力。它本身继承 `UActorComponent`，所以 ASC 能作为组件挂在 Actor 上 | 技能需要等玩家确认、等动画或等事件，任务可以在等待结束后通知技能 |
| `IGameplayTagAssetInterface` | 用统一方式回答“我有哪些标签、有没有某个标签” | 别的代码可以问 ASC 是否拥有 `State.Alive`。例如第 576 行 `HasMatchingGameplayTag` |
| `IAbilitySystemReplicationProxyInterface` | 约定与能力系统网络复制相关的接口，支持转交部分网络调用 | 第 1368～1370 行说明，启用代理配置时，可通过 Avatar 转发 GameplayCue 的网络调用。单机 Hello 先跳过 |

这三行不会创建三个额外的组件。项目第 10 行创建的仍是一份 ASC。

- 第 108 行 `UCLASS(...)` 提供 UE 的类信息。`ClassGroup` 决定组件分组，`hidecategories` 隐藏部分详情分类，`editinlinenew` 允许在支持的属性编辑位置创建对象，`BlueprintSpawnableComponent` 让它可作为蓝图组件添加，`MinimalAPI` 控制模块向外导出哪些符号。
- 第 110 行 `{` 开始这个类的内容。
- 第 111 行 `GENERATED_UCLASS_BODY()` 接入 UE 为这个类生成的反射、构造等声明。它是引擎中保留的旧式宏。读自己的示例时看到 `GENERATED_BODY()` 很正常，不用把它换掉。

<a id="delegates"></a>

## 3. 你贴的三个 DECLARE 到底在干嘛？

想象 UI 需要在技能开始时把图标点亮。可以让 UI 每帧去问“技能开始了吗”，也可以提前告诉组件“技能开始时，请调用我这个函数”。后一种方式就是这里的**委托和回调**。

- **回调**是到时候要执行的函数。
- **委托类型**规定回调需要接收几个参数、各是什么类型。
- **委托变量**保存这一件事当前有哪些监听者。
- **绑定**是把回调登记到委托变量上，**广播**是通知已经登记的监听者。

如果熟悉 JavaScript，可以把绑定想成 `addEventListener`。C++ 这里还会检查回调的参数类型。`MULTICAST` 表示一次通知可以交给多个监听者，和网络上的多播 RPC 是两个概念。

### 第 114 行，收到的是哪一个输入编号？

你复制出来的 `&#x20;` 表示空格，`&#x44;` 表示字母 D。还原注释后，源文件是这样写的。

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAbilityAbilityKey, /*UGameplayAbility*, Ability, */int32, InputID);
```

`/* ... */` 里面是注释，编译器会跳过。把它遮住，只剩这一句。

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAbilityAbilityKey, int32, InputID);
```

| 片段 | 含义 |
| --- | --- |
| `DECLARE` | 声明一种新类型，现在还没触发任何输入 |
| `DYNAMIC` | 支持 UE 反射，可按动态委托方式绑定。要在蓝图中直接暴露可绑定的事件，还需相应的属性声明 |
| `MULTICAST` | 可以有多位监听者 |
| `OneParam` | 每个回调只接收一个参数 |
| `FAbilityAbilityKey` | 新声明的委托类型，名字里确实有两个 Ability |
| `int32, InputID` | 参数类型是 32 位整数，参数名叫 `InputID` |

如果有人使用这种类型来广播输入，接收函数形状类似 `void OnKey(int32 InputID)`。这里没有传 `UGameplayAbility*`，它已经被注释掉了。

**那按键到底在哪里处理？** 我在本机 UE 5.6.1 的 GameplayAbilities 插件 C++ 源码中查找 `FAbilityAbilityKey`，只找到这条声明。要追踪实际的编号输入，直接看第 1394～1395 行以及 `Private/AbilitySystemComponent_Abilities.cpp` 第 2764 行开始的实现。

```text
假设项目把键盘 Q 映射到输入编号 7
    ↓  按下 Q 的代码把 7 交给组件
AbilityLocalInputPressed(7)
    ↓  排除已绑定的通用确认、取消输入后，查找 InputID 为 7 的技能记录
    ├─ 该技能尚未激活 → 尝试 TryActivateAbility(Spec.Handle)
    └─ 该技能已经激活 → 把这次按下交给运行中的技能
```

Q 和 7 都是举例。`InputID` 要由项目映射，和实体键盘的数字键没有固定关系。上一课的 `FGameplayAbilitySpec(UGA_Hello::StaticClass(), 1)` 里，`1` 表示**等级**。第三个参数 `InputID` 被省略，默认为 `INDEX_NONE`。因此它不会因为按下键盘 1 就自动释放。

### 第 117 行，确认和取消怎么区分？

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAbilityConfirmOrCancel);
```

这次没有 `OneParam`，也没有参数类型。回调形状是 `void OnConfirm()` 或 `void OnCancel()`。那接收者怎么知道玩家刚才点的是确认还是取消？

往下翻到第 1436、1439 行，你会看到**同一种类型声明了两个不同的变量**。

```cpp
FAbilityConfirmOrCancel GenericLocalConfirmCallbacks;
FAbilityConfirmOrCancel GenericLocalCancelCallbacks;
```

这和写 `int32 Health;`、`int32 Mana;` 一样。两个变量都是整数，但保存的内容不同。这里两个变量都允许登记无参数的回调，各自保留自己的监听列表。

假设技能要你先选落点，再确认施放。引擎的 `AbilityTask_WaitConfirmCancel.cpp` 第 81～82 行就有真实的绑定代码，排版简化后如下。

```cpp
AbilitySystemComponent->GenericLocalConfirmCallbacks.AddDynamic(
    this, &UAbilityTask_WaitConfirmCancel::OnLocalConfirmCallback);

AbilitySystemComponent->GenericLocalCancelCallbacks.AddDynamic(
    this, &UAbilityTask_WaitConfirmCancel::OnLocalCancelCallback);
```

- `this` 是正在等玩家选择的任务对象。
- `&类名::函数名` 指出稍后要调用哪个成员函数。这里没有在函数名后写 `()`，因为现在只是登记。
- `AddDynamic` 把这对“对象和函数”加入动态委托。用这种方式绑定自己写的成员函数时，函数应有匹配的签名并标记 `UFUNCTION()`。

玩家确认后，组件执行 `LocalInputConfirm()`。下面是 `Private/AbilitySystemComponent_Abilities.cpp` 第 2933～2935 行的实际处理。

```cpp
FAbilityConfirmOrCancel Temp = GenericLocalConfirmCallbacks;
GenericLocalConfirmCallbacks.Clear();
Temp.Broadcast();
```

先复制这一次排队等确认的监听者，再清空原列表，最后让副本逐个通知它们。这样回调里新登记的下一次等待不会被这次清空。取消也有一份独立的处理逻辑。**两边靠绑定到哪个变量区分，因此不需要再传一个表示确认或取消的布尔值。**

顺便区分两种“取消”。`InputCancel()` 通知正在等取消输入的逻辑。`CancelAbilityHandle(Handle)` 才是直接请求取消某条记录当前执行的技能。

### 第 120 行，一个效果应用成功，通知里带什么？

先认识两个缩写。GA（Gameplay Ability）是能执行的技能，如“释放火球”。GE（Gameplay Effect）描述对属性或状态产生的效果，如“扣血”或“燃烧 3 秒”。一次施放可能产生多个效果。

```cpp
DECLARE_MULTICAST_DELEGATE_ThreeParams(
    FOnGameplayEffectAppliedDelegate,
    UAbilitySystemComponent*,
    const FGameplayEffectSpec&,
    FActiveGameplayEffectHandle);
```

宏名里没有 `DYNAMIC`，这是一种原生 C++ 多播委托。`ThreeParams` 指回调收到三个参数。最前面的 `FOnGameplayEffectAppliedDelegate` 是新类型名，别把它也算成一个参数。

假设法师 A 给怪物 B 施加了持续 3 秒的燃烧。站在 B 这边，可以把回调函数的形状写成下面这样。参数名是为了讲解而取的。

```cpp
void OnEffectReceived(
    UAbilitySystemComponent* SourceASC,
    const FGameplayEffectSpec& EffectSpec,
    FActiveGameplayEffectHandle ActiveHandle);
```

| 收到的值 | B 这边可以读成什么 | 语法 |
| --- | --- | --- |
| `SourceASC` | 谁给我施加了效果？此例指向法师 A 的 ASC | `*` 表示指针，使用前要考虑可能为空 |
| `EffectSpec` | 本次具体应用了什么效果、什么等级、什么上下文？ | `const &` 表示借用这份资料来读，无需拷贝整份数据 |
| `ActiveHandle` | 之后如何找到这次仍在持续的燃烧？ | 活跃效果的标识。瞬时效果可以生效后立刻结束，不保证留下可查询的活跃记录 |

**最容易看错的是第一个参数。** 同一种委托被复用于几件事，传来的组件要看引擎在哪个变量上广播。看 `Private/AbilitySystemComponent.cpp` 第 1957、1965 行。

```cpp
OnGameplayEffectAppliedDelegateToTarget.Broadcast(Target, SpecApplied, ActiveHandle);
OnGameplayEffectAppliedDelegateToSelf.Broadcast(Source, SpecApplied, ActiveHandle);
```

这两行分别来自两个函数，放在一起便于比较。

| 你把函数绑到哪里 | 什么时候收到 | 第一个参数是谁 |
| --- | --- | --- |
| A 的 `OnGameplayEffectAppliedDelegateToTarget`，第 516 行 | A 给目标应用效果，服务端通知，包括瞬时和持续效果 | 目标 B 的 ASC |
| B 的 `OnGameplayEffectAppliedDelegateToSelf`，第 513 行 | B 收到效果，服务端通知，包括瞬时和持续效果 | 来源 A 的 ASC |
| B 的 `OnActiveGameplayEffectAddedDelegateToSelf`，第 519 行 | B 新增一个活跃效果，客户端和服务端都有这类回调，取决于本地收到的效果数据。一般的瞬时效果不会留在这个列表里 | 本版本的 `GameplayEffect.cpp` 第 4442 行传入持有这个效果的 ASC，即 B 的 ASC |

如果只关心血条变了多少，优先监听第 534 行的属性变化。收到一次效果应用通知，不能保证这次效果一定修改了生命值。

### 把三条宏放在一张表里

| 头文件 | 这条语句只定义了什么 | 下一步该去哪找 |
| --- | --- | --- |
| 114 | 单个整数参数的动态多播委托类型 | 追踪按下、松开输入看 1394～1395 |
| 117 | 没有参数的动态多播委托类型 | 看 1436、1439 两个变量和 `LocalInputConfirm` 的广播 |
| 120 | 带组件、效果资料、效果标识的原生多播委托类型 | 看 513～525 哪个变量符合你想监听的事情 |

**读委托时用这条顺序。** 先搜类型名，看哪里用它声明了变量。再搜变量名，找谁用 `AddDynamic`、`AddUObject` 或 `AddLambda` 登记回调，最后找 `Broadcast(...)`。括号里传进去的才是这次回调真正收到的值。

<a id="api"></a>

## 4. 我想做一件事，该调哪个函数？

下面按开发时会遇到的问题分组。行号可以直接在 Visual Studio 里按 `Ctrl + G` 输入。入门先会用第 1 节的三个函数，再按需要查这里。

### 4.1 角色、技能和施放

| 想做什么 | ASC 里的名字 | 行号与注意点 |
| --- | --- | --- |
| 绑定拥有者和实际施放者 | `InitAbilityActorInfo` | 1551，参数依次是 Owner、Avatar |
| 查看当前是谁持有、谁执行 | `GetOwnerActor`、`GetAvatarActor` | 1526、1557 |
| 角色重生后换了身体 | `SetAvatarActor` | 1560，保留 Owner，更新 Avatar |
| 仍是同一身体，但控制器或动画实例变了 | `RefreshAbilityActorInfo` | 1574，刷新缓存的对象信息 |
| 让角色学会一招 | `GiveAbility` | 977，在权威端授予，返回授予记录的句柄 |
| 临时授予，用一次就移除 | `GiveAbilityAndActivateOnce` | 986，有网络执行策略和实例化限制。普通常驻技能用上一行 |
| 按某次授予记录施放 | `TryActivateAbility` | 1068，已有 `HelloHandle` 时首选 |
| 按技能类尝试施放 | `TryActivateAbilityByClass` | 1060，组件要先拥有这类技能。它不会替你授予技能 |
| 按技能自身的标签尝试施放 | `TryActivateAbilitiesByTag` | 1052，可能匹配并尝试多招。不要把角色的 `State.Alive` 当作技能分类 |
| 检查有没有学会、是否正在执行 | `FindAbilitySpecFromHandle`、`FindAbilitySpecFromClass` | 1143、1158。找到记录后用 `Spec->IsActive()`，指针只适合当下读取 |
| 列出已授予的技能句柄 | `GetAllAbilities` | 1183，将结果写入传入的数组 |
| 中断正在使用的一招 | `CancelAbilityHandle` | 1083，请求取消。技能可以有不可取消的阶段 |
| 按标签取消一批技能 | `CancelAbilities` | 1086，可指定包含、排除的标签及要忽略的技能 |
| 收回一招，让角色不再拥有它 | `ClearAbility` | 1030，权威端移除授予记录 |
| 等当前这招结束后再收回 | `SetRemoveAbilityOnEnd` | 1033，如果当前没在运行会直接移除 |

**试着区分“结束、中断、忘掉”。** 法师正常放完火球，技能内部调 `EndAbility`。读条到一半被打断，外部可以调 `CancelAbilityHandle`。卸下法杖后失去这招，权威端可以调 `ClearAbility`。这次施放结束后，角色通常仍然会这招。

### 4.2 状态标签，接上你上一课学过的 Gameplay Tags

| 想做什么 | ASC 接口 | 行号 |
| --- | --- | --- |
| 检查是否存活、眩晕 | `HasMatchingGameplayTag` | 576，支持子标签匹配父级 |
| 要求全部都有、满足任意一个 | `HasAllMatchingGameplayTags`、`HasAnyMatchingGameplayTags` | 581、586 |
| 取得当前明确持有的标签，做精确匹配 | `GetOwnedGameplayTags().HasTagExact(Tag)` | 597，后半段是容器的方法 |
| 给组件手动加、减一个标签 | `AddLooseGameplayTag`、`RemoveLooseGameplayTag` | 654、664，普通版本不会自动复制到其他机器 |
| 看标签当前有几份 | `GetTagCount`、`GetGameplayTagCount` | 609、687 |
| 在标签从无到有、从有到无时通知 UI | `RegisterGameplayTagEvent` | 744，默认 `NewOrRemoved`。要听每次数量变化可选 `AnyCountChange` |
| 发送一次玩法事件，例如“被击中” | `HandleGameplayEvent` | 756，带事件标签和事件资料，能触发配置了相应条件的技能 |

**这和之前的 `OwnedTags.AddTag` 有什么不同？** 普通 `FGameplayTagContainer` 把同名标签加两次仍只有一份。ASC 有标签计数。假设开始时没有这个标签，也没有其他来源，比较下面两次操作的结果。

```text
给普通容器连续 AddTag 两次，再 RemoveTag 一次      最后没有这个标签
给 ASC 连续 AddLooseGameplayTag 两次，再移除一次   计数从 0 → 1 → 2 → 1，仍然拥有
```

还有一个关键点。控件的 `OwnedTags` 和演示 Actor 的 ASC 各自保存数据。就算按 `2` 给控件加了 `State.Alive`，ASC 也不会自动获得它。`HandleGameplayEvent` 发送的是一次事件，也不会自动把事件标签永久留在 ASC 上。

### 4.3 血量、伤害、增益和冷却

先区分“数值放在哪里”和“谁改变它”。`UAttributeSet` 用来定义并保存生命值、法力等属性。GE 描述怎么修改它们。ASC 管理关联的属性集和活跃效果，并提供查询、应用和监听接口。单独创建 ASC 不会自动得到项目专用的 `Health` 属性。

| 想做什么 | 常用接口 | 行号与例子 |
| --- | --- | --- |
| 获取已有的属性集 | `GetSet<T>()` | 128，找不到时可返回空指针。`T` 要换成项目定义的属性集类型 |
| 读取不含持续修饰的基础值 | `GetNumericAttributeBase` | 227，例如基础攻击力 100 |
| 读取当前实际值 | `GetNumericAttribute` | 245，假设唯一加成为持续增加 20，此时读到 120 |
| 明确修改基础值 | `SetNumericAttributeBase` | 224，已有的持续修饰不会因此清空 |
| 血量变化时通知血条 | `GetGameplayAttributeValueChangeDelegate` | 534，回调可读旧值与新值。新代码优先用它 |
| 填效果上下文，制作本次效果的资料 | `MakeEffectContext`、`MakeOutgoingSpec` | 367、363，例如准备一个 1 级的燃烧效果 |
| 把制作好的效果应用给自己或目标 | `ApplyGameplayEffectSpecToSelf`、`ApplyGameplayEffectSpecToTarget` | 336、330，例如给自己加盾，给敌人施加燃烧 |
| 获取符合条件的效果、剩余时间 | `GetActiveEffects`、`GetActiveEffectsTimeRemaining` | 840、830，按查询条件筛选，可能返回多条结果 |
| 查询某个活跃效果的层数 | `GetCurrentStackCount` | 447，传入活跃效果句柄 |
| 移除活跃效果 | `RemoveActiveGameplayEffect` | 349，例如提前驱散燃烧。不能靠它撤回一次已经结算完的瞬时伤害 |

看代码时注意这两个 `Spec`。`FGameplayAbilitySpec` 记录“我学会了什么技能”，`FGameplayEffectSpec` 描述“本次要施加什么效果”。前者给 `GiveAbility`，后者给 `ApplyGameplayEffectSpecTo...`。

### 4.4 我想在某件事发生时收到通知

下面这些大多是**已经声明好的委托变量**。调用函数是你主动发请求，绑定委托是等事情发生时让引擎通知你。

| 监听什么 | 要找的成员 | 回调能拿到什么 |
| --- | --- | --- |
| 某个技能开始激活 | `AbilityActivatedCallbacks`，537 | 技能对象 |
| 某个技能成功提交 | `AbilityCommittedCallbacks`，546 | 技能对象。开始和提交是两个时机 |
| 技能激活失败 | `AbilityFailedCallbacks`，549 | 技能对象和失败原因标签容器。并非所有提前返回的情形都有详细标签 |
| 技能结束 | `AbilityEndedCallbacks`，540 | 技能对象 |
| 技能结束时还要知道是否被取消 | `OnAbilityEnded`，543 | `FAbilityEndedData`，可读技能、授予句柄、`bWasCancelled` |
| 收到效果或施加给目标 | `OnGameplayEffectAppliedDelegateToSelf`、`OnGameplayEffectAppliedDelegateToTarget`，513、516 | 组件、效果资料、活跃效果句柄，见第 3 节 |
| 指定属性发生变化 | `GetGameplayAttributeValueChangeDelegate(Attribute)`，534 | 属性变化资料，包括旧值和新值 |
| 指定标签增加或移除 | `RegisterGameplayTagEvent(Tag)`，744 | 标签和新的计数 |

### 4.5 输入、瞄准、动画和表现

| 需求 | 接口 | 行号与前提 |
| --- | --- | --- |
| 把按下、松开交给 ASC 的编号输入流程 | `AbilityLocalInputPressed`、`AbilityLocalInputReleased` | 1394、1395，需要项目把真实按键连接过来 |
| 通过蓝图发送输入编号 | `PressInputID`、`ReleaseInputID` | 1403、1410 |
| 确认、取消当前等待的选择 | `InputConfirm`、`InputCancel` | 1420、1426，要有对应的等待逻辑 |
| 控制瞄准用的目标 Actor | `TargetConfirm`、`TargetCancel` | 1443、1447。和直接取消技能是不同操作 |
| 播放、停止、查询当前动画蒙太奇 | `PlayMontage`、`CurrentMontageStop`、`GetCurrentMontage` | 1454、1468、1492，实际角色还要有可用的动画实例和动画资源 |
| 触发一次视听表现 | `ExecuteGameplayCue` | 911，例如命中闪光，需要相应的 GameplayCue 处理逻辑 |
| 开启、关闭持续表现 | `AddGameplayCue`、`RemoveGameplayCue` | 915、922，例如护盾光环 |

### 4.6 联机时 ASC 还会做什么？

第 259 行 `SetReplicationMode` 选择 Gameplay Effect 的复制方式。第 81～89 行列出 `Full`、`Mixed`、`Minimal`。它们控制不同客户端收到多少效果信息。选了其中一种，并不会自动完成角色属性复制、输入转发和所有客户端的 UI 更新。

第 1327 行以后的 RPC 批处理、第 1577 行以后的同步接口、还有后面的预测和复制细节，都可以等到真的做联机时再读。第一课的 `ServerOnly` 属于技能的执行策略，和这里的效果复制模式是两件事。

<a id="data"></a>

## 5. ASC 里面到底存着什么？

读头文件时经常会在后半段看到很长的成员名。先认识这五个。右边的入口能帮你查看它们，日常代码优先通过公开方法访问。

| 组件内部成员 | 存什么 | 你从哪里看 |
| --- | --- | --- |
| `AbilityActorInfo`，1544 | 拥有者、实际施放者、控制器、动画实例等关联资料 | `GetOwnerActor()`、`GetAvatarActor()` |
| `ActivatableAbilities`，1696 | 技能授予记录，包括技能、等级、输入编号、句柄等 | `FindAbilitySpecFromHandle(...)`。名字中有 Activatable 也不保证每招现在都能放 |
| `ActiveGameplayEffects`，1881 | 当前仍在起作用或由组件跟踪的活跃效果 | `GetActiveEffects(...)` |
| `GameplayTagCountContainer`，1906 | 当前拥有的标签及计数关系 | `HasMatchingGameplayTag(...)`、`GetTagCount(...)` |
| `SpawnedAttributes`，1958 | 关联的属性集对象 | `GetSet<T>()`、`GetSpawnedAttributes()` |

可以把这五项分别读成“是谁、会什么、身上有什么效果、处于什么状态、有哪些数值”。

<a id="practice"></a>

## 6. 最小练习，亲眼看看 ASC 记住了什么

### 练习 A，只检查学会了没有

先确保头文件语法完整、项目能够编译。把下面片段放在 `AHelloAbilityDemo::BeginPlay()` 里，紧接着 `if (!HelloHandle.IsValid()) { ... return; }` 的**右花括号之后**。不要放进失败分支。它沿用原函数已有的 `HelloHandle`。

```cpp
if (const FGameplayAbilitySpec* Spec = AbilitySystem->FindAbilitySpecFromHandle(HelloHandle))
{
    UE_LOG(LogTemp, Display, TEXT("[ASC] Level=%d Active=%d"),
        Spec->Level, Spec->IsActive() ? 1 : 0);
}
```

| 代码 | 它问了什么 |
| --- | --- |
| `FindAbilitySpecFromHandle(HelloHandle)` | 组件现在还能找到这条技能记录吗？ |
| `if (const FGameplayAbilitySpec* Spec = ...)` | 找到就用 `Spec` 读取，找不到就跳过，避免读空指针 |
| `Spec->Level` | 这招学了几级？ |
| `Spec->IsActive() ? 1 : 0` | 现在正在执行吗？是就打印 1，否则打印 0 |

在刚授予普通的 Hello、尚未请求激活时，预期看到 `[ASC] Level=1 Active=0`。这句话就能证明“已经学会”和“正在施放”是两件事。

读完就用完这个 `Spec` 指针。引擎头文件第 1142 行特别提醒，再次调用组件的方法后列表可能发生变化。要留到下一次使用，保存句柄，需要时重新查记录。

### 练习 B，监听一次技能开始

等 [第一课的完整 Hello 逻辑](./01_最小Demo_让技能说Hello.md) 可以运行后，再试下面这段。它用来**替换原来的激活请求**，保留前面的授予和有效性检查，避免重复释放。

```cpp
// 先登记一个回调。此时不会打印任何文字。
const FDelegateHandle Listener =
    AbilitySystem->AbilityActivatedCallbacks.AddLambda(
        [](UGameplayAbility* StartedAbility)
        {
            UE_LOG(LogTemp, Display, TEXT("[ASC] Started %s"),
                *GetNameSafe(StartedAbility));
        });

// 再发出一次施放请求。
const bool bStarted = AbilitySystem->TryActivateAbility(HelloHandle);

// 本例只观察这次本地、立即发生的激活。用完后解除监听。
AbilitySystem->AbilityActivatedCallbacks.Remove(Listener);

if (!bStarted)
{
    UE_LOG(LogTemp, Warning, TEXT("[ASC] Activation rejected"));
}
```

`[](...) { ... }` 是就地写的一个小函数，叫 Lambda。`AddLambda` 把它登记到第 537 行的原生多播委托上。这个监听针对组件上所有技能的开始事件，示例只在请求 Hello 前后短暂监听。

`StartedAbility` 到底是谁传来的？引擎的 `Private/AbilitySystemComponent_Abilities.cpp` 第 2528 行把它交给了监听者。

```cpp
AbilityActivatedCallbacks.Broadcast(Ability);
```

`Broadcast` 传进去的 `Ability`，就成为你的小函数接到的 `StartedAbility`。如果是长期监听血条或异步事件，应保留监听句柄，等界面或监听对象结束使用时再解绑。

最后区分三种句柄，别把它们混着传。

| 名字 | 用来找什么 | 交回哪里 |
| --- | --- | --- |
| `FGameplayAbilitySpecHandle HelloHandle` | 学会的那一招 | `TryActivateAbility`、`ClearAbility` |
| `FActiveGameplayEffectHandle ActiveHandle` | 正在持续的那份效果 | `RemoveActiveGameplayEffect` |
| `FDelegateHandle Listener` | 你登记的这一条监听 | 原先绑定的委托的 `Remove` |

<a id="map"></a>

## 7. 以后翻这份头文件，先跳到哪里？

| 行号 | 主要内容 |
| --- | --- |
| 107～120 | 类声明和你贴的三种委托类型 |
| 123～249 | 属性与属性集 |
| 252～322 | 复制、预测和权限相关方法 |
| 323～492、786～874 | 应用、查询、修改和移除效果 |
| 493～570 | 属性、技能和效果的通知与回调 |
| 573～765 | 标签计数、增删、查询、监听及玩法事件 |
| 768～785 | 系统内部的效果持续时间属性 |
| 876～953 | GameplayCue 视听表现 |
| **955～1233** | **第一课主要读这里。授予、激活、取消、收回、查找技能** |
| 1235～1347 | 调试和网络调用批处理 |
| 1349～1448 | 输入、确认、取消和目标选择 |
| 1450～1507 | 动画蒙太奇 |
| **1510～1575** | **组件和 Actor 的关联，尤其是第 1551 行** |
| 1577～1656 | 同步事件、输入和目标数据 |
| 1659～2011 | 组件生命周期、内部存储、复制、技能实例及其他实现支持 |

找函数时先看 `Public/AbilitySystemComponent.h` 的声明，想知道里面具体做什么，再搜 `Private/AbilitySystemComponent.cpp` 或 `Private/AbilitySystemComponent_Abilities.cpp`。如果函数已经在头文件里写了大括号，比如 `HasMatchingGameplayTag`，直接读那几行就能看到它把请求交给了谁。

**现在只做一个练习就好。** 先在第 977 行看懂 `GiveAbility` 返回什么，再完成练习 A。看到 `Level=1 Active=0` 后，再去第 1068 行看怎么使用这个句柄。

延伸阅读可对照 [UE 5.6 的 ASC 接口索引](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/GameplayAbilities/UAbilitySystemComponent?application_version=5.6)、[多播委托说明](https://dev.epicgames.com/documentation/en-us/unreal-engine/multicast-delegates-in-unreal-engine?application_version=5.6) 和 [上一课的 ActivateAbility 参数来源](./01补充2_ActivateAbility四个参数是谁传进来的.md)。
