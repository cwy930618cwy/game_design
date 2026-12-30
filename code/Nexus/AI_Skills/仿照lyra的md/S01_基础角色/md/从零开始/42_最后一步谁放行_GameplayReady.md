# 第 42 课 · 最后一句 return 怎么决定能否进入 GameplayReady？

[上一课 · 41](./41_谁在等所有功能_DataInitialized.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 43](./43_谁把四个阶段连起来_CheckDefaultInitialization.md)

**打开手写文件**　[LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)

上次检查了所有功能是否拿到数据。现在假设扩展组件已经到了 `DataInitialized`，还剩最后一步。

## 1. 这次只替换一句

回到 `CanChangeInitState` 最底部，删掉第 39 课遗留的“后面的阶段还没写”注释，以及它下面的 `return false;`。用下面这一句替换。**不要把它写在旧的 return 后面**，否则执行不到。

```cpp
// 只允许从数据初始化完成进入可开始游戏。其他没有匹配的请求一律拒绝。
return CurrentState == LyraGameplayTags::InitState_DataInitialized && DesiredState == LyraGameplayTags::InitState_GameplayReady;
```

## 2. 为什么这一句能代替最后一个 if

`==` 比较两边是否相同，会直接产生 `true` 或 `false`。这里两个比较同时为真，函数才返回真。

| CurrentState 现在在哪 | DesiredState 想去哪 | 第一项 | 第二项 | 最终返回 |
| --- | --- | --- | --- | --- |
| DataInitialized | GameplayReady | 真 | 真 | 真 |
| Spawned | GameplayReady | 假 | 真 | 假 |
| DataInitialized | Spawned | 真 | 假 | 假 |

第一行允许前进，第二行想跳过中间阶段，第三行想后退。后两行即使直接发起这种请求，也过不了这条规则。

## 3. 回头数一遍函数里的四个出口

```text
空                 → Spawned          找得到属于自己的 Pawn 吗      第 39 课
Spawned            → DataAvailable    配置和必要的控制器都有吗       第 40 课
DataAvailable      → DataInitialized  大家的数据都到了吗            第 41 课
DataInitialized    → GameplayReady    正好是最后这一对吗            第 42 课
```

原版的最后一个分支先判断这对阶段，符合时返回真，兜底返回假。S01 直接返回判断的结果。可以打开[完整函数](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L67)逐项对照。

**到这里你只写完了判断条件。** 扩展组件到达 `GameplayReady` 也只代表它自己的记录。按键是否绑定，要看英雄组件内部做了什么。

**对照源码**　[Nexus · LyraPawnExtensionComponent.cpp 第 83 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L83) · [Lyra 原版第 264 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L264) · [按文件查说明](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

---

[下一课 · 43　规则写完了，谁来逐条问？](./43_谁把四个阶段连起来_CheckDefaultInitialization.md)
