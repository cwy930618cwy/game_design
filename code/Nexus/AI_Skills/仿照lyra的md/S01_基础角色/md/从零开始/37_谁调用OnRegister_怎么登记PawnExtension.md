# 第 37 课 · 谁调用 OnRegister？怎么登记 PawnExtension？

[上一课 · 功能名](./36_初始化系统怎么认出扩展组件_GetFeatureName.md) · [为什么名字能固定？](../答疑/36_为什么把PawnExtension写死_角色不同要改名吗.md) · [学习目录](../../../00_学习目录.md)

上一课你写了 `GetFeatureName()`，它会回答 `PawnExtension`。**谁来问它？** UE 注册组件时，自动调用你今天要写的 `OnRegister()`。里面的 `RegisterInitStateFeature()` 会问这个名字，再把它连同角色和组件一起交给管理器。

假设你在关卡里放了两个 `B_Hero_Default`。游戏里两份扩展组件分别完成登记后，管理器能分清它们。

| 哪个角色 | 哪项功能 | 谁负责这项功能 |
| --- | --- | --- |
| 角色 A | `PawnExtension` | A 身上的扩展组件 |
| 角色 B | `PawnExtension` | B 身上的扩展组件 |

## 1. 在 .h 里加一条声明

打开 [LyraPawnExtensionComponent.h 第 58 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L58)。找到已有的 `protected:`，在它下面、`PawnData` 的中文注释上面插入这两行。

```cpp
    // UE 注册组件时自动调用。无入参、无出参、无返回值。
    virtual void OnRegister() override;
```

保留下面的 `UPROPERTY` 和 `PawnData`。如果在 Rider 里看 Markdown 源文件，只抄代码块里的内容，开头和结尾的反引号都留在文档里。

## 2. 在 .cpp 里加一个方法

打开 [LyraPawnExtensionComponent.cpp 第 25 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L25)。找到 `PawnData = nullptr;` 后面的右大括号 `}`，**在大括号外面**空一行，再写下面这段。

```cpp
// UE 注册当前组件时调用。无入参、无出参、无返回值。
void ULyraPawnExtensionComponent::OnRegister()
{
    // 先让父类完成组件注册。无参数，无返回值。
    Super::OnRegister();

    // 把当前角色、功能名和当前组件登记给初始化系统。无参数，无返回值。
    RegisterInitStateFeature();
}
```

**保存这两个文件就完成了。** 不用自己调用 `OnRegister()`，也不用再写一个 `RegisterInitStateFeature()`。后者来自你在 [头文件第 20 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L20) 已经继承的 `IGameFrameworkInitStateInterface`。

## 3. 两行代码各做了什么？

**第一行 `Super::OnRegister()`** 让 UE 完成组件本身的注册。父类实现会把 `bRegistered` 设为 `true`。UE 在调用结束后还会检查这个标记，所以这行要保留。

**第二行 `RegisterInitStateFeature()`** 让组件管理器记下“角色 A 的 `PawnExtension` 由哪个对象负责”。它的括号里什么都没填，为什么还能得到三个值？看角色 A 这一次调用。

```text
UE 注册 A 的扩展组件
  └─ OnRegister()                         今天写的
      ├─ Super::OnRegister()             完成组件自身的注册
      └─ RegisterInitStateFeature()      UE 已经写好
          ├─ GetOwningActor()            → 角色 A
          ├─ GetFeatureName()            → PawnExtension（第 36 课）
          ├─ this                        → A 身上的扩展组件
          └─ RegisterFeatureImplementer(角色 A, 功能名, 组件对象)
```

轮到角色 B 时，`GetOwningActor()` 返回 B，`this` 指向 B 的扩展组件。只有功能名仍然叫 `PawnExtension`。这就是同一段代码能给两个角色分别登记的原因。

## 4. 登记完成，角色就能操作了吗？

还不能。管理器现在知道谁负责这项功能，角色的初始化进度还要继续往前走。

| 代码 | 它在做什么 |
| --- | --- |
| [第 11 课的 RegisterInitState](../../../../学习仿照lyra项目/Source/LyraGame/System/LyraGameInstance.cpp#L26) | 规定四个阶段的先后顺序 |
| 今天的 `RegisterInitStateFeature()` | 登记这个角色身上有哪些对象负责哪些功能 |
| [原版 BeginPlay 里的 TryToChangeInitState](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L64) | 尝试让当前功能进入第一个阶段 `InitState.Spawned` |

<details>
<summary>想亲自跟进源码，按这四处看</summary>

1. **UE 在哪里调用？** [ActorComponent.cpp 第 2374 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/ActorComponent.cpp#L2374) 调用 `OnRegister()`，下一行检查注册标记。父类在 [第 1488 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/ActorComponent.cpp#L1488) 设置这个标记。组件重新注册时也可能再次执行这个方法。
2. **Lyra 在哪里接住？** [原版头文件第 84 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L84) 声明重写，[原版实现第 41～54 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L41) 先调父类，再检查组件属于 Pawn 且同一个 Pawn 上只有一个扩展组件，最后登记功能。本课采用 [S01 的两行实现](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L23)，省去这两项诊断检查。
3. **谁取到三个值？** [UE 初始化接口第 172～183 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L172) 取得组件、所属角色、组件管理器和功能名。只有找到了所属角色和管理器才会执行登记。[GetOwningActor 第 19～22 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L19) 对组件调用 `GetOwner()`。
4. **谁保存结果？** [组件管理器第 817～844 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L817) 先找到角色的记录，再匹配功能名，把负责的组件记在 `Implementer` 里。之后[原版英雄组件第 134 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L134) 就可以按角色和功能名查询初始化进度。

</details>

下一步看原版 `BeginPlay()`，把这次登记的 `PawnExtension` 和你以前写过的第一个状态 `InitState.Spawned` 连起来。

[下一课 · BeginPlay 怎么让扩展组件进入 Spawned？](38_BeginPlay怎么让扩展组件进入Spawned.md)
