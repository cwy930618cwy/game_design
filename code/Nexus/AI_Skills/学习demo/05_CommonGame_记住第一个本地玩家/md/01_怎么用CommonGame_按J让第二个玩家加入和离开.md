# Demo 05 · 按 J 让第二个本地玩家加入，再按 J 让他离开

你是玩家 A，正在一台电脑上玩单机游戏。朋友 B 想一起玩。**按一次 J，邀请 B 加入。再按一次 J，让 B 离开。** 支持双人分屏且创建成功时，预期画面从一屏变成两屏，再回到一屏。

第一遍只打开 [LyraPlayerController.cpp 第 23 行](../Source/LyraGame/Player/LyraPlayerController.cpp#L23)。这里就是使用上一课 `CommonGameInstance` 的地方。

## 一张图看懂两次按 J

**每次按键都从蓝框出发。** 在 [控制器第 33 行](../Source/LyraGame/Player/LyraPlayerController.cpp#L33)，`SecondPlayer.Get()` 第一次找不到 B，沿左边绿色箭头走。创建成功后再按 J，这次能取到 B，沿右边橙色箭头走。

[打开高清调用图](05_按J加入和离开的方法调用图.png)

![Demo 05 方法调用图。第一次按 J 创建 B 并加入列表，第二次按 J 只移除 B，主玩家一直是 A。](05_按J加入和离开的方法调用图.png)

## 我到底要调哪个方法？

```cpp
// 第 26 行。拿到当前游戏实例，A 和 B 共用这一个实例。
UCommonGameInstance* GameInstance = GetGameInstance<UCommonGameInstance>();

// 第 49 行。第一次按 J，请 UE 创建 B，记住返回的玩家指针。
SecondPlayer = GameInstance->CreateLocalPlayer(UserId, ErrorString, true);

// 第 36 行。第二次按 J，把上次记住的 B 传回去，让他离开。
GameInstance->RemoveLocalPlayer(ExistingPlayer);
```

这三行按实际操作顺序摘录。两次按键各执行一个分支，完整参数和判断见[原文件](../Source/LyraGame/Player/LyraPlayerController.cpp)。

## 第一次按 J，为什么调用 CreateLocalPlayer，却进了上一课的 AddLocalPlayer？

`AddLocalPlayer` 要求你先传一个已经存在的玩家对象。刚按下 J 时还没有 B，所以先请 UE 创建 B。**UE 创建好 B 之后，会替你调用 `AddLocalPlayer`。**

```text
玩家 A 按 J
  ↓ LyraPlayerController.cpp 第 18 行，按键绑定
ToggleSecondPlayer()
  ↓ 第 33 行，SecondPlayer 为空，跳过移除操作
  ↓ 第 49 行
GameInstance->CreateLocalPlayer(UserId, ErrorString, true)
  ↓ UE 的 GameInstance.cpp 第 885 行，创建 B
  ↓ UE 的 GameInstance.cpp 第 886 行，调用 AddLocalPlayer(B, UserId)
UCommonGameInstance::AddLocalPlayer()       ← 上一课第 18 行
  ├─ 第 21 行   Super::AddLocalPlayer() 把 B 加进列表
  └─ 第 24 行   发现 A 已经是主玩家，保留 A
  ↓ UE 创建成功，返回 B
SecondPlayer 记住 B
```

顺着三个链接看就能对上调用位置。[发起创建](../Source/LyraGame/Player/LyraPlayerController.cpp#L49) → [UE 创建并调用 AddLocalPlayer](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameInstance.cpp#L885) → [上一课处理玩家加入](../Plugins/CommonGame/Source/Private/CommonGameInstance.cpp#L18)。

## 第二次按 J，怎么知道该移除谁？

```text
玩家 A 再按 J
  ↓ ToggleSecondPlayer() 第 33 行
SecondPlayer.Get() 取回 B，临时叫它 ExistingPlayer
  ↓ 第 36 行
GameInstance->RemoveLocalPlayer(B)
  ↓ 上一课 CommonGameInstance.cpp 第 36 行，A 和 B 不是同一个人
  ↓ 跳过 PrimaryPlayer.Reset()，A 继续担任主玩家
  ↓ 第 42 行，Super::RemoveLocalPlayer(B) 把 B 从列表移除
返回控制器，清空 SecondPlayer，结束本次按键处理
```

| 操作 | UE 的本地玩家列表 | 游戏实例记录的 `PrimaryPlayer` | A 的控制器记录的 `SecondPlayer` |
| --- | --- | --- | --- |
| 单人开局 | A | A | 空 |
| 第一次按 J，B 成功加入 | A、B | A | B |
| 第二次按 J，B 成功离开 | A | A | 空 |

[上一课](00_CommonGame入门_谁是第一个本地玩家.md) 演示的是 **A 先离开**，所以主玩家记录会清空。这一课让 **B 先离开**，主玩家记录一直是 A。

## Lyra 原版在哪里这样做？

- [LyraGameMode.cpp 第 38 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L38) 指定玩家控制器类。本例保留了这一步。
- [CommonUserSubsystem.cpp 第 1399 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonUser/Source/CommonUser/Private/CommonUserSubsystem.cpp#L1399) 在用户初始化过程中调用 `GameInstance->CreateLocalPlayer(...)`。
- [同一文件第 1219–1223 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonUser/Source/CommonUser/Private/CommonUserSubsystem.cpp#L1219) 在退出时根据平台用户找到要移除的本地玩家，再调用 `RemoveLocalPlayer`。

本例把 Lyra 的账号流程简化成键盘 J，直接记住创建成功时返回的 B。为了适配 S01，游戏模式和控制器分别使用 UE 的 `AGameModeBase`、`APlayerController`。按键和 `ToggleSecondPlayer` 是本课的教学写法。

## 想在 S01 里动手时

目前所有示例都在学习目录，正式工程没有改动。阅读代码可以直接从上面的链接开始。

1. 在一份 S01 练习副本里，把本例的 [Player](../Source/LyraGame/Player/) 和 [GameModes](../Source/LyraGame/GameModes/) 放到 `Source/LyraGame/` 对应位置。只练 Demo 05 时用它自己的游戏模式。如果之前接入了 Demo 04，保留原有 `ALyraGameMode`，只合入 [控制器头文件引用与第 9 行的赋值](../Source/LyraGame/GameModes/LyraGameMode.cpp#L9)。同名类只能保留一份。
2. 要走到本课的主玩家记录逻辑，把 [CommonGameInstance.h](../Plugins/CommonGame/Source/Public/CommonGameInstance.h) 和 [CommonGameInstance.cpp](../Plugins/CommonGame/Source/Private/CommonGameInstance.cpp) 的新增成员、方法合入练习副本同路径的已有类。S01 原本只保留构造函数，仅添加按键代码时会走 UE 的默认玩家管理。
3. 新增 C++ 类需要构建后才能在编辑器中选用。进入练习关卡，在「世界设置 → 游戏模式覆盖」选择 `LyraGameMode`。使用单机、一个初始玩家、开启分屏，给双人准备两个分开的玩家出生点。
4. 点击游戏画面，按 J，再按 J。看到分屏需要设备支持第二个平台用户并且 UE 成功生成控制器。若创建失败，`SecondPlayer` 为空，可在[第 49 行](../Source/LyraGame/Player/LyraPlayerController.cpp#L49)执行后查看 `ErrorString`。

进一步阅读：[按键与参数逐行讲解](Source/LyraGame/Player/LyraPlayerController.cpp.md) · [两个玩家变量分别在哪里](./Source/LyraGame/Player/LyraPlayerController.h.md) · [谁选定控制器](./Source/LyraGame/GameModes/LyraGameMode.cpp.md)
