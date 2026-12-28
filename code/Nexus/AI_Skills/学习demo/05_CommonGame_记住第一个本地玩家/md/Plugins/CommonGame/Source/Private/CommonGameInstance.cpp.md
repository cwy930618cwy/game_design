# CommonGameInstance.cpp · 跟着 A、B 加入和离开走一遍

[打开示例实现](../../../../Plugins/CommonGame/Source/Private/CommonGameInstance.cpp) · [查看头文件参数](../Public/CommonGameInstance.h.md) · [回到总图](../../../../00_CommonGame入门_谁是第一个本地玩家.md)

## 第 1–15 行 · 只在构造时做的事

第 1–4 行包含版权说明、自己的头文件与 `ULocalPlayer` 的完整定义。第 6–9 行是双人分屏场景的注释。第 12–15 行的 `Super(ObjectInitializer)` 把 UE 提供的初始化器传给父类构造函数。这里还不知道 A 和 B 谁先加入。

## 第 18 行 · 谁调用了 AddLocalPlayer？

看 [UE 5.6 的 GameInstance.cpp 第 885–886 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameInstance.cpp#L885)。这是引擎里创建本地玩家的两句代码。

```cpp
// UE 按项目设置指定的本地玩家类创建对象，NewPlayer 保存它的地址。
NewPlayer = NewObject<ULocalPlayer>(GetEngine(), GetEngine()->LocalPlayerClass);

// UE 把玩家对象和平台用户标识传入，接住返回的列表下标。
InsertIndex = AddLocalPlayer(NewPlayer, UserId);
```

第二行调用的是虚函数。假设游戏实例使用本课的实现，就会进入 [UCommonGameInstance::AddLocalPlayer 第 18 行](../../../../Plugins/CommonGame/Source/Private/CommonGameInstance.cpp#L18)。

## 第 21–29 行 · 为什么第二个人不会抢走主玩家？

```cpp
// 第 21 行。调用 UE 父类，把新玩家加入列表，保存返回下标。
const int32 ReturnVal = Super::AddLocalPlayer(NewPlayer, UserId);

// 第 24 行。加入成功，并且还没有有效的主玩家，两个条件都成立才往下执行。
if (ReturnVal != INDEX_NONE && !PrimaryPlayer.IsValid())
{
    // 第 26 行。把这次加入的玩家记为主玩家。
    PrimaryPlayer = NewPlayer;
}

// 第 29 行。把刚才的下标返回给 UE 第 886 行的 InsertIndex。
return ReturnVal;
```

**第 21 行为什么又调用了一次同名方法？** `Super::` 明确指定了父类，代码跳到 [UE 的 UGameInstance::AddLocalPlayer 第 932 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameInstance.cpp#L932)。第 940 行的 `LocalPlayers.AddUnique` 实际维护列表。父类执行完，回到 Demo 继续第 24 行。

假设 A、B 都成功加入，一开始列表为空。把第 24 行里的值换成实际结果。

| 判断 | 第一次，A 加入 | 第二次，B 加入 |
| --- | --- | --- |
| `ReturnVal` | `0` | `1` |
| `ReturnVal != INDEX_NONE` | 成功 | 成功 |
| `!PrimaryPlayer.IsValid()` | 真，没人担任主玩家 | 假，已经记住 A |
| 两个条件都满足吗 | 满足，执行第 26 行 | 不满足，跳过第 26 行 |
| 最后记住谁 | A | 仍然是 A |

`!` 读作“取反”，`&&` 读作“并且”。下标 `0` 也代表成功。

## 第 33–42 行 · A 离开时，为什么 B 还在？

以 UE 的 [UGameplayStatics::RemovePlayer 第 495 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameplayStatics.cpp#L495) 为例。它找到要移除的本地玩家后，调用游戏实例上的 `RemoveLocalPlayer(LocalPlayer)`。传进来的指针在[示例第 33 行](../../../../Plugins/CommonGame/Source/Private/CommonGameInstance.cpp#L33) 叫 `ExistingPlayer`。

| 行号 | A 离开时发生了什么 |
| --- | --- |
| 36 | `PrimaryPlayer == ExistingPlayer` 比较的是两个指针是否指向同一个玩家。这里都是 A，条件成立。 |
| 38 | `PrimaryPlayer.Reset()` 清空主玩家记录。此刻父类的列表里仍然有 A、B。 |
| 42 | `Super::RemoveLocalPlayer(ExistingPlayer)` 进入 [UE 第 958 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameInstance.cpp#L958)，[第 997 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameInstance.cpp#L997) 从列表移除 A，只留下 B。父类的结果直接返回给调用方。 |

如果改成 B 先离开，第 36 行就不成立，跳过清空操作，直接执行第 42 行。**两种顺序里最关键的区别，就是第 38 行有没有执行。**

## Lyra 完整版还做了什么？

对照本机 [CommonGameInstance.cpp 第 52–79 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Private/CommonGameInstance.cpp#L52)。原版还会调用 `NotifyPlayerAdded` 和 `NotifyPlayerDestroyed`，让 UI 管理器知道哪个本地玩家加入或离开。本课只保留主玩家记录，方便先看懂这两个方法。
