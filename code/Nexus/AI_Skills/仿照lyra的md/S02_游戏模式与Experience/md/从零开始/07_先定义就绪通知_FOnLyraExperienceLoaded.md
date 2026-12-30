# S02 第 07 课 · 谁负责说一声“体验好了”？

[上一课 · 06](./06_每张地图选什么_LyraWorldSettings.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 08](./08_让体验组件记住进度_LoadState.md)

**这一步**　新建 `GameModes/LyraExperienceManagerComponent.h` 和 `.cpp`。先写头文件的前半段。

玩家和游戏模式都关心加载完成。把这件事约定成一条消息，每次附带同一份体验，就不用让每个对象在 Tick 中反复查询。

## 从文件第一行写到枚举结束

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Components/GameStateComponent.h"
#include "LyraExperienceManagerComponent.generated.h"

// 体验蓝图类的默认对象提供本局配置。
class ULyraExperienceDefinition;

// 体验就绪时向游戏模式和玩家状态传入同一份只读配置，监听者无返回值。
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLyraExperienceLoaded, const ULyraExperienceDefinition*);

// 记录整局体验的加载进度，角色自己的四个阶段仍由 S01 管理。
enum class ELyraExperienceLoadState
{
    // 还没有开始加载。
    Unloaded,
    // 正在等待体验引用的资源。
    Loading,
    // 可以通知游戏模式生成角色。
    Loaded
};
```

这里有两种容易混在一起的东西。`FOnLyraExperienceLoaded` 是一种能登记多个接收方法的委托类型。`ELyraExperienceLoadState` 是当前进度能取的三个值。它们都在类外面。

| 宏里这一段 | 读法 |
| --- | --- |
| `MULTICAST` | 一次通知可以交给多个接收者 |
| `OneParam` | 发出时带一个值 |
| `FOnLyraExperienceLoaded` | 新声明的类型名，下一课拿它定义成员 |
| `const ULyraExperienceDefinition*` | 每个接收方法都要能接这一个只读指针，返回 void |

```text
OnExperienceLoaded.Broadcast(当前体验)
  ├─ 游戏模式收到 → 看哪些人还没出生
  └─ 玩家状态收到 → 记住这名玩家的角色配置
```

**此时还没有调用任何方法。** 真正保存接收者的是下一课的成员变量。你可以先看[原版第 16 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L16)。S02 暂时不执行 Game Feature 动作，枚举保留 Unloaded、Loading、Loaded 三项。

**按文件查说明**　[LyraExperienceManagerComponent.h](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h.md)

---

[下一课 · 08　选中了体验，和加载完成有什么区别？](./08_让体验组件记住进度_LoadState.md)
