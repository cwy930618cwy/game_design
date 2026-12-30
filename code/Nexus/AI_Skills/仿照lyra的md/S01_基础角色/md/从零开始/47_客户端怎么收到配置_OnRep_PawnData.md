# 第 47 课 · 客户端怎么知道 PawnData 到了？

[上一课 · 46](./46_谁给角色传入配置_SetPawnData.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 48](./48_控制器变了谁通知角色_PossessedBy.md)

**打开手写文件**　[LyraPawnExtensionComponent.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h) · [LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)

假设服务器运行了上一课的 `SetPawnData`。客户端也要重新判断能否进入第二阶段。**服务器执行的方法不会自动在客户端再执行一遍。** 这节把同步的属性和接收通知的方法连起来。

## 1. 在头文件替换已有的 PawnData

在 `protected:` 最下方找到原来的 `UPROPERTY(EditAnywhere, Category="Lyra|Pawn")` 和它下面的 `PawnData;`。用下面整段换掉这两行，成员仍然只有一个。

```cpp
// 客户端收到角色数据时继续推进初始化。
UFUNCTION()
void OnRep_PawnData();

// 数据资产由角色模板或生成端提供，蓝图子类可以继承同一配置。
UPROPERTY(EditAnywhere, ReplicatedUsing=OnRep_PawnData, Category="Lyra|Pawn")
TObjectPtr<const ULyraPawnData> PawnData;
```

`ReplicatedUsing` 后面写的是回调名。`UFUNCTION()` 让 UE 能按这个名字找到方法。原版[第 98 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L98)用 `EditInstanceOnly`，Nexus 选用 `EditAnywhere`，这样英雄蓝图也可以预设数据。

## 2. 登记要同步的属性

在 `.cpp` 包含区末尾加这一行。

```cpp
// 提供登记网络复制属性的 DOREPLIFETIME 宏。
#include "Net/UnrealNetwork.h"
```

到 `CanChangeInitState` 的实现结束后，另起一个函数。

```cpp
// 让客户端也能收到服务端指定的角色数据，OutLifetimeProps 由引擎收集。
void ULyraPawnExtensionComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ULyraPawnExtensionComponent, PawnData);
}
```

`OutLifetimeProps` 是 UE 交来的可写数组引用。父类先把自己的项目加进去，宏再把**类名、属性名**对应的项加入数组，函数本身返回 `void`。这个数组是复制规则清单，不装数据资产本身。

这里的函数声明由 UE 头文件工具生成。主工程现有的 [生成头文件第 40 行](../../../../../Intermediate/Build/Win64/UnrealEditor/Inc/LyraGame/UHT/LyraPawnExtensionComponent.generated.h#L40) 能看到它。手写时只补上面这段定义，不要编辑生成文件。

## 3. 在 .cpp 末尾接收通知

```cpp
// 收到服务端配置，重新检查准备条件。
void ULyraPawnExtensionComponent::OnRep_PawnData()
{
    CheckDefaultInitialization();
}
```

```text
服务端 SetPawnData
  ├─ 本机保存引用，调用自己的 CheckDefaultInitialization
  └─ 复制条件满足后，同步 PawnData 引用
       ↓
客户端属性更新，触发复制通知时
  OnRep_PawnData() → 读取已更新的成员 → 再检查初始化
```

无入参、无出参、无返回值。它只需要通知“再检查一次”。第 35 课的 `SetIsReplicatedByDefault(true)` 已经允许组件参与复制，拥有该组件的 Actor 也要参与复制。单机蓝图预先有值时，开局就能读到它，不用等待网络回调。

**对照源码**　[Nexus · LyraPawnExtensionComponent.cpp 第 87 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L87) · [Lyra 原版第 34 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L34) · [按文件查说明](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

---

[下一课 · 48　控制器接管或离开时，谁通知扩展组件？](./48_控制器变了谁通知角色_PossessedBy.md)
