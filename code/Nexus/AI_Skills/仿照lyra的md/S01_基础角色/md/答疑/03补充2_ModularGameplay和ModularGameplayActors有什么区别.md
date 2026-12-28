# ModularGameplay 和 ModularGameplayActors 有什么区别？

[回到第 03 课](../从零开始/03_编译游戏模块还需要哪些代码_LyraGame.Build.cs.md) · [看加灯例子](03_ModularGameplay是干嘛的_给角色加一盏灯.md)

你在 `LyraGame.Build.cs` 里写的这两个名字，代表两个模块。先用上次给角色加灯的例子来记。

| 模块名 | 谁提供的 | 在加灯例子里做什么 |
| --- | --- | --- |
| `ModularGameplay` | UE 5.6 引擎插件 | 提供**组件管理器**，记住加灯请求，给满足条件的角色装灯、撤灯 |
| `ModularGameplayActors` | Lyra 项目插件 | 提供**已经写好登记逻辑的角色父类**，角色出生时自动登记，离场时自动注销 |

## 图一 · 我的角色继承了谁？

```text
ACharacter                  UE 的基础角色，来自 Engine
    │
    └── AModularCharacter   加上自动登记和注销，来自 ModularGameplayActors
            │
            └── ALyraCharacter   我们使用的角色，来自 LyraGame
```

打开 [LyraCharacter.h](../../../../../Source/LyraGame/Character/LyraCharacter.h)，看这一行。

```cpp
// ALyraCharacter 继承 AModularCharacter，沿用父类已经写好的登记逻辑。
class ALyraCharacter : public AModularCharacter
```

这就解释了为什么你在 `LyraCharacter.cpp` 里找不到角色登记的代码。**它写在上一层父类里。**

## 图二 · 父类把角色登记给了谁？

```text
角色 A 出生                             活动开始
    │                                      │
    │ 父类替 A 登记                         │ 活动请求给 Lyra 角色加灯
    │ AddGameFrameworkComponentReceiver     │ AddComponentRequest
    │                                      │
    └─────────────────┐    ┌───────────────┘
                      ▼    ▼
           UGameFrameworkComponentManager
              来自 ModularGameplay
                         │
                         ▼
                 给角色 A 装一盏灯
```

打开 [ModularCharacter.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp)，看父类做的这件事。

```cpp
// 角色初始化时，UE 调用这个方法。它定义在 ModularGameplayActors 模块。
void AModularCharacter::PreInitializeComponents()
{
    // 先让 ACharacter 完成原来的初始化准备。
    Super::PreInitializeComponents();

    // 调用 ModularGameplay 模块提供的方法，把当前这个角色登记给管理器。
    UGameFrameworkComponentManager::AddGameFrameworkComponentReceiver(this);
}
```

这里的 `this` 就是刚出生的角色 A。以后角色 B 出生，同一段代码里的 `this` 就是 B。两个角色各登记一次，你只写一份逻辑。

## 回到 Build.cs · 为什么两个都写？

[LyraGame.Build.cs](../../../../../Source/LyraGame/LyraGame.Build.cs) 声明了游戏模块依赖哪些模块。你可以在当前工程里找到两个直接使用它们的地方。

| 在哪个文件里 | 用到了什么 | 它属于哪个模块 |
| --- | --- | --- |
| [LyraCharacter.h](../../../../../Source/LyraGame/Character/LyraCharacter.h) | 角色继承的 `AModularCharacter` | `ModularGameplayActors` |
| [LyraPawnExtensionComponent.h](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h) | 组件继承的 `UPawnComponent`，以及初始化接口 `IGameFrameworkInitStateInterface` | `ModularGameplay` |

**如果我直接继承 `ACharacter`，还能用这套管理器吗？** 可以。你需要自己在合适的时机登记角色、发送就绪通知、离场时注销。Lyra 把这些共用步骤写进了 `AModularCharacter`，后面新建的子角色就能直接继承。

记住这两个问题就够了。

- **谁负责给角色装灯？** `ModularGameplay` 里的管理器。
- **谁替我写好了角色登记这一步？** `ModularGameplayActors` 里的角色父类。

[继续查方法的参数和返回值](03补充_ModularGameplay关键方法_入参出参与返回值.md)
