# S02 第 27 课 · 为什么生成 Pawn 时要把构造分成两段？

[上一课 · 26](./26_拿到要生成的类_GetDefaultPawnClassForController.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 28](./28_从出生点到接管_Possess.md)

**这一步**　在 `LyraGameMode.cpp` 最后写入生成函数。分三段写，最后才合上整个函数的大括号。

**第 46 课留下的实参现在来了。** `NewPlayer` 是要接管角色的控制器，`SpawnTransform` 是 UE 根据出生位置和朝向准备的变换。成功返回 `APawn*`，失败返回空。

## 1. 先准备一次生成请求

```cpp
// 推迟完成构造，把角色数据交给 S01 的扩展组件，再让 UE 继续进入游戏。
APawn* ALyraGameMode::SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform)
{
    // 运行时角色不保存到地图中。出生位置和朝向来自引擎选定的出生点。
    FActorSpawnParameters SpawnInfo;
    SpawnInfo.Instigator = GetInstigator();
    SpawnInfo.ObjectFlags |= RF_Transient;
    SpawnInfo.bDeferConstruction = true;
```

`SpawnInfo` 是本次创建使用的参数。`Instigator` 沿用游戏模式提供的发起者。`RF_Transient` 让运行时产生的 Pawn 不成为地图存档里的常驻对象。`bDeferConstruction` 把完成生成的步骤推迟，留出填数据的机会。

## 2. 继续写在函数内部

```cpp
    // 通过 UE 的可重写入口取得本次玩家对应的类。
    if (UClass* PawnClass = GetDefaultPawnClassForController(NewPlayer))
    {
        if (APawn* SpawnedPawn = GetWorld()->SpawnActor<APawn>(PawnClass, SpawnTransform, SpawnInfo))
        {
            if (ULyraPawnExtensionComponent* PawnExtComp = ULyraPawnExtensionComponent::FindPawnExtensionComponent(SpawnedPawn))
            {
                if (const ULyraPawnData* PawnData = GetPawnDataForController(NewPlayer))
                {
                    PawnExtComp->SetPawnData(PawnData);
                }
            }
```

`GetDefaultPawnClassForController` 返回第 26 课的类。`SpawnActor` 返回**这个玩家刚生成的实例**。它的 C++ 构造函数已经执行过，所以可以找到 S01 创建的扩展组件。第 24 课用相同的控制器再取一次数据。

```text
PawnExtComp   → 角色 A 身上的扩展组件
PawnData      → SimplePawnData
                       ↓
PawnExtComp->SetPawnData(PawnData)
                       ↓
S01 原来的 SetPawnData 接收 InPawnData，保存配置，重新检查
```

[点开 S01 的写入入口](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L100)。这个方法只接收第一次有效写入，因此自动生成的蓝图里把 Pawn Data 留空，由这里来传。

## 3. 完成生成并返回

```cpp
            SpawnedPawn->FinishSpawning(SpawnTransform);
            return SpawnedPawn;
        }
    }
    return nullptr;
}
```

`FinishSpawning` 用同一个出生变换继续完成构造，蓝图组件等后续流程得以运行。交回 Pawn 后，UE 还有接管这一步。所以一开始没有控制器、暂时不能推进到 DataAvailable 很正常。

[原版第 345～382 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L345)在第 360 行传数据，第 368 行完成生成。到这里手写 C++ 结束。下一课只读引擎如何调用这些方法。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [SimplePawnData.uasset](../Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset.md) · [B_SimpleHeroPawn.uasset](../Content/Characters/Heroes/B_SimpleHeroPawn.uasset.md)

---

[下一课 · 28　谁选 PlayerStart，谁把控制器交给角色？](./28_从出生点到接管_Possess.md)
