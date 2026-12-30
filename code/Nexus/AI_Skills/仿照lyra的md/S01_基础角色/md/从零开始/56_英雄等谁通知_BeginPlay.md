# 第 56 课 · 为什么 Hero 只监听 PawnExtension？

[上一课 · 55](./55_英雄何时登记和离场_OnRegister和EndPlay.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 57](./57_英雄第一步怎么开始_CanChangeInitState.md)

**打开手写文件**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

**先问一句，谁的变化值得提醒 Hero？** Hero 想知道“扩展组件已经确认大家都拿到数据了吗”。所以它只订阅 `PawnExtension`。

## 1. 把 BeginPlay 放回上节预留的位置

在 `.h` 的 `protected:` 中，插入 `OnRegister` 与 `EndPlay` 之间。

```cpp
// 开始游戏时订阅其他组件的状态变化。
virtual void BeginPlay() override;
```

## 2. 在 .cpp 顶部补三个包含

放在 `#include "LyraHeroComponent.h"` 后。以后遇到同一行只保留一份。

```cpp
// 后面要读取当前组件所属的 Pawn。
#include "GameFramework/Pawn.h"
// 取得四个初始化标签。
#include "LyraGameplayTags.h"
// 读取扩展组件声明的静态功能名。
#include "Character/LyraPawnExtensionComponent.h"
```

在 `OnRegister` 和 `EndPlay` 的实现之间写。这个方法由 UE 调用，没有参数或返回值。

```cpp
// 监听角色扩展组件，进入已生成状态并尝试继续。
void ULyraHeroComponent::BeginPlay()
{
    Super::BeginPlay();
    BindOnActorInitStateChanged(ULyraPawnExtensionComponent::NAME_ActorFeatureName, FGameplayTag(), false);
    ensure(TryToChangeInitState(LyraGameplayTags::InitState_Spawned));
    CheckDefaultInitialization();
}
```

## 3. 三个参数从哪来

| 参数 | 传入值 | 本次意思 |
| --- | --- | --- |
| `FeatureName` | `ULyraPawnExtensionComponent::NAME_ActorFeatureName` | 从另一个类读出名字 PawnExtension，只听它 |
| `RequiredState` | `FGameplayTag()` | 空标签，订阅时不筛阶段 |
| `bCallIfReached` | `false` | 登记时不要求立即补发已有状态 |

```text
BindOnActorInitStateChanged(...)       指定我要听谁
TryToChangeInitState(Spawned)          推进我自己的记录 Hero
CheckDefaultInitialization()           主动查一次，已有的进度也能读到
```

`ensure` 包住的是一个返回布尔值的尝试。真正请求切换的是括号里的函数。第 57 课开始重写 Hero 自己的许可条件，第 60 课再补消息处理和主动检查。

**认准两个名字。** 监听目标取的是 `ULyraPawnExtensionComponent::NAME_ActorFeatureName`。调用 [TryToChangeInitState](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L64) 时，UE 从 `this->GetFeatureName()` 取到的却是 `Hero`。这就解释了为什么听的是别人，前进的是自己。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 48 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L48) · [Lyra 原版第 206 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L206) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 57　两个组件都有 Spawned，究竟在检查谁？](./57_英雄第一步怎么开始_CanChangeInitState.md)
