# Demo 05 · CommonGame 怎么记住第一个本地玩家？

想直接看谁调用了这两个方法，打开 [01 · 按 J 让玩家 B 加入，再按 J 让 B 离开](01_怎么用CommonGame_按J让第二个玩家加入和离开.md)。

[看图跟一遍两次按 J 的方法调用和玩家列表变化](05_按J加入和离开的方法调用图.png)

假设你和朋友用同一台电脑双人分屏。你先加入，叫 A。朋友后加入，叫 B。**UE 负责保存所有本地玩家，CommonGame 额外用一个变量 `PrimaryPlayer` 记住主玩家。**

| 发生了什么 | UE 的本地玩家列表 `LocalPlayers` | CommonGame 的 `PrimaryPlayer` |
| --- | --- | --- |
| 还没人加入 | 空 | 空 |
| A 加入 | A | A |
| B 加入 | A、B | A |
| A 离开 | B | 空 |

最后一行最容易看错。B 还在玩，但这段代码只清除了对 A 的记录，没有给 B 重新赋值。这里的 A、B 代表同一台设备上的两个本地玩家，和场景里摆了几个 NPC 无关。

## 看图找出谁调了谁

```text
加入一名本地玩家                          移除一名本地玩家
         │                                       │
UE  CreateLocalPlayer()                  UE  RemovePlayer() 等入口
         │ 创建 NewPlayer                        │ 找到 ExistingPlayer
         ▼                                       ▼
CommonGameInstance.cpp 第 18 行          CommonGameInstance.cpp 第 33 行
AddLocalPlayer(NewPlayer, UserId)        RemoveLocalPlayer(ExistingPlayer)
         │                                       │
         ├─ 第 21 行 交给 UE 加入列表             ├─ 第 36 行 离开的是主玩家吗？
         ├─ 第 24 行 加入成功且主玩家为空？        │       是 → 第 38 行清空主玩家
         │       是 → 第 26 行记住这个人           │
         └─ 第 29 行 返回列表下标                 └─ 第 42 行 交给 UE 从列表移除
```

读代码时先看 [第 26 行的赋值](../Plugins/CommonGame/Source/Private/CommonGameInstance.cpp#L26)，再看 [第 38 行的清空](../Plugins/CommonGame/Source/Private/CommonGameInstance.cpp#L38)。两行操作的是[头文件第 40 行的同一个变量](../Plugins/CommonGame/Source/Public/CommonGameInstance.h#L40)。

## 这两个文件和 S01 有什么关系？

```text
UGameInstance             UE 提供，维护本地玩家列表
    └─ UCommonGameInstance    本课在这里保存主玩家
          └─ ULyraGameInstance    S01 项目实际使用的游戏实例类
```

S01 的 [DefaultEngine.ini 第 5 行](E:/ue5/game_design/code/Nexus/Config/DefaultEngine.ini#L5) 选择了 `LyraGameInstance`。[LyraGameInstance.h 第 10 行](E:/ue5/game_design/code/Nexus/Source/LyraGame/System/LyraGameInstance.h#L10) 指定它继承 `UCommonGameInstance`。这就是引入 CommonGame 的位置。

**这份 Demo 是独立阅读版。** S01 里的 [CommonGameInstance.h](E:/ue5/game_design/code/Nexus/Plugins/CommonGame/Source/Public/CommonGameInstance.h) 目前只保留构造函数。本课把 Lyra 的主玩家逻辑单独摘出来，同名文件留在学习目录。直接运行 S01 不会执行本课代码，也不用再往工程里添加一份同名类。

## CommonGame 还有哪些常用功能？

| 你想做的事 | 对应的类或方法 |
| --- | --- |
| 记录本地玩家加入、离开 | [UCommonGameInstance](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Private/CommonGameInstance.cpp#L52) 的 `AddLocalPlayer`、`RemoveLocalPlayer` |
| 知道玩家什么时候换了控制器或角色 | [UCommonLocalPlayer](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/CommonLocalPlayer.h) 的 `OnPlayerControllerSet`、`OnPlayerPawnSet` |
| 给某位玩家打开或移除界面 | [UCommonUIExtensions](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/CommonUIExtensions.h) 的 `PushContentToLayer_ForPlayer`、`PopContentFromLayer` |
| 给每位玩家安排根界面和不同界面层 | [UGameUIManagerSubsystem](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/GameUIManagerSubsystem.h)、[UGameUIPolicy](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/GameUIPolicy.h)、[UPrimaryGameLayout](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/PrimaryGameLayout.h) |
| 显示确认框或错误提示 | [UCommonMessagingSubsystem](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/Messaging/CommonMessagingSubsystem.h)、[UCommonGameDialog](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/Messaging/CommonGameDialog.h) |

在本机 Lyra 的 `Source` 和 `Plugins/GameFeatures` C++ 代码中，`PushContentToLayer_ForPlayer` 有 5 处直接调用。比如 [LyraHUDLayout.cpp 第 182 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/UI/LyraHUDLayout.cpp#L182) 在手柄断开时显示提示，第 190 行移除提示。本课先学玩家对象，后面看 UI 时就知道“给哪位玩家显示”指的是谁。

## 逐行读源码

1. [先看 .h · NewPlayer、UserId 和 PrimaryPlayer 各是什么](./Plugins/CommonGame/Source/Public/CommonGameInstance.h.md)
2. [再看 .cpp · 谁调用这两个方法，A 和 B 分别走哪一行](./Plugins/CommonGame/Source/Private/CommonGameInstance.cpp.md)
