# S02 第 19 课 · 为什么 InitGame 把选择工作留到下一次调度？

[上一课 · 18](./18_玩家状态订阅就绪通知_PostInitializeComponents.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 20](./20_选择本局体验_HandleMatchAssignment.md)

**这一步**　回到 `GameModes/LyraGameMode.cpp`。把 `InitGame` 插入构造函数之后、`InitGameState` 之前。

第 17 课先写了订阅者，现在补发起请求的人。**文件里谁排在前面，不决定 UE 调用的时间。**

```cpp
// 父类先处理地图和选项，再排到下一次调度，让 GameState 有机会先完成创建。
void ALyraGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
    GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ThisClass::HandleMatchAssignmentIfNotExpectingOne);
}
```

| 参数 | 谁给的 | 去哪里 |
| --- | --- | --- |
| `MapName` | UE 传来的当前地图名 | 父类处理 |
| `Options` | 打开地图时附加的选项，通常无需自己填写 | 父类处理后可从 `OptionsString` 读取 |
| `ErrorMessage` | UE 提供的可写字符串引用 | 父类可写入错误信息 |

[World.cpp 第 5777 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/World.cpp#L5777)调用了 `InitGame`。末尾的 `SetTimerForNextTick` 接收当前游戏模式和一个成员函数指针。没有写调用括号，因为交出去的是“稍后执行哪个函数”。

```text
InitGame               先安排下一次调度要执行的事
  ↓
PreInitializeComponents 创建 GameState
  ↓
InitGameState           找体验组件，登记回调
  ↓
计时器调度              HandleMatchAssignmentIfNotExpectingOne()
```

[原版第 85 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L85)也使用这条路径。这里用于安排开局顺序，资源究竟何时加载好仍然由第 11～13 课负责。不要把它改成固定等几秒。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md)

---

[下一课 · 20　地图没填体验时，默认蓝图从哪来？](./20_选择本局体验_HandleMatchAssignment.md)
