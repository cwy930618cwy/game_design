# 第 36 课答疑 · 为什么把 "PawnExtension" 写死？换个角色要改名吗？

**换角色不用改名。** `"PawnExtension"` 这串字确实由 Lyra 的程序员写在代码里。它只回答“查哪项功能”。**查谁**由传进来的 `Pawn` 决定，**进度到哪了**由组件管理器记录。

## 1. 先看它为什么要有名字

假设同一个角色身上有两个组件。现在只告诉你“角色 A 初始化到哪了”，你还需要知道问的是哪个组件。

| 角色 | 查哪项功能 | 假设当前进度 |
| --- | --- | --- |
| A | `PawnExtension`（角色扩展） | 已完成数据初始化 |
| A | `Hero`（英雄） | 正在等角色扩展准备好 |
| B | `PawnExtension`（角色扩展） | 刚生成 |

- 比较第 1、2 行，**同一个角色，功能名不同**，可以分别记录进度。
- 比较第 1、3 行，**同一个功能名，角色不同**，进度也可以不同。

所以即使放了 100 个角色，也不用起 `PawnExtension1` 到 `PawnExtension100` 这些名字。UE 会[先找到这个角色的记录，再在里面找功能名](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L825)。

## 2. 到底是哪一行把它写死的？

打开[你写的 LyraPawnExtensionComponent.cpp 第 7 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L7)。

```cpp
// 角色扩展组件在这里给自己的功能取名，整个类共用这个名字。
const FName ULyraPawnExtensionComponent::NAME_ActorFeatureName("PawnExtension");
```

把这行从右往左读。

| 这一段 | 意思 |
| --- | --- |
| `"PawnExtension"` | 程序员选定的名字。固定的值就写在这里。 |
| `NAME_ActorFeatureName` | 给这个值起的 C++ 变量名，其他代码可以直接引用它。 |
| `ULyraPawnExtensionComponent::` | 说明这个变量属于角色扩展组件类。 |

再看[你头文件里的声明](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L31)。`static` 表示这个类的所有实例共用一份变量，`const` 表示初始化后不能再给它赋别的值。`FName` 是保存名字的类型。**真正选定具体名字的是 `.cpp` 里的字符串。**

[你写的 GetFeatureName()](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L34) 只负责把这个值返回给 UE。另一个类也能用同样的变量名，返回自己的值。原版 Lyra 就是这样写的。

```text
ULyraPawnExtensionComponent::NAME_ActorFeatureName  →  PawnExtension
ULyraHeroComponent::NAME_ActorFeatureName           →  Hero
```

对照 [LyraPawnExtensionComponent.cpp 第 20 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L20) 和 [LyraHeroComponent.cpp 第 38 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L38)，看 `::` 左边的类名和最右边的字符串。

## 3. 为什么不让每个蓝图自己填？

因为**登记的人和查找的人得用同一个名字**。看原版英雄组件是怎么找角色扩展的。

```text
扩展组件登记时
    UE 调用 GetFeatureName()                → 得到 PawnExtension
    管理器记下                              → 角色 A / PawnExtension

英雄组件查询时
    传入 Pawn                              → 角色 A
    引用扩展组件类的 NAME_ActorFeatureName  → PawnExtension
    要求的进度                              → 至少到 DataInitialized
```

假设让角色 A 的蓝图把登记名随意改成 `PawnExtension_A`，英雄组件仍按 `PawnExtension` 查询。即使角色 A 的扩展组件已经准备好，英雄组件也查不到那条记录。

这就是集中定义一次的好处。原版里的[登记](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L177)、[查询](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L134)和[监听状态变化](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L211)都能用同一个名字。以后多个角色复用这套代码，各自只需选择合适的角色数据。

## 4. 你自己写时，换角色该改哪儿？

| 想做什么 | 改哪里 |
| --- | --- |
| 让两个角色使用不同的角色数据 | 在 Nexus 的 S01 蓝图里选中 `PawnExtensionComponent`，改 **Pawn Data**。 |
| 只想换其中一个角色的输入配置 | 给它单独一份角色数据，在这份数据的 **Input Config** 里选另一份配置。 |
| 再放一个同类角色 | 保留 `"PawnExtension"`。组件管理器会按角色分开记录。 |

最后留意 [第 33 课的 `"PawnExtensionComponent"`](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L82)。那个更长的名字用于创建组件对象。今天的 `"PawnExtension"` 用于查询初始化进度，两处可以保留原版写法。

[回到第 36 课](../从零开始/36_初始化系统怎么认出扩展组件_GetFeatureName.md) · [学习目录](../../../00_学习目录.md)
