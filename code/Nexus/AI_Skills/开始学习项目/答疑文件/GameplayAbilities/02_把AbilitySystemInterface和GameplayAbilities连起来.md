# 第 2 课 · 玩家踩踏板，隐藏的桥显现

玩家走进触发区域，前方的桥出现并能通行。**踩踏板的是玩家，拥有和执行显现技能的是桥。** 踏板只需要问桥要到技能组件，就能发出激活请求。

本课按 UE 5.6 单机关卡编写。沿用原类名 `AInterfaceHelloDemo`，方便已有蓝图继续引用。这个类现在表示关卡里的技能目标，外观和组件由你在蓝图里选择。

## 1. 以前构造函数里的两行去哪了？

| 之前 | 现在 |
| --- | --- |
| C++ 创建一个固定的 `AbilitySystem` 子对象 | 在目标蓝图添加一个 `Ability System Component`。C++ 通过类型找到它，组件改名也能找到 |
| C++ 创建 `HelloText`，固定显示一行字 | 在蓝图里添加静态网格体，模型、材质和尺寸都由编辑器配置 |
| `BeginPlay` 直接激活固定技能 | 玩家走进触发器后，触发器读取关卡中选好的目标和技能类 |

`CreateDefaultSubobject` 中的 `TEXT("AbilitySystem")` 是子对象的内部名称。真正决定组件类型的是尖括号里的 `UAbilitySystemComponent`。以前替换字符串只会改名字。现在把组件的创建交给蓝图，C++ 只保留接口需要返回的类型。

## 2. 在关卡里怎么配置

### 第一步，做一座能接收技能的桥

1. 以 C++ 类 `InterfaceHelloDemo` 为父类，新建蓝图 `BP_HiddenBridge`。
2. 在蓝图的「组件」面板添加一个 **Ability System Component**。保留一份即可，名称自定。
3. 添加一个 **Static Mesh** 组件，选桥面模型。没有桥模型时，可以把立方体拉长、压扁。设置好可阻挡玩家的碰撞，例如 `BlockAll`，模型本身也需要有碰撞几何。
4. 将蓝图拖到关卡里的缺口处。详情面板中 **Ability Demo → Start Hidden** 保持开启。

开始游戏时，这座桥会隐藏并关闭 Actor 碰撞。这样玩家不能提前走在一座看不见的桥上。编辑器里仍能看到桥，方便摆放。

### 第二步，放一个触发区域

在关卡里放置 C++ 类 `DemoAbilityTrigger`，移到桥前方的地面上，调整盒子大小，让玩家能走进去。选中它，在「详情 → Ability Demo」里设置以下属性。

| 详情面板字段 | 本场景设置 | 对应含义 |
| --- | --- | --- |
| **Target Actor** | 用吸管选中关卡里那座 `BP_HiddenBridge` | 接收技能的实例，别选成踩踏板的玩家 |
| **Ability Class** | 选择 `GA_DemoReveal` | 要激活的技能类，可换成自己的技能蓝图 |
| **Ability Level** | `1` | 临时授予的技能等级。目标已有该技能时保留原等级 |
| **Activate On Overlap** | 开启 | 玩家进入区域时自动触发。关闭后可由蓝图主动调用 `Try Trigger Ability` |

触发器用的是 UE 自带的盒形触发区域。游戏中若要看见踏板外形，可以另放一块踏板模型。负责检测的盒子放在模型上方，与玩家胶囊体重叠。

**预期效果**　单机播放后，玩家从区域外走进去，桥出现并能通行。离开区域后桥仍然保留。当前版本提供 C++ 类，桥的蓝图、外观和关卡引用需要在编辑器里配置。

## 3. 对着代码看一遍执行顺序

### ①～③ 桥提供 ASC

[InterfaceHelloDemo.h](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/InterfaceHelloDemo.h) · [InterfaceHelloDemo.cpp](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/InterfaceHelloDemo.cpp)

```cpp
UAbilitySystemComponent* AInterfaceHelloDemo::GetAbilitySystemComponent() const
{
    return FindComponentByClass<UAbilitySystemComponent>();
}
```

这里没有入参。函数在当前 Actor 上按类型查找组件，返回第一个匹配的 ASC 指针，找不到就返回 `nullptr`。它不会帮你新建组件。

蓝图组件初始化完成后，桥在 `PostInitializeComponents()` 中调用 `ASC->InitAbilityActorInfo(this, this)`。两个 `this` 都是桥，分别表示技能持有者和执行技能的对象。

### ④～⑤ 踏板通过接口找到桥的 ASC

[DemoAbilityTrigger.h](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/DemoAbilityTrigger.h) · [DemoAbilityTrigger.cpp](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/DemoAbilityTrigger.cpp)

```cpp
const IAbilitySystemInterface* Target = Cast<IAbilitySystemInterface>(TargetActor.Get());
UAbilitySystemComponent* ASC = Target ? Target->GetAbilitySystemComponent() : nullptr;
```

- `OtherActor` 是刚走进盒子的对象。代码判断它是否为玩家控制的 Pawn，决定要不要触发。
- `TargetActor` 是你用吸管选择的桥。`Cast` 查询这个对象是否实现了接口，成功则得到接口指针。
- 第二行的 `? :` 表示如果有接口，就调用桥实现的函数。没有接口就得到空指针。踏板不知道桥的蓝图叫什么，也不需要访问它的私有成员。

### ⑥～⑦ 查记录、授予、激活

```cpp
// 看目标是否早就拥有该技能。
const FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(AbilityClass);
```

| 目标当前情况 | 踏板的处理 |
| --- | --- |
| 已有技能 | 使用已有授予记录和原等级，技能结束时保留它 |
| 尚未拥有 | 创建 `FGameplayAbilitySpec`，调用 `GiveAbility`，再用返回的句柄调用 `FindAbilitySpecFromHandle` 读回记录 |
| 已在执行 | 此次不重复激活 |

只在需要临时授予时，才会构造下面这条记录。

```cpp
const FGameplayAbilitySpec NewSpec(
    AbilityClass,  // 你在踏板详情面板里选择的技能类
    AbilityLevel,  // 你填写的等级
    INDEX_NONE,    // 由场景交互触发，没有按键编号
    this           // 此处在踏板的函数中，所以来源对象是踏板
);
```

查到记录后，踏板取出 `Spec->Handle`，调用 `ASC->TryActivateAbility(Handle)`。临时授予的记录才会调用 `SetRemoveAbilityOnEnd`。如果技能还在运行，就等结束后收回。如果技能已瞬间结束或激活失败，就立即收回。

### ⑧～⑩ 技能让桥显现

[GA_DemoReveal.h](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/GA_DemoReveal.h) · [GA_DemoReveal.cpp](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/GA_DemoReveal.cpp)

激活通过时，GAS 自动调用 `UGA_DemoReveal::ActivateAbility`。它先取得 `ActorInfo->AvatarActor`，再用 `CommitAbility` 提交本次技能。提交成功后执行核心逻辑。

```cpp
Avatar->SetActorHiddenInGame(false);   // 显示桥
if (bEnableCollisionOnReveal)
{
    Avatar->SetActorEnableCollision(true);  // 恢复 Actor 碰撞，具体阻挡规则由模型组件决定
}
```

`Avatar` 是桥，因为初始化时第二个 `this` 是桥。`EndAbility` 结束的是本次技能，桥的显示状态不会自动撤销。

## 4. 想换成其他交互，改哪里？

- **换成宝箱**　为 `InterfaceHelloDemo` 创建带宝箱网格体的蓝图，添加 ASC，把踏板的 `Target Actor` 换成宝箱。
- **让装饰物出现但不挡路**　创建继承 `GA_DemoReveal` 的技能蓝图，在类默认值中关闭 `Enable Collision On Reveal`，把踏板的 `Ability Class` 切换到这个技能蓝图。目标仍需开启 `Start Hidden`，确保出现前已关闭碰撞。
- **改成按键触发**　关闭 `Activate On Overlap`。在自己的交互蓝图里持有这个触发器的引用，按键时调用 `Try Trigger Ability`。无入参，返回 `bool`，表示此次是否成功发起激活请求。
- **换成已有角色**　目标只要实现 `IAbilitySystemInterface` 并返回已初始化的 ASC，踏板就能向它发出请求。此时应选择适合该角色的技能。

如果踩上去没有反应，优先看目标是否选对、蓝图是否添加了 ASC、踏板是否选了技能类，以及触发盒与玩家胶囊体是否允许产生重叠事件。

## 5. 看图串起来 · 玩家踩的是踏板，为什么显现的是桥？

**从上往下看，箭头指向接收请求的一方。** 图里画的是第一次踩上踏板、桥还没有显现技能的情况。

```mermaid
sequenceDiagram
    actor P as 玩家
    participant T as 踏板
    participant B as 桥
    participant C as 桥的 ASC
    participant G as 显现技能

    B->>C: 初始化，持有者和执行者都是桥
    Note over B,C: 桥先隐藏，碰撞关闭

    P->>T: ① 踩上踏板
    Note over T,B: 踏板的 TargetActor 已经选中了桥
    T->>B: ② 通过接口问桥<br/>GetAbilitySystemComponent()
    B-->>T: ③ 返回桥的 ASC 指针

    T->>C: ④ 查技能记录，发现还没有
    T->>C: ⑤ 临时授予显现技能<br/>GiveAbility
    C-->>T: 返回这条技能记录的句柄 Handle
    T->>C: ⑥ 用句柄请求激活<br/>TryActivateAbility
    C->>G: ⑦ 调用 ActivateAbility<br/>传入的 Avatar 是桥
    G->>B: ⑧ 提交成功，让桥显现并恢复碰撞
    G-->>C: ⑨ 结束本次施放
    Note over P,B: 桥保持可见，玩家可以过桥
```

**先看第 ②～③ 步。** `IAbilitySystemInterface` 就是踏板向桥询问 ASC 的约定，所以图里没有给它单独画一列。桥回答后，踏板拿到的是桥上已有的组件指针。

**再看第 ⑦～⑧ 步。** 桥初始化组件时传了 `InitAbilityActorInfo(this, this)`。第二个 `this` 决定了技能执行时的 `Avatar` 是桥。

| 代码里的名字 | 图里对应谁 | 谁决定的 |
| --- | --- | --- |
| `OtherActor` | 玩家 | 谁走进了触发区域 |
| `TargetActor` | 桥 | 你在踏板详情面板里用吸管选了谁 |
| `Avatar` | 桥 | 初始化 ASC 时传入的第二个参数 |

**把吸管改选成另一座桥会怎样？** 玩家和踏板都没变。第 ② 步开始，踏板问的是另一座桥，拿到的也是另一座桥的 ASC。最后显现的就是那座桥。
