# 第 50 课 · 两个 SetupPlayerInputComponent 为什么参数不同？

[上一课 · 49](./49_客户端等到谁_OnRep_Controller和OnRep_PlayerState.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 51](./51_角色构造函数还差什么_Tick和网络距离.md)

**打开手写文件**　[LyraPawnExtensionComponent.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h) · [LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp) · [LyraCharacter.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h) · [LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)

这节只追一个指针。UE 创建了输入组件，调用 `SetupPlayerInputComponent(InputComponent)`。为什么进了扩展组件以后，括号里又空了？

## 1. 先给扩展组件增加无参方法

在 `LyraPawnExtensionComponent.h` 的 `public:` 里，紧跟 `HandlePlayerStateReplicated()`。

```cpp
// 引擎完成玩家输入组件的创建后调用。
void SetupPlayerInputComponent();
```

在 `LyraPawnExtensionComponent.cpp` 末尾写实现。

```cpp
// 本地玩家的输入组件已创建，英雄组件可以继续准备。
void ULyraPawnExtensionComponent::SetupPlayerInputComponent()
{
    CheckDefaultInitialization();
}
```

## 2. 再让角色接收 UE 传来的指针

在 `LyraCharacter.h` 的 `protected:` 里，放到 `OnRep_PlayerState()` 后面。

```cpp
// 引擎传入当前玩家的输入组件，实际输入由英雄组件绑定。
virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
```

在 `LyraCharacter.cpp` 的 `OnRep_PlayerState` 实现后面写。

```cpp
// 输入组件由引擎创建，角色只负责把就绪事件转给扩展组件。
void ALyraCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PawnExtComponent->SetupPlayerInputComponent();
}
```

## 3. 看清调用点左边写的是谁

```text
APawn::PawnClientRestart() 创建并保存 Pawn 的 InputComponent
    ↓ 传同一个指针
ALyraCharacter::SetupPlayerInputComponent(PlayerInputComponent)
    ├─ Super::SetupPlayerInputComponent(PlayerInputComponent)  父类接收指针
    └─ PawnExtComponent->SetupPlayerInputComponent()           扩展组件收到通知
         ↓ CheckDefaultInitialization() 让 Hero 再检查
         ↓ 达到绑定条件时
       Hero::HandleChangeInitState()
         └─ InitializePlayerInput(Pawn->InputComponent)        从 Pawn 再取指针
```

[UE 第 475～494 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L475)可以看到本地重新开始控制时创建输入组件的路径。[主工程第 121 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L121)能看到英雄组件是从哪里取回它的。

`PlayerInputComponent` 是本次调用的参数名，`Pawn->InputComponent` 是对象身上的成员。两者可以指向同一个对象。`PawnExtComponent->` 把调用对象换成了扩展组件，所以没有递归。两个同名方法都没有出参或返回值。

**到这里角色的五个转发方法就齐了。** 扩展组件现在能收到接管、失去控制、控制器同步、玩家状态同步和输入就绪这五种通知。

**对照源码**　[Nexus · LyraCharacter.cpp 第 92 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L92) · [Lyra 原版第 263 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L263) · [按文件查说明](../Source/LyraGame/Character/LyraCharacter.cpp.md)

---

[下一课 · 51　关掉角色 Tick，移动为什么还能工作？](./51_角色构造函数还差什么_Tick和网络距离.md)
