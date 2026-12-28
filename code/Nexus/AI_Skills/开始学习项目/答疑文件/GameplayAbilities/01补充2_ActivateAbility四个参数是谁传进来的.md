# 谁调用了 ActivateAbility？括号里的四个值从哪来？

> 只讲 [HelloAbilityDemo.h 第 19～25 行](../../../../Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/HelloAbilityDemo.h)。同时打开 [HelloAbilityDemo.cpp](../../../../Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/HelloAbilityDemo.cpp)，先找到第 32 行。

## 先看你写的一行，再看引擎写的一行

你在 `HelloAbilityDemo.cpp` 第 32 行只传了一个值。先拿掉外层的 `if (!...)`，看里面真正执行的调用。

```cpp
AbilitySystem->TryActivateAbility(HelloHandle);
```

你可能正在找另一行代码，想知道“我到底在哪里把那四个值传进去了？” **这行在 UE 引擎里。** 本机 UE 5.6.1 的 `GameplayAbility.cpp` 第 1009 行，原文就是下面这样。

```cpp
ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
```

看清两个名字，前面只差一个 `Try`，说话的人却换了。

| 哪个函数 | 谁在调用谁 | 大白话 |
| --- | --- | --- |
| `TryActivateAbility(HelloHandle)` | 你的演示 Actor 请求身上的能力系统组件（ASC） | “我想用刚才学会的 Hello，能用吗？” |
| `ActivateAbility(四个参数)` | 引擎的技能代码调用你重写的技能函数 | “检查通过了。这里是你要用到的资料，开始执行吧。” |

**你只需要交出第一项的标识。** 组件还记得谁拥有它，能根据当前情况准备这次激活的信息。最后一项这次没有内容，传空指针。四个值就是这样凑齐的。

## 先把这四个值填出来

假设你在游戏里输入一次 `Summon /Script/Nexus.HelloAbilityDemo`，生成了一个演示对象。下面把这个对象叫作“演示对象 A”。为了方便举例，假设它学会 Hello 后拿到的编号是 `27`。实际编号由引擎在运行时分配。

| 第几个 | 你在函数里用的名字 | 这一次收到什么 | 谁提供的 |
| --- | --- | --- | --- |
| 1 | `Handle` | 标识 Hello 授予记录的值，假设内部编号是 `27` | 创建技能授予记录时引擎生成，Actor 拿到后又传给组件 |
| 2 | `ActorInfo` | 指向一份资料，里面记着拥有者是 A，执行者也是 A，组件是 A 身上的 `AbilitySystem` | 组件保存，项目第 22 行指定两个对象 |
| 3 | `ActivationInfo` | 一份描述这一次激活的数据。本例的执行模式是 `Authority`，表示本地有权执行 | 组件在准备本次激活时创建 |
| 4 | `TriggerEventData` | `nullptr`，意思是这次没有附带事件数据 | 直接请求激活时，引擎内部使用默认空值 |

前三项不是三个随手填写的数字。表中的 `27` 也只是让你能跟踪同一个编号。后面如果再次看到 `27`，就知道说的还是刚才学会的那一招。

## 1. 先弄清楚什么叫“参数”

先看一个只有一个参数的普通 C++ 函数。这里只是讲语法，不用往项目里加。

```cpp
void ShowLevel(int Level);  // 声明：这个函数接收一个整数

void ShowLevel(int Level)   // 实现：收到整数后做什么
{
    UE_LOG(LogTemp, Display, TEXT("Level = %d"), Level);
}
```

假设游戏里某个函数运行了下面两行。

```cpp
int MyLevel = 8;
ShowLevel(MyLevel);
```

第一行把 `8` 存入 `MyLevel`。第二行调用 `ShowLevel`，把 `8` 传过去。进入函数后，这份值在里面叫 `Level`，所以日志会打印 `Level = 8`。

- 写 `int Level` 是在说“我准备接收一个整数，在函数里叫它 `Level`”。此时还没有指定它是 8。
- 写 `ShowLevel(MyLevel)` 才发生传值。外面叫 `MyLevel`，里面叫 `Level`，名字可以不同。
- 如果再调用 `ShowLevel(12)`，这次函数里的 `Level` 就是 `12`。

回到 Hello 技能。外面叫 `HelloHandle`，进入引擎中间会叫 `AbilityToActivate`，最后在你的函数里叫 `Handle`。**名字换了，指向的依旧是同一条授予记录。**

## 2. 把你贴的原文拆开读

```cpp
protected:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};
```

从 `virtual` 开始，直到 `override;` 为止，合起来才是**一条函数声明**。换成多行是为了方便阅读。你只要先看每一行逗号或右括号前的名字。

```text
第一个位置    Handle             哪一招？
第二个位置    ActorInfo          谁拥有，谁执行？
第三个位置    ActivationInfo     这一次以什么方式执行？
第四个位置    TriggerEventData   有什么事件资料一起传来？
```

### 括号外面的几个词管什么？

| 原文 | 意思 |
| --- | --- |
| `protected:` | 下面的成员供这个类及其子类等有访问权限的代码使用。普通外部对象不能直接这样调用。演示 Actor 走的是组件公开的 `TryActivateAbility`。 |
| `virtual` | 父类允许子类重写这一步。引擎通过父类的代码发起调用时，可以执行到你写的版本。 |
| `void` | 这个函数执行完不用返回一个值。第 32 行的 `if` 判断的是另一个函数 `TryActivateAbility` 返回的布尔值。 |
| `ActivateAbility` | 函数名。引擎会在适当的时机调用它，你在 `.cpp` 第 44～65 行写具体做什么。 |
| `(...)` | 括号里按顺序写这个函数接收的参数，逗号把它们分开。 |
| `override;` | 请编译器核对“我重写的确实是父类已有的函数”。分号结束声明。即使没用第四项，也不能随手删掉它，否则对不上父类的函数。 |
| `};` | 右花括号关闭整个 `UGA_Hello` 类，分号结束这个类的定义。它不负责结束技能。 |

你复制出来的 `&#x9;` 代表制表符，只是行首缩进。代码编辑器里看到的 `*` 才是这里有语法含义的符号。

### 为什么两个参数带星号，另两个没有？

拿第一个和第二个对比。

```text
const FGameplayAbilitySpecHandle  Handle
      └──────── 类型 ──────────┘  └─ 名字

const FGameplayAbilityActorInfo*  ActorInfo
      └──────── 类型 ─────────┘↑  └─ 名字
                              指针
```

- `Handle` 和 `ActivationInfo` 没有 `*`，函数按值接收。可以先理解为拿到一份副本。这里的 `const` 表示函数内部不改写这份参数。
- `ActorInfo` 和 `TriggerEventData` 有 `*`，函数拿到的是指针，可以沿着它找到那份资料。`const` 放在类型前，表示不能通过这个指针改写那份资料。指针本身也可能是空的。
- `Handle.ToString()` 用点号访问值的方法。`ActorInfo->OwnerActor` 用箭头读取指针指向的资料中的字段。`TriggerEventData` 在本例中为空，所以不能直接写 `TriggerEventData->Target` 去读目标。

## 3. 回到项目里，一个一个追来源

这里的行号都指 `HelloAbilityDemo.cpp`。注意真实的执行顺序，组件先在第 22 行记下“谁使用”，然后在第 24 行才学会“使用哪招”。参数排列顺序和准备它们的先后顺序可以不同。

### ① Handle 为什么有值？是第 24 行那个 1 吗？

```cpp
const FGameplayAbilitySpecHandle HelloHandle =
    AbilitySystem->GiveAbility(FGameplayAbilitySpec(UGA_Hello::StaticClass(), 1));
```

**那个 `1` 是技能等级。** 为了看清标识是怎么来的，把这两行拆开。下面两行用来替代上面的写法，读懂就好，不要同时添加到项目里。

```cpp
FGameplayAbilitySpec Spec(UGA_Hello::StaticClass(), 1);
const FGameplayAbilitySpecHandle HelloHandle = AbilitySystem->GiveAbility(Spec);
```

1. 创建 `Spec`，也就是“把 1 级 Hello 授予这个对象”的记录。引擎在这条记录的构造函数里执行 `Handle.GenerateNewHandle()`，为它产生标识。继续假设是 `27`。
2. `GiveAbility(Spec)` 把记录存入这个组件的技能列表。成功后返回这条记录的 `Handle`，你用 `HelloHandle` 接住。
3. 第 32 行把 `HelloHandle` 传到 `TryActivateAbility`。组件用这个标识从自己的技能列表里找到记录，于是知道要执行 `UGA_Hello`。
4. 轮到 `UGA_Hello::ActivateAbility` 时，第一个参数 `Handle` 里装着同一标识。

```text
假设组件里有两条授予记录

标识       技能         等级
 27        Hello         1
 28        Fireball      1     ← 仅作对比，当前示例没有这招

如果只传等级 1，分不出要用哪招。传入 27，就能找到 Hello。
```

所以，自己在代码里写死 `27` 也不对。真正应该传的是 `GiveAbility` 返回的那个值。

### ② ActorInfo 从哪来？为什么有两个 this？

第 22 行已经把关键资料交给组件了。

```cpp
AbilitySystem->InitAbilityActorInfo(this, this);
```

这一行写在 `AHelloAbilityDemo::BeginPlay()` 里，所以这里的两个 `this` 都表示当前演示对象 A。它们放在不同位置，含义不同。

| 资料里的字段 | 谁填的 | 本例的值 |
| --- | --- | --- |
| `OwnerActor` | 第一个 `this` | A 持有这套能力 |
| `AvatarActor` | 第二个 `this` | A 在游戏世界里施放技能 |
| `AbilitySystemComponent` | 组件在自己的函数里把自己也记进去 | A 身上的 `AbilitySystem` |

**为什么明明只传了两个对象，资料里却有三个字段？** 引擎里还有下面这行。它写在 `UAbilitySystemComponent::InitAbilityActorInfo` 里面。

```cpp
AbilityActorInfo->InitFromActor(InOwnerActor, InAvatarActor, this);
```

进入了组件的成员函数后，最后那个 `this` 指组件自己。你可以按三行来读。

```text
A 的 BeginPlay 里              this 是演示对象 A
组件的 InitAbilityActorInfo 里  this 是 A 身上的组件
技能的 ActivateAbility 里       this 是 Hello 技能实例
```

组件注册时会准备好存放资料的对象。第 22 行填入它的关联信息。激活时，组件执行 `AbilityActorInfo.Get()` 取得指针，再把它放在第二个参数的位置。这样即使技能函数里的 `this` 已经是技能自己，它也能通过 `ActorInfo` 找回是谁在施放。

### ③ ActivationInfo 没在项目里赋值，怎么就有了？

这份资料由引擎在**处理这一次激活请求**时准备。项目代码不需要预先填写。UE 5.6.1 的 `InternalTryActivateAbility` 中有这样一行。

```cpp
ActivationInfo = FGameplayAbilityActivationInfo(ActorInfo->OwnerActor.Get());
```

从里面往外读。先从第二个参数的资料里找到拥有者 A，再根据 A 当前的网络角色，构造这一次的激活信息。当前示例在单机权威端执行，`ActivationInfo.ActivationMode` 为 `Authority`。可以理解成“这一次由本地这一端做决定并执行”。

| 让同一个 A 学一次 Hello，再连续使用两次 | 第一次 | 第二次 |
| --- | --- | --- |
| `Handle` | 假设是 27 | 仍然是 27 |
| `ActorInfo` | 指向 A 的关联资料 | 仍然指向 A 的关联资料 |
| `ActivationInfo` | 为第一次激活准备 | 为第二次重新准备 |
| `TriggerEventData` | 空 | 仍然为空 |

两次的执行模式都可能是 `Authority`。每次重新准备信息，并不意味着里面每个字段都必须变化。`ActivationInfo` 也不是第几次使用的计数器。

### ④ TriggerEventData 既然没传，为什么还写在这里？

引擎允许用不同方式触发技能。当前示例通过句柄直接请求施放，另外一些技能会由一个 Gameplay Event 触发。

| 触发方式 | 第四个参数可能有什么 |
| --- | --- |
| 本例直接请求使用 Hello | `nullptr`，没有附带事件 |
| 假设“被击中”事件触发反击 | 发送者可以附带事件标签、攻击者、目标、伤害值等信息，反击技能再读取它们 |

这里还能追到空值的来源。组件从 `TryActivateAbility` 调用内部函数时，只明确写了 `InternalTryActivateAbility(AbilityToActivate)`。内部函数声明给最后一项设置了默认值 `const FGameplayEventData* TriggerEventData = nullptr`。所以这次调用沿用默认值，最后仍把这个空指针传给你的技能。

**函数规定要接收四项，“没有事件数据”本身也是第四项可以收到的值。** 如果以后需要读事件资料，先判断指针是否为空。

```cpp
if (TriggerEventData)
{
    // 只有确实收到事件数据，才进入这里。
    const float Amount = TriggerEventData->EventMagnitude;
    UE_LOG(LogTemp, Display, TEXT("Amount = %f"), Amount);
}
```

按当前 Hello 示例的调用方式，这段分支会被跳过。

## 4. 四个值都准备好之后，为什么偏偏进入我写的函数？

你在头文件里写过 `class NEXUS_API UGA_Hello : public UGameplayAbility`。这表示 `UGA_Hello` 继承了 UE 的技能基类。基类提供了调用技能的流程，你用 `override` 写了其中“具体做什么”这一步。

```text
你写的 AHelloAbilityDemo::BeginPlay                         项目 .cpp 第 32 行
    ↓  把 HelloHandle 交给组件
组件的 TryActivateAbility                                 UE 引擎
    ↓  通过标识查找技能，进入内部处理
组件的 InternalTryActivateAbility                         UE 引擎
    ↓  取出 ActorInfo，检查条件，准备 ActivationInfo
技能基类的 CallActivateAbility                             UE 引擎
    ↓  调用 ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData)
你写的 UGA_Hello::ActivateAbility                          项目 .cpp 第 44 行
    ↓  第 50 行提交成功，第 57 行写日志，第 60 行请求显示绿字
第 63 行结束这一次施放
```

这里也能解释 `protected` 和 `virtual` 为什么能一起用。调用发生在技能基类自己的成员函数里面，所以它有权调用受保护的技能方法。又因为这个方法是虚函数，本次实际使用的对象是 `UGA_Hello`，于是执行你的版本。

**为什么第 50 行的 `CommitAbility` 和第 63 行的 `EndAbility` 又把前三项传回去？** 因为提交和结束都要处理正确的技能记录、拥有者和这次激活。第四项只是可能附带的事件资料，这两个函数不需要它。

## 5. 不改代码，亲眼看这四个值

如果你只想验证一件事，试试下面的两个断点。断点就是让程序运行到某一行时先停下来，方便你看变量。

1. 先按 [第一课](./01_最小Demo_让技能说Hello.md) 编译示例并打开 Nexus。用 Visual Studio 打开项目，选择「调试 → 附加到进程」，选窗口标题对应 Nexus 的 `UnrealEditor.exe`，使用本机 C++ 调试。
2. 在 `HelloAbilityDemo.cpp` **第 32 行**和**第 50 行**左边的空白栏各点一下。看到两个实心红点，就说明断点已经绑定。第 50 行是进入技能函数后第一条执行语句。
3. 用单机播放，在游戏控制台输入 `Summon /Script/Nexus.HelloAbilityDemo`。如果已经把演示 Actor 放进关卡，点击播放就可能直接停在第一个断点，不必再生成。
4. 停在第 32 行时，把鼠标放在 `HelloHandle` 上，展开看里面的编号。记下它。此处还在 Actor 函数里，找不到后面三个技能形参是正常的。
5. 按 `F5` 继续。如果激活成功，会停在第 50 行。打开「调试 → 窗口 → 局部变量」，展开下面四项。此时第 50 行还没执行，但四个参数已经收到了。

| 在第 50 行观察 | 重点看什么 |
| --- | --- |
| `Handle` | 内部编号和第 32 行记下的相同吗？ |
| `ActorInfo` | 展开 `OwnerActor` 和 `AvatarActor`，两者都应指向刚才生成的演示 Actor |
| `ActivationInfo` | 展开 `ActivationMode`，本例预期为 `Authority` |
| `TriggerEventData` | 指针值应为 `nullptr` 或全零地址 |

最后再按 `F5` 继续运行，才会执行后面的打印和结束逻辑。若看到“变量已被优化掉”，那是 Development Editor 编译优化可能造成的调试限制，不能据此判断参数为空。

### 想知道谁调用了你写的函数？

在第二个断点停下时，打开「调试 → 窗口 → 调用堆栈」。从当前的 `UGA_Hello::ActivateAbility` 往下找 `CallActivateAbility` 和 `TryActivateAbility`。有些引擎函数可能因为缺少调试符号或被内联而不显示，读懂上面的流程已经足够。

## 6. 想自己翻引擎源码时再看这里

下面的位置按本机 UE 5.6.1 核对。起点为 `Engine/Plugins/Runtime/GameplayAbilities/Source/GameplayAbilities/`。其他引擎版本可以按函数名找。

| 想验证哪件事 | 文件和行号 | 搜索词 |
| --- | --- | --- |
| 谁生成了技能标识 | `Private/GameplayAbilityTypes.cpp` 第 330～342 行 | `Handle.GenerateNewHandle()` |
| 谁保存记录并返回标识 | `Private/AbilitySystemComponent_Abilities.cpp` 第 297～310 行 | `return OwnedSpec.Handle` |
| 谁准备对象资料并填入三个字段 | `Private/AbilitySystemComponent.cpp` 第 224～228 行、`Private/AbilitySystemComponent_Abilities.cpp` 第 147 行、`Private/GameplayAbilityTypes.cpp` 第 23～30 行 | `AllocAbilityActorInfo`、`InitFromActor` |
| 谁提供空事件参数 | `Public/AbilitySystemComponent.h` 第 1220 行、`Private/AbilitySystemComponent_Abilities.cpp` 第 1661 行 | `InternalTryActivateAbility` |
| 谁取出关联资料并准备本次激活信息 | `Private/AbilitySystemComponent_Abilities.cpp` 第 1705、1843～1848 行，`Private/GameplayAbilityTypes.cpp` 第 153～159 行 | `AbilityActorInfo.Get()`、`NewActivationInfo`、`ActivationMode` |
| 谁把四个参数传进你的函数 | `Private/AbilitySystemComponent_Abilities.cpp` 第 1901 行、`Private/Abilities/GameplayAbility.cpp` 第 1006～1010 行 | `CallActivateAbility`、`ActivateAbility(Handle, ActorInfo` |

回到最初那段声明，只要能读成一句话就够了。

> 当 GAS 决定让我的 Hello 技能执行时，请把**哪一招、谁在用、这次怎么执行、有没有触发事件**这四项交给我。我在 `.cpp` 里写收到它们以后做什么。
