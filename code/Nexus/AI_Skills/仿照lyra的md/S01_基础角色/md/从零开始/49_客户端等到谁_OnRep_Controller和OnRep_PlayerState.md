# 第 49 课 · 客户端为什么要接两种通知？

[上一课 · 48](./48_控制器变了谁通知角色_PossessedBy.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 50](./50_两个同名方法_SetupPlayerInputComponent.md)

**打开手写文件**　[LyraPawnExtensionComponent.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h) · [LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp) · [LyraCharacter.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h) · [LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)

假设客户端刚看到角色 A。控制器引用和玩家状态引用可以分两次更新。**每来一种信息，就让等待它的功能再检查一次。** 两次回调没有规定谁先发生。

## 1. 控制器变化的入口已经有了

第 48 课的 `HandleControllerChanged()` 继续复用。只在 `LyraPawnExtensionComponent.h` 的 `public:` 里，紧跟它增加下面的新入口。

```cpp
// 玩家状态到达客户端后调用。
void HandlePlayerStateReplicated();
```

在 `LyraPawnExtensionComponent.cpp` 末尾追加实现。

```cpp
// 玩家状态可能晚于角色到达客户端。
void ULyraPawnExtensionComponent::HandlePlayerStateReplicated()
{
    CheckDefaultInitialization();
}
```

## 2. 在角色中接住两个复制通知

`LyraCharacter.h` 的 `protected:` 里，接在 `UnPossessed()` 之后。

```cpp
// 客户端收到控制器更新时转发通知。
virtual void OnRep_Controller() override;
// 客户端收到玩家状态时转发通知。
virtual void OnRep_PlayerState() override;
```

`LyraCharacter.cpp` 接在 `UnPossessed` 的整个函数后面。

```cpp
// 客户端收到控制器后继续准备角色。
void ALyraCharacter::OnRep_Controller()
{
    Super::OnRep_Controller();
    PawnExtComponent->HandleControllerChanged();
}

// 玩家状态同步完成后继续检查初始化条件。
void ALyraCharacter::OnRep_PlayerState()
{
    Super::OnRep_PlayerState();
    PawnExtComponent->HandlePlayerStateReplicated();
}
```

## 3. 这两个对象有什么区别

| 现在更新了什么 | UE 入口 | 转给扩展组件的哪个方法 |
| --- | --- | --- |
| Controller，谁在控制这个 Pawn | [OnRep_Controller](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L594) | `HandleControllerChanged` |
| PlayerState，这个 Pawn 关联的玩家状态 | [OnRep_PlayerState](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L626) | `HandlePlayerStateReplicated` |

这三个新增方法都无入参、无出参、无返回值。新值已由 UE 放到对应属性上。父类先处理变化，再由我们通知扩展组件。

```text
先收到 Controller → 再问一次 → 缺 PlayerState，Hero 继续等待
后收到 PlayerState → 再问一次 → 还要检查配对关系、本地输入等条件
```

第 40 课的扩展组件没有检查 PlayerState，谁需要它？看[主工程 Hero 的条件](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L96)。第 43 课第一行会叫其他功能也检查一次，这就把消息传给了 Hero。到[第 58 课](./58_玩家状态和输入何时齐全_DataAvailable.md)再拆那条长判断。

**对照源码**　[Nexus · LyraCharacter.cpp 第 78 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L78) · [Lyra 原版第 249 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L249) · [按文件查说明](../Source/LyraGame/Character/LyraCharacter.cpp.md)

---

[下一课 · 50　两个 SetupPlayerInputComponent 为什么参数不同？](./50_两个同名方法_SetupPlayerInputComponent.md)
