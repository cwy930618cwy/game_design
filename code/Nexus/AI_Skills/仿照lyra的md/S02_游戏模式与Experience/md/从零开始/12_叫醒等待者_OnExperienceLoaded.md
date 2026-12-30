# S02 第 12 课 · 为什么要先写 Loaded，再广播？

[上一课 · 11](./11_等待资源_StartExperienceLoad.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 13](./13_早到和晚到_CallOrRegister.md)

**这一步**　紧接 `StartExperienceLoad` 的右大括号，加两个无参方法。

第 11 课的两个分支最终都会到这里。先看第一段为什么只有一句调用。

```cpp
// S02 只加载体验数据，后续的功能插件激活会接在这个位置。
void ULyraExperienceManagerComponent::OnExperienceLoadComplete()
{
    OnExperienceFullLoadCompleted();
}

// 先标记完成，让监听者在回调里就能安全读取体验，再清空这一批委托。
void ULyraExperienceManagerComponent::OnExperienceFullLoadCompleted()
{
    LoadState = ELyraExperienceLoadState::Loaded;
    OnExperienceLoaded.Broadcast(CurrentExperience);
    OnExperienceLoaded.Clear();
}
```

## 为什么两个名字都像完成了

| 方法 | 此时可以确定什么 | 原版下一步 |
| --- | --- | --- |
| `OnExperienceLoadComplete` | 本轮资源加载流程已返回 | [原版第 214 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L214)继续处理所需功能插件 |
| `OnExperienceFullLoadCompleted` | 本阶段已没有其他待处理任务 | [原版第 345 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L345)设置 Loaded，通知外部 |

本阶段两个方法会相邻执行。保留这两个入口，将来加入插件加载时仍能让游戏模式等到最后。

## 三句话的顺序不能写反

```text
先把 LoadState 改成 Loaded
  ↓
Broadcast(CurrentExperience) 调用已经登记的接收者
  ├─ 游戏模式可能立刻请求角色数据 → 它会先问 IsExperienceLoaded()
  └─ 玩家状态也可能立刻读取默认角色
  ↓
Clear() 只清本轮回调列表，保留 CurrentExperience 和 Loaded
```

`Broadcast` 把同一根指针交给每位接收者，调用方不收集返回值。若先广播，接收者回头查时会看到 Loading。若先清理，早到的接收者就收不到这一次消息。

**按文件查说明**　[LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)

---

[下一课 · 13　广播已经发完了，后来加入的人怎么办？](./13_早到和晚到_CallOrRegister.md)
