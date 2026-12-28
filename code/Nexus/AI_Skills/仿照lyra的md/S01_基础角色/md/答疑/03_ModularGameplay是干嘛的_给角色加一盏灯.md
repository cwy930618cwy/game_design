# 第 03 课答疑 · ModularGameplay 是干嘛的？

假设关卡里有两个角色。你想临时让他们都带一盏灯，活动结束后再把灯收回。以后新出现的角色，在活动期间也要带灯。

**用 ModularGameplay 的组件管理器，你只需要提一次请求，告诉它给哪一类角色加哪一种组件。**

## 先看效果

```text
开灯前      角色 A            角色 B
发出请求    角色 A + 灯       角色 B + 灯
角色 C 出生  角色 A + 灯       角色 B + 灯       角色 C + 灯
撤销请求    角色 A            角色 B            角色 C
```

这里的灯就是 UE 自带的点光源组件 `UPointLightComponent`。三个角色各有自己的一盏灯，共用的是同一条添加规则。

## 最小 Demo · 只看开灯和关灯

这是写在文档里的教学片段。假设有一个负责活动的对象，能通过 `GetWorld()` 访问当前游戏世界。

**第一步，在这个对象的头文件里留一个位置，保存开灯请求。**

```cpp
// 引入组件管理器和请求句柄的定义。
#include "Components/GameFrameworkComponentManager.h"

// 这行放在类里面。保存请求，直到活动结束。
TSharedPtr<FComponentRequestHandle> LightRequest;
```

**第二步，活动开始时执行一次。**

```cpp
// 下面三个头文件放在 .cpp 顶部。
#include "Character/LyraCharacter.h"
#include "Components/PointLightComponent.h"
#include "Engine/GameInstance.h"

// 下面两句放在活动开始的方法里。先找到当前游戏的组件管理器。
auto* Manager = GetWorld()->GetGameInstance()->GetSubsystem<UGameFrameworkComponentManager>();

// 请管理器给 Lyra 角色添加点光源，并把这次请求保存下来。
LightRequest = Manager->AddComponentRequest(
    ALyraCharacter::StaticClass(),       // 给谁加？Lyra 角色和它的子类。
    UPointLightComponent::StaticClass()  // 加什么？UE 自带的点光源组件。
);
```

**第三步，活动结束时执行。**

```cpp
// 释放这次请求。本例只有这一份请求，管理器会移除它添加的灯。
LightRequest.Reset();
```

为什么要保存 `LightRequest`？它代表这次请求。假如只把它存在开灯方法里的局部变量中，方法一结束，最后一份句柄就会被释放，刚装上的灯也会被收回。

## 为什么我们的角色能收到这盏灯？

打开项目已有的 [ModularCharacter.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp)，看 `PreInitializeComponents()` 里的这一句。

```cpp
// 角色初始化时，告诉组件管理器，自己可以接收组件。
UGameFrameworkComponentManager::AddGameFrameworkComponentReceiver(this);
```

这里的 `this` 就是正在生成的那个角色。我们的 [ALyraCharacter](../../../../../Source/LyraGame/Character/LyraCharacter.h) 继承了 `AModularCharacter`，所以已经有这一步。上面例子里，角色 C 一出生就能领到灯，靠的就是这个登记动作。

## 回到第三课，这两个名字为什么同时出现？

| 你在 Build.cs 里看到的名字 | 在这个例子里负责什么 |
| --- | --- |
| `ModularGameplay` | UE 提供组件管理器。它记住请求，给符合条件的角色装灯、撤灯。 |
| `ModularGameplayActors` | Lyra 提供 `AModularCharacter`。它让角色出生时自动登记，离场时注销。 |

今天只记住一件事，**角色负责登记，活动负责提出请求，组件管理器负责把灯装上和取下。**

[回到第 03 课](../从零开始/03_编译游戏模块还需要哪些代码_LyraGame.Build.cs.md)

[接着看 · ModularGameplay 关键方法、入参、出参与返回值](03补充_ModularGameplay关键方法_入参出参与返回值.md)
