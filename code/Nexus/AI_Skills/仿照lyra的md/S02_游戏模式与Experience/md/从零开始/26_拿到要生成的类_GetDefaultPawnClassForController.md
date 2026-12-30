# S02 第 26 课 · PawnData 怎么变成 B_SimpleHeroPawn？

[上一课 · 25](./25_玩家如何记住配置_OnExperienceLoaded.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 27](./27_先创建再交数据_SpawnDefaultPawnAtTransform.md)

**这一步**　在 `GameModes/LyraGameMode.cpp` 的配置查询后面加 `GetDefaultPawnClassForController_Implementation`。

上一课取到的是 `SimplePawnData`。UE 真正生成角色时要的是 `UClass*`。把这两种值分清，下面这段就很好读。

```cpp
// 返回本次要生成的蓝图类。没有指定类时交回引擎的默认选择。
UClass* ALyraGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
    if (const ULyraPawnData* PawnData = GetPawnDataForController(InController))
    {
        if (PawnData->PawnClass)
        {
            return PawnData->PawnClass;
        }
    }
    return Super::GetDefaultPawnClassForController_Implementation(InController);
}
```

| 名字 | 这次举例 | 能做什么 |
| --- | --- | --- |
| `InController` | 控制器 A | 确定为谁选配置 |
| `PawnData` | `SimplePawnData` | 看这一份配置填了哪个类 |
| `PawnData->PawnClass` | `B_SimpleHeroPawn_C` | 告诉 UE 可以用这个类生成实例 |
| 返回值 `UClass*` | 指向该类的信息 | 交给下一课的 SpawnActor |

`if (PawnData->PawnClass)` 用来判断是否选了类。若没指定，父类会走默认选择，本项目构造函数给的是 `ALyraCharacter`。它只提供基础身体，未必带有 Hero 和蓝图的外观。因此“出现了一个 Pawn”和“生成了想要的英雄”要分开判断。

[原版第 332 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L332)也是这个签名。下一课会调 `GetDefaultPawnClassForController(NewPlayer)`。UE 事件入口在没有蓝图覆盖时调用这里的 `_Implementation`。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [SimplePawnData.uasset](../Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset.md)

---

[下一课 · 27　为什么生成 Pawn 时要把构造分成两段？](./27_先创建再交数据_SpawnDefaultPawnAtTransform.md)
