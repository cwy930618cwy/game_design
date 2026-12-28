# AbilitySystemInterface 到底是干嘛的？和 GameplayAbilities 有什么区别？

**`GameplayAbilities` 是 UE 的技能系统模块。它里面的 `IAbilitySystemInterface` 接口约定了外部代码如何向一个对象取得它使用的技能组件。**

## 为什么上次写 Hello 没有这个接口，也能放技能？

看你之前的 [HelloAbilityDemo.cpp](../../../../Source/Nexus/demo/GameplayAbilitiesDemo/HelloAbilityDemo.cpp)。那个 Actor 自己创建了组件，保存在成员变量 `AbilitySystem` 里。它可以直接通过这个变量请求激活技能。

```cpp
AbilitySystem->TryActivateAbility(HelloHandle);
```

这里没有用到接口。**你已经拿到了组件，就可以直接调用它。**

## 那什么时候才需要这个接口？

现在换个位置。你在写血条，手里只有“当前选中的角色”。你要从这个角色的技能组件里读取生命值。

假设怪物和玩家角色把组件放在了不同的地方。

| 你问谁 | 它的技能组件放在哪 | 它如何回答 `GetAbilitySystemComponent()` |
| --- | --- | --- |
| 怪物 | 怪物自己身上 | 返回自己保存的组件 |
| 玩家角色 | 玩家的 `PlayerState` 上 | 从自己的 `PlayerState` 取出组件再返回 |

如果两个角色都实现了这个接口，血条就可以用同一句话问它们。**组件放在哪里，由角色自己回答。** 血条不需要为怪物和玩家分别写一套查找逻辑。

## 把“问”和“答”放在一起看

**问的人是外部代码。** 假设 `Target` 已经是指向目标角色的有效接口指针。

```cpp
// 外部代码问目标角色用的是哪个技能组件。
UAbilitySystemComponent* ASC = Target->GetAbilitySystemComponent();
```

**回答的人是角色。** 下面是 [接口 Demo](../../../../Source/Nexus/demo/AbilitySystemInterfaceDemo/AbilitySystemInterfaceDemo.cpp) 里角色自己写的函数。

```cpp
UAbilitySystemComponent* AAbilitySystemInterfaceDemo::GetAbilitySystemComponent() const
{
    return AbilitySystem.Get();  // “我用的是构造函数里创建的这一份。”
}
```

把两段连起来读。上面的 `Target->GetAbilitySystemComponent()` 会进入下面的函数。下面 `return` 出来的组件指针，正好赋给了上面的 `ASC`。**两边拿到的是同一个组件，没有创建第二份。**

## 名字太像，怎么区分？

| 名字 | 它是什么 | 对应你学过的哪一行 |
| --- | --- | --- |
| `GameplayAbilities` | 整个技能系统模块，下面三项都在里面 | `Nexus.Build.cs` 里的模块名 |
| `IAbilitySystemInterface` | 角色实现的接口，约定如何取得组件 | `Target->GetAbilitySystemComponent()` |
| `UAbilitySystemComponent`，简称 ASC | 保存技能记录、接收施放请求的组件 | `ASC->TryActivateAbility(HelloHandle)` |
| `UGameplayAbility` | 单个技能的基类，`UGA_Hello` 继承它 | `UGA_Hello::ActivateAbility(...)` |

回到你的 `NexusCharacterBase.h`，`#include "AbilitySystemInterface.h"` 只是让编译器认识这个接口。角色还要在继承列表中写 `public IAbilitySystemInterface`，并实现 `GetAbilitySystemComponent()`，才能回答外部代码的查询。

**记住这条顺序就够了。** 找组件时问角色，想放技能时找组件，技能具体做什么写在技能类里。
