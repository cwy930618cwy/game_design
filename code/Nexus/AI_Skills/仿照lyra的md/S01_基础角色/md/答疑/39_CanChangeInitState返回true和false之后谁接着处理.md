# 第 39 课答疑 · CanChangeInitState 返回 true 或 false 后，谁接着处理？

[回到第 39 课](../从零开始/39_谁决定能不能进入Spawned_CanChangeInitState.md) · [学习目录](../../../00_学习目录.md)

你在 [自己写的第 69 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L69) 写了 `return Pawn != nullptr;`。假设找到了角色 A，这一句就相当于 `return true;`。

**这个 `true` 回到 UE 的 [GameFrameworkInitStateInterface.cpp 第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84)，直接填进 `if` 的括号里。** 看清前面的 `!`，就知道接下来执行哪一行了。

```text
你的 BeginPlay() 第 50 行
    │ 调用 TryToChangeInitState(Spawned)
    ▼
UE 第 84 行   if ( ! CanChangeInitState(...) )
    │                 │                 ▲
    │                 └─ 去问你的组件 ──┘ 返回 true
    ▼
代入结果      if ( ! true )   →   if (false)
    │
    └─ 跳过大括号里的 return false，继续执行第 95 行
```

## 1. 第一次，谁调用了我写的方法？

打开 [你的 BeginPlay 第 50～53 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L50)，原版 Lyra 在 [第 64～65 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L64) 写了同样两句。

```cpp
// 第一句，请 UE 尝试把这个角色的 PawnExtension 切换到 Spawned。
ensure(TryToChangeInitState(LyraGameplayTags::InitState_Spawned));

// 第二句，第一句执行完后，再检查接下来的阶段。
CheckDefaultInitialization();
```

先看第一句里面的 `TryToChangeInitState`。这个方法由 UE 写好，你的组件继承了它。下面截取 [UE 第 76～98 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L76) 的关键代码，省略了日志和重复状态检查。

```cpp
// 第 76 行，问管理器，角色 A 的 PawnExtension 目前在哪个阶段？
FGameplayTag CurrentState = Manager->GetInitStateForFeature(MyActor, MyFeatureName);

// 第 84 行，调用你写的判断。感叹号表示“不允许才进入大括号”。
if (!CanChangeInitState(Manager, CurrentState, DesiredState))
{
    // 第 88 行，退出的是 TryToChangeInitState。
    return false;
}

// 第 95 行，允许切换，先让当前组件执行这个阶段需要做的事。
HandleChangeInitState(Manager, CurrentState, DesiredState);

// 第 98 行，请管理器记录新阶段，并把处理结果返回给调用者。
return ensure(Manager->ChangeFeatureInitState(MyActor, MyFeatureName, ThisObject, DesiredState));
```

**UE 怎么知道该问你的组件？** [UE 接口第 47 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L47) 把 `CanChangeInitState` 声明为 `virtual`，你在 [头文件第 41～47 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L41) 写了 `override`。这次是角色 A 的 `ULyraPawnExtensionComponent` 在执行 `TryToChangeInitState`，所以第 84 行会调用这个组件重写的版本。

| 第 84 行传给你的参数 | 这次的值从哪来 |
| --- | --- |
| `Manager` | [UE 第 68 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L68) 根据角色 A 找到的组件管理器。 |
| `CurrentState` | 第 76 行查到的当前阶段。第一次还没有记录，标签为空。 |
| `DesiredState` | 你在 `BeginPlay` 里传入的 `InitState_Spawned`。 |

## 2. 两个 return 分别回到哪里？

| 你的 `CanChangeInitState` 返回 | UE 第 84 行代入后 | 接下来执行什么 |
| --- | --- | --- |
| `true`，允许 | `if (!true)` 等于 `if (false)` | 跳过第 88 行，执行第 95、98 行，请管理器改状态。 |
| `false`，拒绝 | `if (!false)` 等于 `if (true)` | 执行第 88 行，`TryToChangeInitState` 也返回 `false`。这次不改状态。 |

**第一层返回**把“允不允许”交给第 84 行的 `if`。**第二层返回**把“这次切换成没成”交给 `BeginPlay` 里的 `ensure(...)`。成功路径上，第二层的结果来自管理器。

假如第一步被拒绝，`ensure(false)` 在开发环境中可能报告问题。它不会替 `BeginPlay` 执行 `return`。继续运行时仍会走到下一句 `CheckDefaultInitialization()`。原版的后续流程从 `Spawned` 起步，当前阶段还为空时，也就接不上这条流程。

### 那么，谁真正把状态改成了 Spawned？

[原版 PawnExtension 的 HandleChangeInitState 第 272～278 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L272) 对 `Spawned` 没有额外操作。继续跟进第 98 行，打开 [GameFrameworkComponentManager.cpp 第 809～814 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809)。

```cpp
// 第 809 行，真正赋值。角色 A 的 PawnExtension 现在记为 Spawned。
FoundState->CurrentState = FeatureState;

// 第 810 行，记下实现这个功能的组件对象。
FoundState->Implementer = Implementer;

// 第 812 行，把这次变化交给通知流程，供已监听的组件处理。
ProcessFeatureStateChange(Actor, FoundState);

// 第 814 行，告诉 TryToChangeInitState，这次记录成功了。
return true;
```

这里改的是**角色 A 的 `PawnExtension` 这条记录**。角色 A 的 `Hero` 组件有自己的进度，场上的角色 B 也有自己的进度。

## 3. 同一个角色，为什么刚返回 true，接着又返回 false？

**你手写的第 39 课目前只写到了第一次判断。** [你的第 53 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L53) 已经调用了 `CheckDefaultInitialization()`，目前用的是 [UE 接口第 59 行的空实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L59)。下面跟着原版 Lyra 看后续流程。

假设客户端上已经有角色 A，角色配置 `PawnData` 还没同步过来。原版 `BeginPlay` 的两句代码会问两个不同的问题。

```text
第一句  TryToChangeInitState(Spawned)
        问的是「还没有阶段 → Spawned，能走吗？」
        有 Pawn → Lyra 第 234 行返回 true
        UE 第 84 行判断通过 → 管理器记为 Spawned

第二句  CheckDefaultInitialization()
        └─ ContinueInitStateChain(StateChain)
           问的是「Spawned → DataAvailable，能走吗？」
           缺 PawnData → Lyra 第 242 行返回 false
           UE 第 122 行跳过切换 → 管理器里仍是 Spawned
```

对照 [原版 Lyra 第 228～257 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L228)，第一次检查角色是否存在，第二次才检查角色配置。两次调用的是同一个方法，传进去的阶段已经变了。

第二个判断藏在 [原版 Lyra 第 221 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L221) 调用的 [UE ContinueInitStateChain 第 119～146 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L119)。这次 `if` **前面没有感叹号**。

```cpp
// 第 122 行，允许时才进入大括号。缺少 PawnData 时，这里相当于 if (false)。
if (CanChangeInitState(Manager, CurrentState, DesiredState))
{
    // 第 128 行，执行当前组件的切换逻辑。
    HandleChangeInitState(Manager, CurrentState, DesiredState);

    // 第 131 行，通知管理器记录新阶段。
    ensure(Manager->ChangeFeatureInitState(MyActor, MyFeatureName, ThisObject, DesiredState));

    // 第 134 行，重新读取进度，看看还能不能再走一步。
    CurrentState = Manager->GetInitStateForFeature(MyActor, MyFeatureName);
}
```

上面省略了日志和外层循环。返回 `false` 时，这三句都跳过。循环还会往后看，但[第 119 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L119)要求当前阶段和这一步的起点一致。角色还在 `Spawned`，自然不能直接从 `DataAvailable` 出发。

因此第 146 行返回的是**最后到达的阶段 `Spawned`**。Lyra 第 221 行没有接这个返回值，进度已经保存在管理器里。

## 4. 卡在 Spawned，谁来再问一次？

还是角色 A。等客户端收到 `PawnData`，原版 [LyraPawnExtensionComponent.cpp 第 100～103 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L100) 会执行下面的方法。

```cpp
// 客户端收到同步过来的角色配置后，重新检查初始化进度。
void ULyraPawnExtensionComponent::OnRep_PawnData()
{
    // 从管理器记录的当前阶段继续尝试。
    CheckDefaultInitialization();
}
```

这次从 `Spawned` 再问能不能进 `DataAvailable`。有了 `PawnData`，还要过[原版第 245～257 行的控制器检查](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L245)。有权威或由本机控制的角色还需要有控制器。条件满足后，第 122 行才会进入大括号，记录新阶段。

**`return false;` 只结束这一次判断。** 这里能再试，是因为收到数据时 `OnRep_PawnData()` 又主动调用了一次检查。服务端设置数据时也会在 [SetPawnData 第 97 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L97) 主动检查。

## 5. 记录这些阶段，游戏里到底有什么用？

拿原版 Lyra 的移动输入举例。假设同一个角色上的 `Hero` 组件已经在监听 `PawnExtension`，并且正在等它完成数据初始化。

```text
PawnExtension 到达 DataInitialized
    ↓ 管理器发出状态变化通知
Hero 的 OnActorInitStateChanged() 收到通知
    ↓ 调用 Hero 自己的 CheckDefaultInitialization()
Hero 的 CanChangeInitState() 检查玩家状态和 PawnExtension 的进度
    ↓ 允许 Hero 从 DataAvailable 进入 DataInitialized
Hero 的 HandleChangeInitState()
    ↓ 有 Lyra 玩家控制器和输入组件时
InitializePlayerInput(Pawn->InputComponent)
    ↓ 输入配置中有对应动作时
把 InputTag_Move 对应的输入动作绑定到 Input_Move()
```

原版代码可以按这个顺序点开看。

1. [Hero 第 211 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L211) 开始监听 `PawnExtension`。[UE 第 223 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L223) 在收到通知时调用监听组件的 `OnActorInitStateChanged`。
2. [Hero 第 186～195 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L186) 关注的是 `DataInitialized`。只收到 `Spawned` 时，这里不会触发输入初始化。
3. [Hero 第 129～135 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L129) 检查自己的切换条件。通过后，[第 145～171 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L145) 会在满足条件时初始化输入，[第 285 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285) 绑定移动动作。

**记住这三个位置就够了。** 你的 `CanChangeInitState` 回答“允许吗”，UE 的 [第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84) 或 [第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122) 根据答案决定走哪段代码，管理器的 [第 809 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 才把新阶段写下来。
