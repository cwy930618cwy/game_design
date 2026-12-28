# AbilitySystemInterface · 角色如何返回技能组件

UE 5.6.1 · C++ · 模块 `GameplayAbilities`　|　[角色练习](../../../Source/Nexus/GameplayAbilitySystem/Characters/NexusCharacterBase.h) · [Demo 头文件](../../../Source/Nexus/demo/AbilitySystemInterfaceDemo/AbilitySystemInterfaceDemo.h) · [Demo 实现](../../../Source/Nexus/demo/AbilitySystemInterfaceDemo/AbilitySystemInterfaceDemo.cpp)

**这个接口只有一个核心问题，给定一个角色，怎么拿到它正在使用的技能组件（ASC）？** 在 [Hello 示例](../../../Source/Nexus/demo/GameplayAbilitiesDemo/HelloAbilityDemo.h) 里，`AbilitySystem` 是私有成员。角色自己能读它，外部代码看不到它。角色实现 `IAbilitySystemInterface` 后，外部代码就能通过统一的函数 `GetAbilitySystemComponent()` 取得组件，不必知道角色内部的变量叫什么。

## 1. 为什么多了这一行 include？

```cpp
#include "GameFramework/Character.h"      // ACharacter 的定义
#include "AbilitySystemInterface.h"       // IAbilitySystemInterface 的定义
#include "NexusCharacterBase.generated.h" // 本头文件最后一条 include
```

`#include` 让编译器知道接口里声明了什么。它不会创建组件，也不会自动替你的角色实现接口。

你的 `NexusCharacterBase.h` 里写了 `public ACharacter : IAbilitySystemInterface`。C++ 的继承列表只用一个冒号，后续各项用逗号隔开。完整类声明应写成下面这样。

```cpp
class NEXUS_API ANexusCharacterBase : public ACharacter, public IAbilitySystemInterface
```

| 名字 | 它在这段代码中的含义 |
| --- | --- |
| `ACharacter` | 角色父类，提供角色原有的移动、碰撞等能力。 |
| `UAbilitySystemInterface` | 同一头文件中的 UE 反射类型，供引擎识别这个接口。角色继承列表里写下面的 `I` 版本。 |
| `IAbilitySystemInterface` | C++ 接口，规定角色必须提供哪个函数。 |
| `UAbilitySystemComponent` | 真正保存技能记录、管理技能的组件。它是函数要返回的对象类型。 |

## 2. 接口让你实现哪个函数？

`AbilitySystemInterface.h` 里的原始声明只有这一行需要先记住。

```cpp
virtual UAbilitySystemComponent* GetAbilitySystemComponent() const = 0;
```

| 声明部分 | 含义 |
| --- | --- |
| `virtual` | 通过接口调用时，执行实际角色类提供的实现。 |
| `UAbilitySystemComponent*` | **返回值**。指向角色当前使用的 ASC。接口本身不保证非空，具体由实现决定。 |
| `GetAbilitySystemComponent()` | **入参**。括号为空，不用传角色。调用这个函数的对象就是被查询的角色。 |
| `const` | 函数不能通过 `this` 改写普通成员。返回类型仍是可操作的组件指针。 |
| `= 0` | 纯虚函数。接口规定签名，具体角色必须给出实现。这里的 0 不代表返回空指针。 |
| `override` | 写在角色类的声明中，让编译器检查是否正确重写了接口函数。末尾的 `const` 也要匹配。 |

## 3. 对照你的 NexusCharacterBase，组件到底从哪来？

下面按**角色自己持有 ASC** 的写法说明。保留现有的构造函数、`BeginPlay`、`Tick` 和输入函数。独立 Demo 使用相同结构，类名为 `AAbilitySystemInterfaceDemo`。

### NexusCharacterBase.h · 在类里声明函数和成员

```cpp
public:
    // 任何持有接口的代码都能调用这个函数。
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

private:
    // 角色保存实际组件。变量名是自己取的，接口没有规定它必须叫 AbilitySystem。
    UPROPERTY(VisibleAnywhere, Category = "GAS")
    TObjectPtr<UAbilitySystemComponent> AbilitySystem;
```

### NexusCharacterBase.cpp · 创建一次，按需返回

在文件顶部引入 `#include "AbilitySystemComponent.h"`。把创建组件这一行放进**已有构造函数**，再把取组件的函数定义放在构造函数外面。

```cpp
ANexusCharacterBase::ANexusCharacterBase()
{
    PrimaryActorTick.bCanEverTick = true;
    AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
}

UAbilitySystemComponent* ANexusCharacterBase::GetAbilitySystemComponent() const
{
    return AbilitySystem.Get();
}
```

`CreateDefaultSubobject` 创建组件。`AbilitySystem` 保存它。`.Get()` 取出里面的 `UAbilitySystemComponent*`。调用十次这个函数，拿到的仍然是同一份组件。

如果以后把 ASC 放在 `PlayerState` 上，角色的接口实现可以改成返回 `PlayerState` 持有的组件。外部代码依然调用同一个函数。

## 4. 最简单的使用例子 · 谁调用了这个函数？

下面是独立 Demo 的 `BeginPlay()` 主体。这里故意把变量声明成接口指针，这样就能看到外部代码仅凭接口如何取得组件。

```cpp
// ① Provider 和 this 指向同一个角色。没有创建新角色或新组件。
const IAbilitySystemInterface* Provider = this;

// ② 调用角色自己写的 GetAbilitySystemComponent()，返回 AbilitySystem.Get()。
UAbilitySystemComponent* ASC = Provider->GetAbilitySystemComponent();

// ③ 拿到组件后，调用的就是上一课学过的 ASC 函数。
ASC->InitAbilityActorInfo(this, this);
```

**谁触发第 ② 步？** 本例中就是 `BeginPlay()` 里的那行调用。仅仅写上 `override` 不会自动执行这个函数。

外部代码若只拿到一个 `AActor*`，引擎也提供了查询入口。`UAbilitySystemGlobals::GetAbilitySystemComponentFromActor` 会先检查该 Actor 是否实现接口。实现了就调用角色的 `GetAbilitySystemComponent()`，直接返回它给出的结果。只有未实现接口且允许按组件查找时，才会再去 Actor 身上寻找 ASC。

**区分这三个动作**　构造函数创建组件，接口函数返回组件，`InitAbilityActorInfo` 把持有者和施放者的信息交给组件。
