# 第 1 课补充 · 逐行读懂 HelloAbilityDemo.h 和 HelloAbilityDemo.cpp

这篇只讲上一课写的两个文件。**先不用写代码，也不用背这些长名字。** 打开 [HelloAbilityDemo.h](../../../../Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/HelloAbilityDemo.h) 和 [HelloAbilityDemo.cpp](../../../../Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/HelloAbilityDemo.cpp)，把编辑器和这篇笔记并排放好。下文的行号对应这两个文件各自的行号。

## 先看屏幕上的字是从哪里来的

在 `.cpp` 文件里搜索 `Hello, GAS!`，会找到两处。第 57 行把文字写进输出日志，第 60 行才负责在游戏画面上显示绿色文字。如果你只想改屏幕上那句话，**只改第 60 行最后一对引号里的内容**就够了。

那前面为什么还写了这么多代码？因为我们要练习的是“让游戏中的一个对象学会一个技能，再用一次”。这行绿字是我们用来判断技能执行到哪一步的信号。

| 先认这三个名字 | 它在这个例子里是谁 | 它负责什么 |
| --- | --- | --- |
| `AHelloAbilityDemo` | 可以放进关卡的演示对象，UE 把这种场景对象叫 Actor | 开局准备好组件，学会技能，请求使用一次 |
| `AbilitySystem` | 上面这个对象身上的能力系统组件，简称 ASC | 保存学会了哪些技能，检查这次能不能使用 |
| `UGA_Hello` | 一个具体的技能类 | 这次被激活后，打印文字，再结束 |

**最容易混淆的地方是这里有两个类。** `AHelloAbilityDemo` 说“我要用技能”，`UGA_Hello` 规定“用这招时干什么”。实际发生的事情可以先读成下面几句话。

```text
演示对象 → 组件    请让我学会 Hello。
组件 → 演示对象    已经记下了，给你一个标识，代码里叫 HelloHandle。
演示对象 → 组件    请使用 HelloHandle 对应的技能。
组件 → Hello 技能  检查通过，现在轮到你执行。
Hello 技能         打印 Hello, GAS!，结束这一次施放。
```

第一次读可以先跳到 [第 32 行为什么会执行到第 44 行](#jump)。想从文件开头读，就从下面开始。

## 两个文件怎么配合？

- **`.h` 头文件**写清楚有哪些类、类里有什么变量和函数、函数接收什么参数。这叫声明。
- **`.cpp` 源文件**写出函数的大括号里具体要做什么。这叫实现。

拿同一个函数对照。`.h` 第 37 行的 `virtual void BeginPlay() override;` 告诉编译器这个类提供了 `BeginPlay`。`.cpp` 第 13～36 行的 `void AHelloAbilityDemo::BeginPlay() { ... }` 写出了它的内容。你看到的是同一个函数的两个部分，所以游戏不会因此执行两次。

如果只记一个查代码的方法，就记这个。**在头文件看到函数名，就去源文件搜 `::函数名(`。** 比如搜 `::BeginPlay(` 或 `::ActivateAbility(`。

| 在 .h 里看到 | 去 .cpp 看 | 谁会让它执行 |
| --- | --- | --- |
| 第 17 行 `UGA_Hello()` | 第 38～42 行 | UE 构造这个技能对象时 |
| 第 20～24 行 `ActivateAbility(...)` | 第 44～65 行 | GAS 同意激活之后 |
| 第 34 行 `AHelloAbilityDemo()` | 第 7～11 行 | UE 构造演示对象时 |
| 第 37 行 `BeginPlay()` | 第 13～36 行 | 这个 Actor 进入游戏、开始运行时 |
| 第 41 行 `AbilitySystem` | 第 10 行赋值，第 22、24、32 行使用 | 它是变量，保存的是组件引用 |

> 行号按当前源码快照标注。每个代码块直接摘自原文件，不用再复制回项目。空行只用来分段，不执行任何操作。头文件的空行是 2、7、9、15、18、26、32、35、38，源文件的空行是 2、6、12、20、30、37、43、56、62。

## 一、从头读 HelloAbilityDemo.h，共 42 行

### .h 第 1～8 行 · 引入这个文件要用到的类型

```cpp
#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameFramework/Actor.h"
#include "HelloAbilityDemo.generated.h"

class UAbilitySystemComponent;
```

- **第 1 行**　`#pragma once` 告诉编译器，在编译同一个源文件时，就算绕了几层头文件又包含到这里，也只处理这份头文件一次，防止重复定义。
- **第 3 行**　`#include` 可以先理解为“把另一个头文件里的声明带进来”。`CoreMinimal.h` 提供常用的 UE 基础类型和宏。和 JS 的 `import` 有一点相似，但这里是编译前处理头文件。
- **第 4 行**　引入 `UGameplayAbility` 的完整定义。第 12 行要继承它，编译器得先知道这个父类有什么。
- **第 5 行**　引入 `AActor` 的完整定义。第 29 行的演示对象要继承它。
- **第 6 行**　`HelloAbilityDemo.generated.h` 由 UE 的头文件工具 UHT 生成，配合下面的 `UCLASS` 和 `GENERATED_BODY` 工作。文件名跟当前头文件对应，写在本文件所有 `#include` 的最后。你不用手写生成文件。
- **第 8 行**　`class UAbilitySystemComponent;` 是前向声明。先告诉编译器“有一个类叫这个名字”。第 41 行只保存指向它的引用，此处知道名字就够了。等到 `.cpp` 里要调用它的函数，再引入完整头文件。

到这里还没有创建出任何技能。上面是在给编译器准备信息。

### .h 第 10～17 行 · 声明第一个类，Hello 技能

```cpp
// 技能本身只负责本次释放的逻辑。
UCLASS()
class NEXUS_API UGA_Hello : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Hello();
```

- **第 10 行**　`//` 后面是写给人看的注释。这一行提醒我们，技能管自己被用出来后要做的事。
- **第 11 行**　`UCLASS()` 是 UE 的标记。它让 UE 的反射系统认识紧随其后的 C++ 类。反射可以先理解为引擎能在运行时知道这个类叫什么、继承自谁。
- **第 12 行**　定义一个叫 `UGA_Hello` 的类，它继承 UE 已经提供的 `UGameplayAbility`。如果你写过 JS，可以先把 `: public UGameplayAbility` 读成 `extends UGameplayAbility`。
- **第 13 行**　左花括号 `{` 开始这个类的内容，一直到第 25 行结束。
- **第 14 行**　`GENERATED_BODY()` 把这个类需要的 UE 生成代码接进来。上面第 6 行的生成头文件和它配套。
- **第 16 行**　`public:` 表示下面的成员允许从类外访问，直到遇到下一个访问范围标记。
- **第 17 行**　`UGA_Hello();` 与类同名，前面没有返回类型，所以它是构造函数。构造技能对象时用它设置默认值，具体设置写在 `.cpp` 第 38～42 行。每次施放时要做的事写在 `ActivateAbility` 里。

第 12 行比较长，可以拆成四段读。

| 片段 | 怎么理解 |
| --- | --- |
| `class` | 我要定义一种新类型 |
| `NEXUS_API` | Nexus 模块的导出或导入标记，让其他模块能使用导出的类。它和网络请求无关 |
| `UGA_Hello` | 我给技能类取的名字。`U` 是 UE 对这类对象的命名前缀，`GA` 是 Gameplay Ability 的缩写，`Hello` 是这招的名字 |
| `: public UGameplayAbility` | 沿用引擎技能基类的功能，比如稍后调用的 `CommitAbility` 和 `EndAbility` |

### .h 第 19～25 行 · 声明释放技能时要执行的函数

```cpp
protected:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};
```

- **第 19 行**　`protected:` 表示接下来的成员可由本类和子类使用。外部的演示 Actor 通过 ASC 请求施放，这样 GAS 可以先检查激活条件。
- **第 20 行**　`virtual` 表示这个函数可以由子类提供专门的实现。`void` 表示它不把计算结果返回给调用方。`ActivateAbility(` 打开参数列表，接下来四行仍属于这一个函数。
- **第 21 行**　`Handle` 告诉 GAS 本次使用的是哪条已授予的技能记录。`FGameplayAbilitySpecHandle` 是类型，`Handle` 是参数名。你可以把它理解成用来查找这条记录的编号。
- **第 22 行**　`ActorInfo` 指向与这次技能有关的对象信息，例如谁拥有技能、谁在场景里施放、用的是哪个 ASC。`*` 表示指针，`const` 放在所指类型前，表示不通过这个指针改写那份信息。
- **第 23 行**　`ActivationInfo` 描述这一次激活的执行情况，例如激活模式。区分一下，`Handle` 认的是学会的那招，`ActivationInfo` 描述的是这次使用。这里和第 21 行一样按值接收参数，`const` 限制函数内对该参数的修改。
- **第 24 行**　`TriggerEventData` 是可选的触发事件数据。这次直接请求激活，没有额外事件数据，可以为空。`)` 收起参数列表，`override` 让编译器检查这是不是正确重写了父类函数，`;` 结束声明。
- **第 25 行**　`};` 结束 `UGA_Hello` 的类定义。C++ 的类定义在右花括号后还要有分号。

**这四个参数谁来填？** 我们只在 `.cpp` 第 32 行把 `HelloHandle` 交给 ASC。引擎找到相应的技能、准备好数据后，再调用第 44 行开始的函数。写示例时需要保留父类规定的函数签名，即使这招没使用最后一个参数。

### .h 第 27～37 行 · 声明第二个类，能放进场景的演示对象

```cpp
// 放进关卡或在单机 PIE 中生成，才会运行这个演示。
UCLASS()
class NEXUS_API AHelloAbilityDemo : public AActor
{
	GENERATED_BODY()

public:
	AHelloAbilityDemo();

protected:
	virtual void BeginPlay() override;
```

- **第 27 行**　这句注释说明如何启动演示。PIE 是 Play In Editor，指点击编辑器里的「播放」在编辑器中运行游戏。
- **第 28 行**　又出现一次 `UCLASS()`，因为下面是另一个需要让 UE 识别的类。
- **第 29 行**　`AHelloAbilityDemo` 继承 `AActor`，因此能在场景里生成。`A` 是 Actor 类的命名前缀。控制台用的是去掉这个前缀后的 `HelloAbilityDemo`。
- **第 30 行**　开始第二个类的内容。第 25 行已经关闭了技能类，这是两个独立的类。
- **第 31 行**　第二个类有自己的一份 `GENERATED_BODY()`，把它对应的 UE 生成代码接进来。
- **第 33 行**　打开公开区域。
- **第 34 行**　声明演示 Actor 的构造函数。它会准备场景根组件和能力系统组件，具体在 `.cpp` 第 7～11 行。
- **第 36 行**　下面进入受保护区域。这个 Actor 自己或它的子类可以使用这里声明的成员。
- **第 37 行**　重写父类的 `BeginPlay()`。括号里没有参数，`void` 表示没有返回值。放在关卡中的 Actor 在开始游戏时执行它，游戏中途生成的 Actor 则在进入已开始运行的世界时执行它。

### .h 第 39～42 行 · 留一个位置，记住自己的能力系统组件

```cpp
private:
	UPROPERTY(VisibleAnywhere, Category = "GAS")
	TObjectPtr<UAbilitySystemComponent> AbilitySystem;
};
```

- **第 39 行**　`private:` 表示这个区域的成员只供本类直接使用。外部代码不能随便通过这个变量替换组件。
- **第 40 行**　`UPROPERTY(...)` 标记紧随其后的成员，让 UE 的属性系统认识它。`VisibleAnywhere` 让这个属性在相关详情面板可见，不能在那里直接替换这条引用。`Category = "GAS"` 指定面板中的分组名。
- **第 41 行**　`TObjectPtr<UAbilitySystemComponent>` 是指向 UE 能力系统组件的对象指针类型，`AbilitySystem` 是变量名。这里先声明成员，真正创建组件并把引用存进去的是 `.cpp` 第 10 行。
- **第 42 行**　第二个类定义结束。头文件到这里就读完了。

**为什么把 `AbilitySystem` 写成成员变量？** 第 10 行构造时要存进去，第 22、24、32 行开始游戏后还要拿出来用。每生成一个演示 Actor，就有它自己的组件。

## 二、从头读 HelloAbilityDemo.cpp，共 65 行

先记一个区别。函数体写在第几行，决定你去哪里读它。函数什么时候执行，取决于谁调用了它。下面先按文件顺序解释，再在第 32 行跟着一次真正的调用走。

### .cpp 第 1～5 行 · 把实现时需要用的东西引进来

```cpp
#include "HelloAbilityDemo.h"

#include "AbilitySystemComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/Engine.h"
```

- **第 1 行**　先包含自己的头文件。这样编译器能看到刚才的两个类，核对下面写的函数和头文件中声明的是否一致。
- **第 3 行**　包含能力系统组件的完整定义。现在编译器知道它有 `InitAbilityActorInfo`、`GiveAbility`、`TryActivateAbility` 等方法。对照 `.h` 第 8 行，前面只是提前说这个类存在。
- **第 4 行**　包含 `USceneComponent` 的定义。第 9 行用它给演示 Actor 创建一个可以表示位置、旋转和缩放的根组件。
- **第 5 行**　包含引擎对象的相关定义，第 58～60 行会用 `GEngine` 调用在游戏画面上打印文字的方法。

### .cpp 第 7～11 行 · 构造演示 Actor，准备两个组件

```cpp
AHelloAbilityDemo::AHelloAbilityDemo()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
}
```

- **第 7 行**　`AHelloAbilityDemo::AHelloAbilityDemo()` 看起来把名字写了两遍。`::` 左边回答“属于哪个类”，右边回答“正在实现哪个函数”。这里右边是构造函数，所以和类名一样。
- **第 8 行**　开始构造函数的函数体。函数体就是调用这个函数时会执行的语句。
- **第 9 行**　先执行里面的 `CreateDefaultSubobject<USceneComponent>(TEXT("Root"))`，创建名为 `Root` 的默认场景组件。再由外层的 `SetRootComponent(...)` 把它指定为根。它提供空间位置，本身不会显示人物或模型。
- **第 10 行**　创建一个类型为 `UAbilitySystemComponent` 的默认组件，并把它的引用赋给 `.h` 第 41 行的成员 `AbilitySystem`。左边是 C++ 变量名，右边引号里的 `"AbilitySystem"` 是 UE 给这个子对象用的名字。
- **第 11 行**　构造函数到这里结束。这个 Actor 已经带着组件了，但我们还没有教它 Hello 技能。

#### 看懂第 10 行的三组括号

| 写法 | 作用 |
| --- | --- |
| `<UAbilitySystemComponent>` | 尖括号里写要创建的类型。这是 C++ 模板参数 |
| `(TEXT("AbilitySystem"))` | 圆括号里传给创建函数一个参数，也就是组件名 |
| `TEXT("AbilitySystem")` | `TEXT` 把字符串字面量写成 UE 这里需要的字符形式，双引号里面才是文字 |

在游戏里用 `Summon` 后看不到一个人或一颗球很正常，这个演示没有加可见的网格体。要观察的是文字和日志。

### .cpp 第 13～19 行 · 游戏开始，先判断是否继续

```cpp
void AHelloAbilityDemo::BeginPlay()
{
	Super::BeginPlay();
	if (!HasAuthority())
	{
		return;
	}
```

- **第 13 行**　这次 `::` 左边仍是 `AHelloAbilityDemo`，右边变成了 `BeginPlay`。前面的 `void` 是返回类型。它实现了 `.h` 第 37 行的声明。
- **第 14 行**　从这里开始执行自己的开局逻辑。
- **第 15 行**　`Super::BeginPlay();` 先执行父类 `AActor` 原来的开局处理，让它完成组件开始运行等工作。`Super` 是 UE 为这里的父类提供的名字。写过 JS 的话，可以类比 `super.beginPlay()`。
- **第 16 行**　`HasAuthority()` 问“当前这一端对这个 Actor 有权威吗？”`!` 表示取反。合起来读作“如果没有权威，就执行下面这段”。GAS 授予技能需要权威端处理，示例在单机下会继续往下走。
- **第 17 行**　开始没有权威时才执行的分支。
- **第 18 行**　`return;` 立即退出当前的 `BeginPlay`。后面第 22 行开始的代码就不会执行。这不会关闭游戏，也不会销毁 Actor。
- **第 19 行**　结束这个 `if` 的范围。正常单机练习中跳过第 17～18 行，继续执行第 22 行。

把 `!` 想成“没有”或者“失败”就容易读了。

| `HasAuthority()` 的结果 | 前面加 `!` 后 | 下一步 |
| --- | --- | --- |
| `true`，有权威 | `false` | 跳过 `return`，继续 |
| `false`，没有权威 | `true` | 进入大括号，提前返回 |

### .cpp 第 21～24 行 · 告诉组件谁在用它，再学会 Hello

```cpp
	// 这个 Actor 既持有技能，也负责施放技能。
	AbilitySystem->InitAbilityActorInfo(this, this);
	const FGameplayAbilitySpecHandle HelloHandle =
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UGA_Hello::StaticClass(), 1));
```

- **第 21 行**　注释说明下面两个 `this` 指向同一个对象。这行本身不会发出任何命令。
- **第 22 行**　`this` 在这个函数里指当前演示 Actor。第一个 `this` 指定谁持有这套能力，叫 Owner。第二个 `this` 指定场景里谁负责施放，叫 Avatar。本例两个角色都由同一个 Actor 担任。这一行只建立关联，还没学会技能。
- **第 23 行**　声明局部变量 `HelloHandle`，类型是 `FGameplayAbilitySpecHandle`，用来存这次授予记录的标识。`const` 表示初始化后不再给这个变量重新赋值。行尾是 `=`，这句话还没有写完。
- **第 24 行**　第 23 行等的值就在这里。先指定技能种类，再描述授予内容，交给 `GiveAbility`，最后把它的返回值存进 `HelloHandle`。末尾的分号才结束这条语句。

#### 把第 23～24 行拆成三小步

下面是**等价的替代写法**，用来帮助阅读。原来两行已经做完相同的事，不用再往源码里追加一遍。

```cpp
// 第一步，选技能种类。拿到的是类信息。
TSubclassOf<UGameplayAbility> HelloClass = UGA_Hello::StaticClass();

// 第二步，说明要学这招，等级为 1。
FGameplayAbilitySpec HelloSpec(HelloClass, 1);

// 第三步，让组件记住它，再把返回的标识保存下来。
const FGameplayAbilitySpecHandle HelloHandle = AbilitySystem->GiveAbility(HelloSpec);
```

这里的 `1` 是**技能等级**，跟按键 1、施放一次都没有关系。

| 三个容易看混的名字 | 你可以用它回答什么问题 |
| --- | --- |
| `UGA_Hello::StaticClass()` | 要学哪一种技能？ |
| `FGameplayAbilitySpec` | 这次准备把什么技能、按什么等级交给组件？ |
| `FGameplayAbilitySpecHandle` | 学会以后，下次拿什么去找这条记录？ |

`HelloHandle` 是函数里的局部变量。`BeginPlay` 返回后，这个局部变量就离开作用域了，ASC 里保存的授予记录仍然存在。以后如果要按键使用同一招，就需要把句柄保存在之后能访问的位置，例如 Actor 的成员变量里。

### .cpp 第 25～29 行 · 检查技能有没有授予成功

```cpp
	if (!HelloHandle.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("[GAS01] GiveAbility failed"));
		return;
	}
```

- **第 25 行**　`HelloHandle.IsValid()` 检查刚得到的标识是否有效。前面有 `!`，所以只有标识无效时才走错误分支。它检查的是这个标识，和“技能是否已执行”是两个问题。
- **第 26 行**　开始授予失败时的处理。
- **第 27 行**　`UE_LOG` 往输出日志写一行。`LogTemp` 是日志分类，`Error` 是错误级别，`TEXT(...)` 里面是消息。`[GAS01]` 是我们自己加的搜索标记，`GiveAbility failed` 意思是授予失败。
- **第 28 行**　授予失败就退出 `BeginPlay`，避免继续使用无效标识。
- **第 29 行**　授予失败分支结束。能继续走到第 31 行，说明刚才拿到了有效标识。

#### 为什么有时候用点，有时候用箭头？

- `HelloHandle.IsValid()` 用点号 `.`，因为 `HelloHandle` 是当前手里的一个值。
- `AbilitySystem->GiveAbility(...)` 用箭头 `->`，因为 `AbilitySystem` 是指向组件的指针包装，先找到它指向的组件，再调用方法。
- `UGA_Hello::StaticClass()` 用 `::`，通过类名访问静态函数。这里不需要先创建一份技能实例。

<a id="jump"></a>

### .cpp 第 31～36 行 · 请求施放，追到技能内部

```cpp
	UE_LOG(LogTemp, Display, TEXT("[GAS01] 1. Granted GA_Hello"));
	if (!AbilitySystem->TryActivateAbility(HelloHandle))
	{
		UE_LOG(LogTemp, Warning, TEXT("[GAS01] Activation rejected"));
	}
}
```

- **第 31 行**　输出第 1 条正常日志。`Display` 表示普通显示信息。看到 `Granted GA_Hello`，只能确认技能已经授予，这时还没执行第 32 行。
- **第 32 行**　先调用 `AbilitySystem->TryActivateAbility(HelloHandle)`。这个调用会真的发起激活请求。等它返回后，`!` 才会把返回值取反，决定要不要进入下面的警告分支。
- **第 33 行**　开始请求未被接受时的处理。
- **第 34 行**　输出 `Activation rejected`，表示激活请求被拒绝。`Warning` 是警告级别。正常施放时看不到这一行。
- **第 35 行**　结束激活失败的分支。
- **第 36 行**　演示 Actor 的 `BeginPlay` 执行完毕。这个示例后面没有循环或计时器，所以不会每帧都重新授予技能。

#### 为什么第 32 行能执行到第 44 行？

把第 32 行到第 35 行换一个写法，就能看出“先调用，再判断”的顺序。下面也是阅读用的替代写法。

```cpp
const bool bStarted = AbilitySystem->TryActivateAbility(HelloHandle);
if (!bStarted)
{
    UE_LOG(LogTemp, Warning, TEXT("[GAS01] Activation rejected"));
}
```

第一个语句运行时，ASC 用句柄找到之前授予的 `UGA_Hello`。GAS 检查能否激活，通过后在引擎内部调用 `CallActivateAbility`，再由它调用可以被子类重写的 `ActivateAbility`。因为这次使用的是 `UGA_Hello`，所以会进入我们在第 44 行写的版本。

```text
第 31 行    输出“已经学会”
第 32 行    调用 TryActivateAbility，等待这次调用返回
    │
    └─ 引擎检查通过
          第 44 行   进入 UGA_Hello::ActivateAbility
          第 50 行   提交检查通过
          第 57 行   写日志
          第 60 行   请求显示绿字（GEngine 有效时）
          第 63 行   结束这次施放
          第 64 行   写结束日志
          第 65 行   返回给引擎
    │
回到第 32 行   本例正常路径返回 true，!true 为 false
第 36 行       跳过警告，BeginPlay 结束
```

这个示例是立即完成的单机技能。以后技能里如果需要等待动画，`TryActivateAbility` 可能早就返回了，技能仍在进行。所以不要把“请求被接受”当成“整招已经完成”。

### .cpp 第 38～42 行 · 构造技能对象，设置两个默认选项

```cpp
UGA_Hello::UGA_Hello()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}
```

- **第 38 行**　`UGA_Hello::UGA_Hello()` 是技能类的构造函数，对应 `.h` 第 17 行。现在讲的是技能对象，不再是演示 Actor。文件排版把它写在 `BeginPlay` 下面，不代表它等 `BeginPlay` 结束才运行。
- **第 39 行**　开始设置技能对象的默认选项。
- **第 40 行**　`InstancingPolicy` 决定技能实例怎么创建和复用。`InstancedPerActor` 在本例下表示这条授予记录有自己的技能实例。这个 Actor 再放同一招时，可以复用这份实例。另一个演示 Actor 会有它自己的一份。
- **第 41 行**　`NetExecutionPolicy` 决定由哪一端执行这招。`ServerOnly` 表示只在服务器端执行技能逻辑。单机游戏本地就承担这个角色，不需要另开服务器。联机时，这句不会自动让每个客户端显示绿字。
- **第 42 行**　技能构造函数结束。到这里设置的是运行方式，真正打印文字的代码还在后面。

**为什么我没有自己写 `new UGA_Hello`？** 本例调用 `GiveAbility` 时，GAS 会按第 40 行的策略为这条记录创建技能实例。UE 还会为类构造默认对象，所以不要靠构造函数的执行次数统计施放次数。想统计成功提交了几次，可以观察第 57 行。

### .cpp 第 44～49 行 · 轮到技能自己执行了

```cpp
void UGA_Hello::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
```

- **第 44 行**　`UGA_Hello::ActivateAbility(` 实现 `.h` 第 20 行声明的函数。这里 `::` 左边换成了技能类。进入这个函数以后，`this` 如果出现，指的是当前技能对象。
- **第 45 行**　第一个实参到这里叫 `Handle`。Actor 那边叫它 `HelloHandle`，函数接收时可以换变量名。在这次调用里，它们标识的是同一条授予记录。
- **第 46 行**　`ActorInfo` 让技能知道自己属于谁、由谁执行。这里直接传给后面的 `CommitAbility` 和 `EndAbility`，无需自己重新查找场景里的 Actor。
- **第 47 行**　`ActivationInfo` 是本次激活的信息。即使同一个角色连续放同一招，代码仍应把这一次收到的信息传给这一次的提交和结束函数。
- **第 48 行**　`TriggerEventData` 可以携带触发技能的事件信息。这个示例没有读取它。保留第四个参数是为了与父类的函数签名一致。右圆括号表示参数列表到此结束。
- **第 49 行**　开始执行技能函数体。头文件中的函数声明以分号结束，这里是函数实现，后面跟着大括号。

回头看 `.h` 第 20～24 行。你会发现参数顺序相同，声明里有 `virtual` 和 `override`，在类外写实现时用 `UGA_Hello::` 标明所属类，两个关键字无需重写。

### .cpp 第 50～55 行 · 先提交，如果失败就取消

```cpp
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		UE_LOG(LogTemp, Warning, TEXT("[GAS01] Commit failed"));
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}
```

- **第 50 行**　先执行 `CommitAbility(Handle, ActorInfo, ActivationInfo)`。它会检查并应用这次施放配置的消耗、冷却等。示例没有配置蓝量消耗和冷却，因此不会凭空扣蓝。前面的 `!` 表示只有提交失败才进入下面的大括号。
- **第 51 行**　开始提交失败的分支。上一课的正常运行路径会跳过这里。
- **第 52 行**　打印 `Commit failed`。这说明已经进入了技能函数，但没有通过这次提交。它与第 34 行的激活请求被拒绝发生在不同阶段。
- **第 53 行**　调用 `EndAbility(..., false, true)`，告诉 GAS 这次施放按取消处理。最后一个 `true` 表示取消，后面会和第 63 行并排比较。
- **第 54 行**　`return;` 让 C++ 立即退出 `ActivateAbility`。如果删掉它，程序会继续向下，提交失败也可能打印成功消息，还会再次调用结束函数。
- **第 55 行**　提交失败分支结束。如果第 50 行返回成功，就直接继续到第 57 行。

**第 53 行已经 End 了，第 54 行为什么还要 return？** 两句分别影响不同的东西。

| 代码 | 它影响谁 | 做了什么 |
| --- | --- | --- |
| `EndAbility(...)` | GAS | 让能力系统处理这次施放的结束、清理和状态变化 |
| `return;` | 当前 C++ 函数 | 立即停止继续执行这个函数下面的语句 |

只写 `return`，可能让 GAS 还认为技能正在运行。只写 `EndAbility`，后续的 C++ 语句仍会继续执行。

### .cpp 第 57～61 行 · 这几行就是我们看到的效果

```cpp
	UE_LOG(LogTemp, Display, TEXT("[GAS01] 2. Hello, GAS!"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 5.f, FColor::Green, TEXT("Hello, GAS!"));
	}
```

- **第 57 行**　向输出日志写入第 2 条消息。它不依赖下面的屏幕调试文字。如果你在日志里看到 `2. Hello, GAS!`，说明流程走过了第 50 行并且提交成功。
- **第 58 行**　`GEngine` 是引擎提供的全局指针。`if (GEngine)` 先确认它不为空，避免对空指针调用屏幕打印方法。
- **第 59 行**　开始只有 `GEngine` 有效才执行的代码块。
- **第 60 行**　通过 `GEngine->` 调用 `AddOnScreenDebugMessage`，请求在游戏视口显示一条绿色文字。四个参数从左到右见下表。
- **第 61 行**　屏幕显示分支结束。即使 `GEngine` 为空，程序也会继续走到第 63 行，把这次施放正常结束。

#### 第 60 行的四个参数各有什么用？

| 参数 | 大白话 | 可以怎么试 |
| --- | --- | --- |
| `INDEX_NONE` | 让引擎新增一条消息，不给它指定用于覆盖旧消息的固定编号 | 第一遍保留 |
| `5.f` | 显示约 5 秒。`f` 表示这是一个 `float` 浮点数 | 改成 `10.f`，看文字停留更久 |
| `FColor::Green` | 使用 UE 提供的绿色 | 改成 `FColor::Yellow` |
| `TEXT("Hello, GAS!")` | 要显示的具体文字 | 改成 `TEXT("我的第一个技能")` |

**`5.f` 不会让下面的代码等 5 秒。** 第 60 行只是把显示请求交给引擎，接下来马上就能运行第 63 行。技能已经结束了，绿字还可以留在屏幕上。

### .cpp 第 63～65 行 · 告诉 GAS 本次正常结束

```cpp
	EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
	UE_LOG(LogTemp, Display, TEXT("[GAS01] 3. Ended GA_Hello"));
}
```

- **第 63 行**　`EndAbility(Handle, ActorInfo, ActivationInfo, false, false)` 结束这一次施放。前面三个参数沿用这次激活传入的信息，最后一个 `false` 表示正常结束。它不会把学会的技能从组件里删除。
- **第 64 行**　第 3 条日志写在 `EndAbility` 调用之后。即使技能在 GAS 中已经结束，当前 C++ 函数仍然可以继续打印这一行。这也解释了第 54 行为什么需要 `return`。
- **第 65 行**　右花括号关闭 `ActivateAbility`。因为它返回 `void`，走到结尾就会自动返回调用方。现在可以沿调用关系回到引擎，再回到第 32 行。

把第 53、63 行放在一起，只看最后两个参数。它们在父类函数里的名字分别是 `bReplicateEndAbility` 和 `bWasCancelled`。

| 调用位置 | 第 4 个参数，是否要求复制结束通知 | 第 5 个参数，这次是否取消 |
| --- | --- | --- |
| 第 53 行，提交失败 | `false`，本例不要求复制 | `true`，取消了 |
| 第 63 行，成功完成 | `false`，本例不要求复制 | `false`，正常结束 |

它们都是布尔值。最右边的 `false` 表示“没有取消”，所以这里传 `false` 正好对应成功路径。

## 三、把 107 行收成一次可以跟踪的过程

上一次用 UE 5.6.1 在隔离工程的空地图里实际运行过这个例子。下面三行来自当时的游戏日志，省略了时间戳和日志分类。

```text
[GAS01] 1. Granted GA_Hello
[GAS01] 2. Hello, GAS!
[GAS01] 3. Ended GA_Hello
```

| 看到的消息 | 对应 .cpp | 你现在可以确定什么 |
| --- | --- | --- |
| `1. Granted GA_Hello` | 第 31 行 | Actor 拿到了有效的授予句柄 |
| `2. Hello, GAS!` | 第 57 行 | 已经进入技能内部并通过提交检查 |
| 视口出现绿色文字 | 第 60 行 | 引擎显示了屏幕消息。上一课无渲染测试只核对了日志 |
| `3. Ended GA_Hello` | 第 64 行 | 正常路径已经调用过 `EndAbility`，程序继续走到了它后面 |

### 第一次练习，只改一处

读到这里就可以先停下。先按 [第 1 课的编译和运行方法](./01_最小Demo_让技能说Hello.md) 跑一遍原版。已经编译过的话，单机播放时打开游戏控制台，输入 `Summon /Script/Nexus.HelloAbilityDemo` 即可临时生成一次。

如果想动手，试着**只替换 `.cpp` 第 60 行**，第 57 行保持原样。下面是练习建议，当前项目仍保留原版。

```cpp
GEngine->AddOnScreenDebugMessage(INDEX_NONE, 10.f, FColor::Yellow, TEXT("我的第一个技能"));
```

重新编译并生成一次演示对象。运行前先猜一下，屏幕和输出日志会分别写什么？

- 屏幕应显示约 10 秒的黄色“我的第一个技能”，因为你改了第 60 行。
- 输出日志仍然打印 `[GAS01] 2. Hello, GAS!`，因为它由第 57 行单独负责。
- 第 3 条日志不需要等 10 秒，因为显示时长不会阻塞技能逻辑。

### 下次打开源码时，只找这六处

**第 10 行有了组件 → 第 22 行关联对象 → 第 24 行学会技能 → 第 32 行请求施放 → 第 57～60 行执行效果 → 第 63 行结束技能。**

能顺着这条路径把代码讲出来，就可以先放下那些长类型名。以后想把打印文字改成别的技能效果，先看 `UGA_Hello::ActivateAbility` 里提交成功后、正常结束前的这一小段。
