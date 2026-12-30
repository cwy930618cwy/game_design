# 第 58 课 · Hero 为什么同时等 PlayerState、控制器和输入？

[上一课 · 57](./57_英雄第一步怎么开始_CanChangeInitState.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 59](./59_两个组件会互相卡住吗_DataInitialized.md)

**打开手写文件**　`Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

扩展组件已经有 `SimplePawnData` 和控制器。**Hero 还得确认控制器、玩家状态属于同一个人，本地玩家的输入组件也已经创建。** 这解释了两边为什么可以暂时停在不同阶段。

## 1. 在 .cpp 的包含区补两行

```cpp
// 取得玩家控制器和它关联的本地玩家。
#include "GameFramework/PlayerController.h"
// 读取玩家状态对象的拥有者。
#include "GameFramework/PlayerState.h"
```

## 2. 只加一个 if

找到上一课 `ULyraHeroComponent::CanChangeInitState`。在第一个 `if` 的右大括号之后、最后的 `return false;` 之前插入整个代码块。

```cpp
// 从 Spawned 进入 DataAvailable，要先确认玩家关系和本地输入。
if (CurrentState == LyraGameplayTags::InitState_Spawned && DesiredState == LyraGameplayTags::InitState_DataAvailable)
{
    // 玩家状态和控制器必须已配对，模拟代理无需本地输入。
    const AController* Controller = Pawn->GetController();
    if (!Pawn->GetPlayerState() || (Pawn->GetLocalRole() != ROLE_SimulatedProxy &&
        (!Controller || Controller->PlayerState != Pawn->GetPlayerState() || Pawn->GetPlayerState()->GetOwner() != Controller)))
    {
        return false;
    }
    // 只对本地玩家等待输入组件和本地玩家对象。
    const APlayerController* PC = Cast<APlayerController>(Controller);
    return !Pawn->IsLocallyControlled() || Pawn->IsBotControlled() || (Pawn->InputComponent && PC && PC->GetLocalPlayer());
}
```

## 3. 长条件从上往下读

先只看自己在单机操作的角色 A。假设控制器叫 C，玩家状态叫 S。

```text
Pawn->GetPlayerState()                 有 S 吗？       没有就等
Pawn->GetController()                  有 C 吗？       没有就等
Controller->PlayerState                也指向 S 吗？   指向别人就等
Pawn->GetPlayerState()->GetOwner()     指回 C 吗？     没配好就等
```

内部的 `||` 连接的是**要拒绝的情形**，其中一个为真就返回假。模拟代理是本机上模拟其他角色的副本，`ROLE_SimulatedProxy` 跳过控制器配对检查，但最前面的 PlayerState 仍要有。

## 4. 最后一行换成自己的情况

`Cast<APlayerController>` 尝试把控制器视作玩家控制器，类型不符就得到空指针。最后的 `return` 连接的是**能通过的情形**。

| 当前情况 | 通过前面的检查后还要等什么 |
| --- | --- |
| 别人控制的角色 | 本机不必为它等键盘输入 |
| 机器人 | 这里也不等本地输入 |
| 你正在控制的玩家 | `Pawn->InputComponent`、`PC`、`PC->GetLocalPlayer()` 三个都要有 |

举例，S 和 C 已经配好，但 `InputComponent` 为空，结果仍是假。[第 50 课](./50_两个同名方法_SetupPlayerInputComponent.md)那个无参转发，正好能在输入组件建好时唤起下一次检查。

原版使用 `ALyraPlayerState` 和 `ALyraPlayerController`。当前项目沿用引擎类型，并显式比较双方指向的 PlayerState。手写时按本页的 S01 代码。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 92 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L92) · [Lyra 原版第 90 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L90) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 59　两边都在等对方，为什么不会一直等？](./59_两个组件会互相卡住吗_DataInitialized.md)
