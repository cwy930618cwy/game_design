# S02 第 09 课 · 服务器选一次，客户端从哪里知道？

[上一课 · 08](./08_让体验组件记住进度_LoadState.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 10](./10_拿到体验蓝图_SetCurrentExperience.md)

**这一步**　在 `LyraExperienceManagerComponent.cpp` 的构造函数后面加两个定义。头文件已经写好。

举个双人例子，服务端选中了默认体验。另一台机器也要知道选中了谁，但它加载资源需要自己的时间。**同步体验引用，各端自己加载。**

## 哪个字段会同步
先回看[头文件的属性](../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L61)。`ReplicatedUsing=OnRep_CurrentExperience` 给收到更新的一方指定了通知方法。下面这个方法向 UE 登记具体字段。

```cpp
// 由 UE 传入可写的复制清单 OutLifetimeProps，把当前体验加入清单。无返回值。
void ULyraExperienceManagerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ThisClass, CurrentExperience);
}
```

`OutLifetimeProps` 是引擎传入、允许追加的数组。`ThisClass` 在这里是当前体验管理组件类。`DOREPLIFETIME` 登记属性名。函数声明由 UE 的反射工具生成，不要自己修改 `.generated.h`。

## 收到的时候做什么

```cpp
// 客户端收到服务端选定的体验后，从相同入口开始加载。
void ULyraExperienceManagerComponent::OnRep_CurrentExperience()
{
    StartExperienceLoad();
}
```

```text
服务端  SetCurrentExperience → CurrentExperience 有值 → StartExperienceLoad
                                    ↓ 网络复制
客户端  OnRep_CurrentExperience 收到属性更新          → StartExperienceLoad
```

单机只走上面一条线。`OnRep_CurrentExperience` 不需要你把体验再传一遍，更新后的属性就在自己的组件里。原版见[第 118 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L118)和[第 373 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L373)。

本课暂时把两个函数挨着放。下一课可以插在它们之间，位置和主工程一致。

**按文件查说明**　[LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md) · [LyraExperienceManagerComponent.h](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h.md)

---

[下一课 · 10　一个主资产标识怎么变成可读取的对象？](./10_拿到体验蓝图_SetCurrentExperience.md)
