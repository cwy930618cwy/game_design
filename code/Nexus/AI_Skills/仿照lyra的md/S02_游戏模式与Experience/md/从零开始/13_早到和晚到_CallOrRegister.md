# S02 第 13 课 · 广播已经发完了，后来加入的人怎么办？

[上一课 · 12](./12_叫醒等待者_OnExperienceLoaded.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 14](./14_整局共用一个组件_LyraGameState.md)

**这一步**　在体验组件实现文件末尾加最后三个方法。本课后可以对照完整文件。

假设玩家 A 先进入世界，B 过了十秒才加入。第 12 课已经把回调清掉了，B 要不要等下一次广播？**不用，登记入口会先看当前进度。**

## 先写登记入口

```cpp
// 早到的玩家等待广播，晚到的玩家立即收到当前配置。
void ULyraExperienceManagerComponent::CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate&& Delegate)
{
    if (IsExperienceLoaded())
    {
        Delegate.Execute(CurrentExperience);
    }
    else
    {
        OnExperienceLoaded.Add(MoveTemp(Delegate));
    }
}
```

`Delegate` 是调用方打包好的“目标对象和成员方法”。`&&` 允许在需要保存时把委托移进列表。`MoveTemp` 移交的是委托，不会把整个玩家对象搬走。`Execute` 直接执行这一个回调，`Add` 先记住它。

## 再写两个只读查询

```cpp
// 调用方先通过 IsExperienceLoaded 判断，再读取当前体验。
const ULyraExperienceDefinition* ULyraExperienceManagerComponent::GetCurrentExperienceChecked() const
{
    check(IsExperienceLoaded());
    return CurrentExperience;
}

// 选中体验与完成加载是两个时刻，两项都满足才允许出生。
bool ULyraExperienceManagerComponent::IsExperienceLoaded() const
{
    return LoadState == ELyraExperienceLoadState::Loaded && CurrentExperience != nullptr;
}
```

`IsExperienceLoaded` 无参数，只返回真或假。`GetCurrentExperienceChecked` 无参数，要求调用前已经就绪，返回体验指针。先问进度，再取对象。

| 什么时候登记 | 进入哪个分支 | 谁执行回调 |
| --- | --- | --- |
| A 到时还在 Loading | `Add` | 第 12 课 `Broadcast` |
| B 到时已经 Loaded | `Execute` | 本次函数调用当场执行 |

[原版同一入口](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L82)也处理这两种顺序。接下来两个真正的调用者是[游戏模式](./17_游戏模式订阅就绪通知_InitGameState.md)和[玩家状态](./18_玩家状态订阅就绪通知_PostInitializeComponents.md)，它们收到后做的事情不同。

**按文件查说明**　[LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)

---

[下一课 · 14　谁创建体验管理组件？场上两名玩家要创建两份吗？](./14_整局共用一个组件_LyraGameState.md)
