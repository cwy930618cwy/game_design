# 第 40 课 · 配置齐了，为什么有的角色还要等控制器？

[上一课 · 39](./39_谁决定能不能进入Spawned_CanChangeInitState.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 41](./41_谁在等所有功能_DataInitialized.md)

**打开手写文件**　[LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)

**继续用你上次写的那个函数。** 假设角色 A 已经生成，蓝图已经选好 `SimplePawnData`，但还没有玩家接管。现在它能进入 `DataAvailable` 吗？单机中不能。你只需要给第 39 课的函数再加一个判断。

## 1. 先找准两个位置

打开上面的手写文件。顶部在自己的头文件下方、`#include "LyraGameplayTags.h"` 上方补两行。已经有的不要重复写。

```cpp
// 下面要调用 Pawn 的权限、控制状态和控制器查询方法。
#include "GameFramework/Pawn.h"
// 让编译器看到玩家控制器及其父类的定义，与主工程包含项对应。
#include "GameFramework/PlayerController.h"
```

在 `CanChangeInitState` 里找到 `return Pawn != nullptr;`，往下走过它的右大括号。**在末尾的 `return false;` 之前**加下面这段。保留第一段判断和末尾的拒绝逻辑。

```cpp
// 从已生成走向数据可用。先要有配置，掌握控制权的一侧还得有控制器。
if (CurrentState == LyraGameplayTags::InitState_Spawned && DesiredState == LyraGameplayTags::InitState_DataAvailable)
{
    return PawnData && ((!Pawn->HasAuthority() && !Pawn->IsLocallyControlled()) || Pawn->GetController());
}
```

## 2. 这四个值分别从哪来

| 读到的值 | 谁提供 | 角色 A 此刻的值 |
| --- | --- | --- |
| `PawnData` | 扩展组件自己的成员，在英雄蓝图的 Pawn Data 里选 | 指向 `SimplePawnData` |
| `Pawn->HasAuthority()` | UE 判断当前这份角色是否有网络权威 | 单机为真 |
| `Pawn->IsLocallyControlled()` | UE 判断角色是否由本机控制 | 接管前通常为假 |
| `Pawn->GetController()` | 父类 Pawn 保存的当前控制器 | 还没接管，返回空指针 |

## 3. 把括号拆成两问

```text
有没有 PawnData？
├─ 没有 → false
└─ 有 → 这份角色既没有权威，也不由本机控制吗？
         ├─ 是，例如其他玩家在本机的模拟副本 → true
         └─ 否，单机角色走这里 → 看 GetController() 有没有值
                                  ├─ 空 → false
                                  └─ 有 → true
```

`!` 读作“没有”，`&&` 要求两边都满足，`||` 只需一边满足。指针用在条件里时，有对象就算真。原版 Lyra 把这一句拆成多次提前返回，点页底的原版链接看第 237～257 行。

**现在停一下。** 你写的是一条许可规则。第 38 课的 `TryToChangeInitState(Spawned)` 只问第一步。真正提出第二次请求的循环在[第 43 课](./43_谁把四个阶段连起来_CheckDefaultInitialization.md)，控制器到达后怎么再问在[第 48 课](./48_控制器变了谁通知角色_PossessedBy.md)。

**对照源码**　[Nexus · LyraPawnExtensionComponent.cpp 第 75 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L75) · [Lyra 原版第 237 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L237) · [按文件查说明](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

---

[下一课 · 41　为什么 Hero 没准备好，角色扩展也要等？](./41_谁在等所有功能_DataInitialized.md)
