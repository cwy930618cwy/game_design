# 为什么要 AddTag？能不能直接读取系统里的标签

> 记录时间：2026-12-22
> 你的疑问："为什么要 AddTag？有没有什么方法读取现在的标签？"

## 一、先分清两个东西

这是你一直绕晕的根源——**系统标签表**和**容器**是两回事：

| | 系统标签表 | 容器（FGameplayTagContainer） |
| --- | --- | --- |
| 是什么 | 引擎维护的一本"字典"，登记了所有合法的标签名 | 某个对象身上的"标签背包" |
| 内容 | 所有定义过的标签：State.Alive、State.Dead、Ability.Fire… | 只有这个对象拥有的标签 |
| 谁建的 | 注册宏 / ini 自动建 | 你 `FGameplayTagContainer MyTags;` 手动建 |
| 会不会自动有标签 | 有（注册进去的都在） | **空**（刚建是空的） |

类比：

- 系统标签表 = 字典，收录了"活着""死亡""着火"这些词
- 容器 = 你手里的一张便利贴，刚开始是空白的

**字典里有"活着"这个词，不代表你的便利贴上就写着"活着"。** 你得自己写上去——这就是 `AddTag`。

## 二、为什么刚建的容器是空的

```cpp
FGameplayTagContainer MyTags;   // 新建容器，空的
```

这行只是造了个空背包。引擎**不会**把所有系统标签自动塞进去——那样每个容器都装着全项目几百个标签，就没意义了。

容器的用途是"标记某个对象的状态"：

- 角色 A 的容器里放 `State.Alive` → 表示 A 活着
- 角色 B 的容器里放 `State.Dead` → 表示 B 死了

如果两个容器都自动装满所有标签，就分不清谁活谁死了。

## 三、AddTag 到底在干嘛

```cpp
MyTags.AddTag(NexusGameplayTags::State_Alive);
```

意思：**把 `State.Alive` 这个标签放进 `MyTags` 这个背包**。

放进去之后，`MyTags.HasTag(State_Alive)` 才会返回"有"。这就是你 demo 里做的事——演示"放进去 → 能查到"。

## 四、你问的"读取系统标签"——可以，这是另一种操作

引擎提供了读取系统标签表的 API：

```cpp
#include "GameplayTagsManager.h"

// 读取系统里所有已注册的标签
FGameplayTagContainer AllTags;
UGameplayTagsManager::Get().RequestAllGameplayTags(AllTags, true);

// 打印出来看看
for (const FGameplayTag& Tag : AllTags)
{
    UE_LOG(LogTemp, Warning, TEXT("系统标签：%s"), *Tag.ToString());
}
```

这会打印出系统里所有标签（包括你注册的 `State.Alive`）。

**但注意**：这只是"看字典里有哪些词"，**不会**让 `MyTags` 这个背包里出现任何东西。

## 五、三种"读标签"的意思

你说"读取现在的标签"，可能有三种意思，对应不同操作：

| 你想读什么 | 用什么 | 结果 |
| --- | --- | --- |
| 系统里注册了哪些标签 | `RequestAllGameplayTags` | 所有标签的列表 |
| 某个容器里有什么标签 | `GetGameplayTagArray()` | 这个背包里的标签 |
| 某个容器有没有某标签 | `HasTag(某标签)` | true / false |

你的 demo 用的是第三种：`MyTags.HasTag(State_Alive)`——查背包里有没有这个标签。

## 六、改代码：让你看到系统标签

如果你想直观看到"系统里确实有 State.Alive"，可以把 Tester 改成：

```cpp
#include "GameplayTagsAutoTester.h"
#include "NexusGameplayTags.h"
#include "GameplayTagsManager.h"

void UGameplayTagsAutoTester::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    // 读取系统里所有注册的标签
    FGameplayTagContainer AllTags;
    UGameplayTagsManager::Get().RequestAllGameplayTags(AllTags, true);

    // 打印出来
    for (const FGameplayTag& Tag : AllTags)
    {
        UE_LOG(LogTemp, Warning, TEXT("系统标签：%s"), *Tag.ToString());
    }
}
```

运行后 Output Log 会列出所有系统标签，`State.Alive` 就在里面（因为注册宏生效了）。

这就是"从系统读"，不用 AddTag。

## 七、一句话总结

- 系统标签表是字典，容器是背包，两者不是一回事
- 新建容器是空的，引擎不会自动塞标签进去
- `AddTag` = 往背包里放一个标签，放进去 `HasTag` 才能查到
- 想看系统有哪些标签 → `RequestAllGameplayTags`（不用 AddTag）
- 想让某个对象"拥有"某状态 → 才用 AddTag

---

*本文件记录的是 2026-12-22 的概念答疑。*
