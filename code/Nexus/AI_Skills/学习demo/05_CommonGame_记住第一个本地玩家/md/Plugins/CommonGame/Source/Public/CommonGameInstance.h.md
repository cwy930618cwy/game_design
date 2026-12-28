# CommonGameInstance.h · 玩家从哪里来，主玩家存在哪里？

[打开示例头文件](../../../../Plugins/CommonGame/Source/Public/CommonGameInstance.h) · [回到总图](../../../../00_CommonGame入门_谁是第一个本地玩家.md)

## 第 1–19 行 · 先让编译器认识用到的类型

| 行号 | 写了什么 | 读成中文 |
| --- | --- | --- |
| 1–2 | 版权注释 | 说明来源，不参与执行。 |
| 3 | `#pragma once` | 同一个源文件编译时，防止重复包含这个头文件。 |
| 5 | `Engine/GameInstance.h` | 引入父类 `UGameInstance` 的定义。 |
| 6 | `CommonGameInstance.generated.h` | 引入 UE 自动生成的反射代码，放在最后一个 include。 |
| 8–16 | 教学注释 | 介绍这个插件里其他类的分工。 |
| 18–19 | `class ULocalPlayer;` | 先声明有这个类，后面可以声明指向它的指针。此处还没创建玩家。 |

## 第 22–29 行 · 这个类什么时候用？

[第 23 行](../../../../Plugins/CommonGame/Source/Public/CommonGameInstance.h#L23) 的 `public UGameInstance` 表示继承。父类会维护本地玩家列表，我们只补上“记住主玩家”的动作。

- `UCLASS` 和 `GENERATED_BODY()` 让 UE 能识别这个类。`Abstract` 表示用具体子类创建实例，S01 用的是 `ULyraGameInstance`。
- `Config=Game` 指定配置类别。本课的 `PrimaryPlayer` 只在内存里记录。
- `MinimalAPI` 限制默认导出的接口，`COMMONGAME_API` 标出需要跨模块使用的方法。
- `public:` 下方的构造函数接收 UE 提供的 `ObjectInitializer`。这里的参数用于初始化游戏实例，玩家对象到下一步才传进来。

## 第 33 行 · 玩家加入

```cpp
// UE 提供新玩家对象和平台用户标识。返回该玩家在本地列表里的位置。
virtual int32 AddLocalPlayer(ULocalPlayer* NewPlayer, FPlatformUserId UserId) override;
```

| 名字 | 谁给的 | 举例 |
| --- | --- | --- |
| `NewPlayer` | [UE 第 885 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameInstance.cpp#L885) 创建的本地玩家对象指针 | A 加入就传指向 A 的指针，B 加入就传指向 B 的指针。 |
| `UserId` | UE 传来的平台用户标识，首位玩家的来源见 [CreateInitialPlayer](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameInstance.cpp#L821) | 表示这台设备上哪位平台用户在加入，和列表下标是两个概念。 |
| `int32` 返回值 | 父类加入列表后返回 | 列表原本为空时，A 通常返回 `0`，B 返回 `1`。`INDEX_NONE` 表示没有成功加入。 |

`virtual` 和 `override` 配合使用。UE 调用游戏实例的 `AddLocalPlayer` 时，就可以进入子类重写的这份实现。完整声明包含导出宏，见[原文件第 33 行](../../../../Plugins/CommonGame/Source/Public/CommonGameInstance.h#L33)。

## 第 36 行 · 玩家离开

`RemoveLocalPlayer(ULocalPlayer* ExistingPlayer)` 只需要知道谁要离开。传入 A 的指针就移除 A，返回 `bool`，结果由父类给出。两个方法都没有额外的输出参数。

## 第 38–40 行 · 主玩家到底存在哪？

```cpp
// 留下一个指向主玩家的弱引用，玩家对象仍由 UE 管理。
TWeakObjectPtr<ULocalPlayer> PrimaryPlayer;
```

`private` 表示这份记录由类内部管理。每次有人加入，`NewPlayer` 都会变，`PrimaryPlayer` 则会在这个游戏实例中保留到下一次调用。

| 表达式 | 表示什么 |
| --- | --- |
| `PrimaryPlayer.IsValid()` | 现在还能找到被记录的玩家吗？ |
| `PrimaryPlayer = NewPlayer` | 记住这位玩家，不会复制一名新玩家。 |
| `PrimaryPlayer.Reset()` | 清空这份记录。真正从列表移除玩家要调用父类的方法。 |

[接着看 .cpp 里的 A、B 两次加入](../Private/CommonGameInstance.cpp.md) · [对照 Lyra 原版声明](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/CommonGame/Source/Public/CommonGameInstance.h#L76)
