# 第 48 课 · 控制器接管或离开时，谁通知扩展组件？

[上一课 · 47](./47_客户端怎么收到配置_OnRep_PawnData.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 49](./49_客户端等到谁_OnRep_Controller和OnRep_PlayerState.md)

**打开手写文件**　[LyraPawnExtensionComponent.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h) · [LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp) · [LyraCharacter.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h) · [LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)

**角色知道自己刚被谁接管，扩展组件知道该重新检查哪些条件。** 现在把两者接起来。仍用第 40 课的例子，角色 A 拿到了配置，控制器刚到。

## 1. 先在接收方写一个入口

`LyraPawnExtensionComponent.h` 的 `public:`，放在 `SetPawnData` 下一行。

```cpp
// 接管、失去控制器或收到控制器同步后调用。
void HandleControllerChanged();
```

`LyraPawnExtensionComponent.cpp` 末尾新增。没有参数、出参或返回值。它会从自己的 Pawn 重新读取控制器。

```cpp
// 控制器可能晚于角色创建。
void ULyraPawnExtensionComponent::HandleControllerChanged()
{
    CheckDefaultInitialization();
}
```

## 2. 再在角色里接收 UE 的通知

`LyraCharacter.h` 的 `protected:` 开头，在 `CanJumpInternal_Implementation` 上方补两句。

```cpp
// 新控制器接管角色，通知扩展组件重新检查准备条件。
virtual void PossessedBy(AController* NewController) override;
// 控制器离开时也要通知扩展组件。
virtual void UnPossessed() override;
```

`LyraCharacter.cpp` 中，角色构造函数结束后、`ToggleCrouch` 之前加这两个方法。

```cpp
// 玩家或 AI 接管，父类先保存新控制器。
void ALyraCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    PawnExtComponent->HandleControllerChanged();
}

// 父类先解除控制，再通知扩展组件。
void ALyraCharacter::UnPossessed()
{
    Super::UnPossessed();
    PawnExtComponent->HandleControllerChanged();
}
```

## 3. 为什么 NewController 只传给了父类

```text
UE 让控制器接管角色 A
  ↓ NewController 指向这次来接管的控制器
ALyraCharacter::PossessedBy(NewController)
  ├─ Super::PossessedBy(NewController)      父类保存控制关系
  └─ PawnExtComponent->HandleControllerChanged()
       └─ CheckDefaultInitialization()
            └─ CanChangeInitState 中 Pawn->GetController() 已经能读到它
```

[UE 父类的接管实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L650)处理传入的控制器。`NewController` 可以是玩家或 AI 控制器。`UnPossessed()` 没有新对象要传，[父类解除控制](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L694)后同样通知组件。两个方法都没有出参和返回值。

**失去控制会倒退回 Spawned 吗？** 不会。当前代码只向后找下一阶段。已经到终点的角色不会因为这次重新检查就重置状态或重新绑定输入。原版还处理队伍和技能系统，S01 只保留通知。

**对照源码**　[Nexus · LyraCharacter.cpp 第 64 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L64) · [Lyra 原版第 212 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L212) · [按文件查说明](../Source/LyraGame/Character/LyraCharacter.cpp.md)

---

[下一课 · 49　客户端为什么要接两种通知？](./49_客户端等到谁_OnRep_Controller和OnRep_PlayerState.md)
