# AbilitySystemComponent 这一行到底填什么？

**如果你现在开着角色蓝图，什么都不用填。** 你的 C++ 已经给角色创建了技能组件。看到左侧「组件」列表里有继承来的 `AbilitySystemComponent` 就可以了。

**如果你问的是 C++ 里这个变量要接收什么，答案是一个指向技能组件的指针。** 这个指针由 UE 创建组件时返回。你已经在 [NexusCharacterBase.cpp 第 16 行](../../../../Source/Nexus/GameplayAbilitySystem/Characters/NexusCharacterBase.cpp) 写好了。

## 只看这道填空题

在 [NexusCharacterBase.h 第 22 行](../../../../Source/Nexus/GameplayAbilitySystem/Characters/NexusCharacterBase.h)，你声明了一个变量。

```cpp
class UAbilitySystemComponent* AbilitySystemComponent;
```

到了角色的构造函数里，等号右边填什么？

```cpp
AbilitySystemComponent = ________________________________________;
```

**填下面这一整句右边的内容。** 这是你原来的代码，不用再写一次。

```cpp
AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
```

这行里有三个名字长得很像。从右边开始看。

| 位置 | 具体填什么 | 意思 |
| --- | --- | --- |
| 圆括号里的参数 | `TEXT("AbilitySystemComponent")` | 给新组件起的名字。直接沿用这个名字就行。 |
| 尖括号里的类型 | `UAbilitySystemComponent` | 告诉 UE 要创建一个技能组件。 |
| 等号左边的变量 | `AbilitySystemComponent` | 保存 UE 返回的组件指针，以后通过它找到该组件。 |

## 为什么后面又要传两个 this？

你在同一个文件的第 69 行还写了这一句。

```cpp
AbilitySystemComponent->InitAbilityActorInfo(this, this);
```

这时组件已经创建好了。括号里的两个值是传给 `InitAbilityActorInfo` 的。

| 位置 | 组件想知道什么 | 你的角色填什么 |
| --- | --- | --- |
| 第一个参数 | 谁拥有技能？ | `this`，当前角色自己 |
| 第二个参数 | 谁在场景里施放技能？ | `this`，还是当前角色自己 |

所以你的角色只要保留现有写法就行。**创建组件时传名字，初始化组件时传两个角色指针。两处都不用填技能名。**
