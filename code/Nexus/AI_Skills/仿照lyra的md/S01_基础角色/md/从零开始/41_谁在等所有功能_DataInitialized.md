# 第 41 课 · 为什么 Hero 没准备好，角色扩展也要等？

[上一课 · 40](./40_谁还要等控制器_Spawned到DataAvailable.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 42](./42_最后一步谁放行_GameplayReady.md)

**打开手写文件**　[LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)

**同一个角色有两份进度。** 想象角色 A 的扩展组件已经拿到配置，但英雄组件还在等输入组件。扩展组件能直接宣布“大家都可以用数据了”吗？

## 1. 先让 Manager 能调用方法

在 `.cpp` 顶部自己的头文件下一行补下面的包含。第 39 课只把 `Manager` 当指针传进来，这次要用它查表，需要看见完整类定义。

```cpp
// 引入组件管理器，下面要调用它的进度查询方法。
#include "Components/GameFrameworkComponentManager.h"
```

## 2. 在第二个 if 后面加第三个

仍在 `CanChangeInitState` 里面。写在第 40 课那段的右大括号后面，保留函数末尾的 `return false;`。

```cpp
// 想开始使用数据，先确认这个 Pawn 上登记的功能都已拿到数据。
if (CurrentState == LyraGameplayTags::InitState_DataAvailable && DesiredState == LyraGameplayTags::InitState_DataInitialized)
{
    return Manager->HaveAllFeaturesReachedInitState(Pawn, LyraGameplayTags::InitState_DataAvailable);
}
```

## 3. 跟进 UE 的查询

[UE 第 760～781 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L760)用 `Pawn` 找到角色 A 的登记表，然后逐项比较。第一个入参 `Pawn` 来自函数顶部的 `GetPawn<APawn>()`。第二个入参是最低要求。可选第三个参数是要排除的功能名，这里没传，默认不排除任何有名字的功能。没有出参，返回一个布尔值。

| 角色 | 功能 | 当前阶段 | 达到 DataAvailable 了吗 |
| --- | --- | --- | --- |
| A | PawnExtension | DataAvailable | 是 |
| A | Hero | Spawned | 否 |
| B | Hero | Spawned | 本次不查角色 B |

`Manager` 查到 A 的 Hero 还在第一步，立刻返回 `false`。前面的 `return` 又把这个结果原样交回给调用者。等 A 的 Hero 也到第二步，再问才会得到 `true`。已经超过第二步也算通过，顺序由[游戏实例](../../../../../Source/LyraGame/System/LyraGameInstance.cpp#L16)登记。

**别把“所有功能”理解成所有组件。** 管理器只遍历这名角色登记的初始化功能。移动、相机不会因为挂在角色上就自动出现在这张表里。你还没手写 Hero 时，可以先用上表理解主工程。

**对照源码**　[Nexus · LyraPawnExtensionComponent.cpp 第 79 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L79) · [Lyra 原版第 259 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L259) · [按文件查说明](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

---

[下一课 · 42　最后一句 return 怎么决定能否进入 GameplayReady？](./42_最后一步谁放行_GameplayReady.md)
