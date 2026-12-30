# 第 61 课 · 谁在写入新状态前调用 InitializePlayerInput？

[上一课 · 60](./60_英雄怎么继续检查_CheckDefaultInitialization.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 62](./62_从玩家找到输入配置_InitializePlayerInput.md)

**打开手写文件**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

前面你写了很多 `return true;`，始终没看到真正的按键绑定。**允许进入某个阶段，和进入时具体做什么，分别由两个方法负责。** 先顺着 UE 的三行代码找入口。

```text
UE 第 122 行  CanChangeInitState(...)      你在第 57～59 课写的。返回 false 就不进下面两步
UE 第 128 行  HandleChangeInitState(...)   本课写这里，此时管理器还保留旧阶段
UE 第 131 行  ChangeFeatureInitState(...)  写入新阶段，再通知监听者
```

[打开 UE 5.6 第 122～134 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122)。三个方法按这个顺序执行。第一次请求 Spawned 也走类似过程，但本节的函数只在第二步转第三步时开始准备输入。

## 1. 在 Hero 头文件声明两个方法

`public:` 的 `CheckDefaultInitialization()` 之后加下面的声明。三个入参依次是管理器、当前阶段、目标阶段。这里沿用接口签名，本次只用后两个值。没有出参或返回值。

```cpp
// 引擎在许可通过后、管理器写入新阶段前调用，处理本次转换。
virtual void HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) override;
```

`protected:` 的 `EndPlay(...)` 之后再加一个声明。它接收 Pawn 已有的输入组件，无出参或返回值。

```cpp
// 引擎创建的玩家输入组件负责保存绑定，英雄组件提供回调。
virtual void InitializePlayerInput(UInputComponent* PlayerInputComponent);
```

## 2. 在 Hero 的 .cpp 末尾写第一个方法

```cpp
// 等角色数据准备完毕后，只给本地玩家绑定输入。
void ULyraHeroComponent::HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState)
{
    if (CurrentState == LyraGameplayTags::InitState_DataAvailable && DesiredState == LyraGameplayTags::InitState_DataInitialized)
    {
        // 控制器在接管本地玩家时会创建对应的输入组件。
        APawn* Pawn = GetPawnChecked<APawn>();
        if (Pawn->IsLocallyControlled() && Pawn->InputComponent && GetController<APlayerController>())
        {
            InitializePlayerInput(Pawn->InputComponent);
        }
    }
}
```

## 3. 这一次把实参代进去

| 读到什么 | 角色 A 的例子 | 会继续吗 |
| --- | --- | --- |
| `CurrentState` 和 `DesiredState` | DataAvailable → DataInitialized | 是，只有这一对做输入初始化 |
| `GetPawnChecked<APawn>()` | Hero 所属的角色 A | 代码预期拥有者一定是 Pawn |
| `IsLocallyControlled()` | 本机控制 | 是 |
| `Pawn->InputComponent` | 第 50 课由引擎创建的对象 | 有对象才继续 |
| `GetController<APlayerController>()` | 角色 A 的玩家控制器 | 能取到才调用 |

这些条件满足时，下一行就把 **A 身上的输入组件指针** 传给 `InitializePlayerInput`。进入其他阶段时，函数直接结束。原版还在这里处理技能系统和相机模式，当前 S01 只抽出本地输入。

本节和下节是一组。现在先写到调用处，`InitializePlayerInput` 只有声明，下一页紧接着补定义。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 113 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L113) · [Lyra 原版第 145 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L145) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 62　绑定之前，输入组件和配置分别从哪儿来？](./62_从玩家找到输入配置_InitializePlayerInput.md)
