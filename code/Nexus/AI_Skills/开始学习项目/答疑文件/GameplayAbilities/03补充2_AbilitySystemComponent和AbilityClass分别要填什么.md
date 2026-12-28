# AbilitySystemComponent 和 AbilityClass 分别要填什么？

**如果你现在只在做 `NexusCharacterBase` 这个角色，什么都不用填。** 角色的构造函数已经创建了技能组件。你贴的第二段 `AbilityClass` 写在踏板类里，只有配置踏板时才需要选它。

| 变量 | 它保存什么 | 谁给它赋值 |
| --- | --- | --- |
| `AbilitySystemComponent` | 这个角色身上实际存在的技能组件 | 角色的 C++ 构造函数自动创建并赋值 |
| `AbilityClass` | 要授予哪一种技能 | 你在踏板的详情面板里选择，学过的 `GA_Hello` 就是一个可选项 |

## 1. 角色里的 AbilitySystemComponent，值从哪来？

打开 [NexusCharacterBase.h 第 21～22 行](../../../../Source/Nexus/GameplayAbilitySystem/Characters/NexusCharacterBase.h)。

```cpp
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
class UAbilitySystemComponent* AbilitySystemComponent;
```

这是一条**成员变量声明**。它没有函数参数。把最后一行从左往右拆开看。

| 代码 | 含义 |
| --- | --- |
| `class` | 告诉编译器后面的名字是类名。你的头文件已经包含了 `AbilitySystemComponent.h`，这里的 `class` 也可以省略。 |
| `UAbilitySystemComponent*` | 变量类型。星号表示它保存一个指向技能组件的指针。 |
| `AbilitySystemComponent` | 变量名。以后通过这个名字访问角色身上的组件。 |

真正赋值的地方在 [NexusCharacterBase.cpp 第 16 行](../../../../Source/Nexus/GameplayAbilitySystem/Characters/NexusCharacterBase.cpp)。

```cpp
AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(
    TEXT("AbilitySystemComponent")
);
```

- 尖括号里的 `UAbilitySystemComponent` 决定创建哪种组件。
- 括号里的 `TEXT("AbilitySystemComponent")` 给这个组件取一个内部名字。这里不用填技能名。
- 等号左边的 `AbilitySystemComponent` 接住新组件的指针。

所以你打开继承自 `NexusCharacterBase` 的角色蓝图，在左侧「组件」列表看到继承来的技能组件就可以了。**不用再加一份，也不用给它选 `GA_Hello`。**

## 2. 踏板里的 AbilityClass，为什么要自己选？

打开 [DemoAbilityTrigger.h 第 28～29 行](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/DemoAbilityTrigger.h)。

```cpp
UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Demo")
TSubclassOf<UGameplayAbility> AbilityClass;
```

踏板需要知道这次要让目标施放哪一招。`TSubclassOf<UGameplayAbility>` 表示这个变量保存的是**技能类**，并把可选范围限制在 `UGameplayAbility` 及其子类中。

如果你想让玩家踩上踏板后显示 Hello，就这样填。

1. 在关卡的「世界大纲」里单击**踏板**。
2. 在右侧「详情 → Ability Demo」里，用 **Target Actor** 的吸管选中关卡里的玩家角色。
3. 点击 **Ability Class** 的下拉箭头，搜索 `Hello`，选择 **GA_Hello**。

这里选的是技能类 `GA_Hello`。玩家角色已经在上面一栏选过了。如果 `Ability Class` 留在 `None`，当前踏板代码会直接返回，不会发起施放。

## 3. 两个都写了 BlueprintReadOnly，为什么一个能选、一个不能选？

| 标记 | 它控制什么 |
| --- | --- |
| `VisibleAnywhere` | 详情面板能看到这个属性，但不能直接替换它保存的组件引用。组件自身可编辑的设置仍可调整。 |
| `EditAnywhere` | 允许在蓝图类默认值或关卡实例的详情面板里设置这个属性。 |
| `BlueprintReadOnly` | 蓝图事件图里可以读取这个变量，但不能直接用 Set 节点给它重新赋值。 |
| `Category` | 指定属性在编辑器中的分组名称。 |

所以 `EditAnywhere` 和 `BlueprintReadOnly` 可以同时出现。前者允许你在**详情面板**选技能，后者限制你在**蓝图事件图**里改变量。

## 4. 最后看它们在哪一行碰到一起

下面是 [DemoAbilityTrigger.cpp](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/DemoAbilityTrigger.cpp) 中，目标还没有这招技能时的核心流程。

```cpp
// 从玩家角色拿到第一段里创建的组件。
UAbilitySystemComponent* ASC = Target->GetAbilitySystemComponent();

// 用第二段里选中的技能类，创建一条技能记录。
const FGameplayAbilitySpec NewSpec(AbilityClass, AbilityLevel, INDEX_NONE, this);

// 把这条技能记录交给玩家的组件。
const FGameplayAbilitySpecHandle Handle = ASC->GiveAbility(NewSpec);
```

读最后一行就能把两者分开。**`ASC` 是谁来管理这招，`AbilityClass` 决定这招是什么。**
