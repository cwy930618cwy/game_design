# 第 1 课 · 用 Gameplay Ability 说一次 Hello

> Nexus · UE 5.6.1 · 单机 C++ 练习。学完这一课，你能解释为什么角色已经学会了技能，技能却还没有执行。

想象角色学会了火球术。**学会**和**施放**是两件事。今天先把“生成火球”换成在屏幕上显示绿色的 **Hello, GAS!**。看到这句话，就说明代码已经进入技能内部，并通过了提交检查。

只需先认识两个对象。

| 对象 | 这次的名字 | 它负责什么 |
| --- | --- | --- |
| 能力系统组件（ASC） | `AbilitySystem` | 记住这个 Actor 会哪些技能，处理施放请求 |
| 游戏技能（GA） | `UGA_Hello` | 定义技能激活后具体做什么，以及什么时候结束 |

上一课用 `State.Alive` 回答“我现在是什么状态”。这一课用 `UGA_Hello` 回答“我现在要执行什么动作”。先把动作跑通，下一步才需要用状态限制动作。

## 1. 先跑起来

示例已经写进项目，不需要再创建类。`Nexus.uproject` 已启用 `GameplayAbilities`，`Nexus.Build.cs` 也已有相应依赖。示例使用独立的 `AHelloAbilityDemo`，原来的玩家角色和数字键保持原样。

### 第一次编译

1. 保存正在编辑的内容，关闭 Nexus 的 UE 编辑器。这次新增了两个需要 UE 反射的 C++ 类，第一次建议完整编译。
2. 在 Visual Studio 2022 打开 `Nexus.sln`，选择 **Development Editor / Win64**，右键 **Nexus** 项目，选「生成」。如果解决方案看不到新文件，可先右键 `Nexus.uproject` 选择「生成 Visual Studio 项目文件」，再打开解决方案。
3. 编译成功后打开 `Nexus.uproject`，进入 `内容 → self → maps → MainMap`。使用单人、单机模式测试。

### 让示例出现一次

**最快的办法是临时生成。** 在编辑器里点「播放」，点击游戏画面，按键盘左上角 `Esc` 下面的 `~` 键，在游戏控制台输入以下一行并回车。

```text
Summon /Script/Nexus.HelloAbilityDemo
```

每执行一次命令，就临时生成一个演示 Actor，触发它的 `BeginPlay`。停止播放后这些实例会一起消失，关卡文件保持原样。代码里的类名以 `A` 开头，控制台用的反射名省略了这个前缀。

**也可以用拖拽。** 停止播放，打开内容浏览器的「设置」，勾选「显示 C++ 类」。在 `C++ 类 → Nexus → GameplayAbilitySystem → GameplayAbilitiesDemo` 中找到 `HelloAbilityDemo`，拖一个进关卡，再点「播放」。拖的是 Actor，`GA_Hello` 是供它使用的技能类。

两种方式选一种就够了。如果保存了放有演示 Actor 的关卡，每次开始游戏都会触发一次。

### 怎么判断成功？

游戏画面左上角应出现约 5 秒的绿色 `Hello, GAS!`。如果看漏了，打开底部「输出日志」，搜索 `GAS01`。同一个演示 Actor 正常生成一次，应该依次看到三行。

```text
[GAS01] 1. Granted GA_Hello
[GAS01] 2. Hello, GAS!
[GAS01] 3. Ended GA_Hello
```

第 1 行说明技能授予成功。第 2 行从技能内部打印，说明技能真的执行了。第 3 行在 `EndAbility` 返回后打印。这些步骤都很快，屏幕上的 5 秒只是文字显示时间。

## 2. 跟着一次释放读源码

两个文件在 `Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/`。先看 [HelloAbilityDemo.cpp](../../../../Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/HelloAbilityDemo.cpp)，遇到不认识的类再对照 [HelloAbilityDemo.h](../../../../Source/Nexus/GameplayAbilitySystem/GameplayAbilitiesDemo/HelloAbilityDemo.h)。

```text
AHelloAbilityDemo 在游戏中生成
    │
    └─ BeginPlay()
         ├─ InitAbilityActorInfo(this, this)  说明谁持有、谁执行
         ├─ GiveAbility(...)                  授予技能，拿到句柄
         └─ TryActivateAbility(HelloHandle)   请求施放
              │
              └─ GAS 检查通过，调用 UGA_Hello::ActivateAbility()
                   ├─ CommitAbility(...)      提交这次施放
                   ├─ 显示 Hello, GAS!
                   └─ EndAbility(...)         结束本次施放
```

### ① 为什么需要一个 Actor？

`AHelloAbilityDemo` 是关卡中实际存在的对象。它替我们暂时扮演一个会释放技能的角色。构造函数中创建了能力系统组件。

```cpp
AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
```

创建组件之后，还要通过 `BeginPlay` 告诉它和谁关联。

```cpp
AbilitySystem->InitAbilityActorInfo(this, this);
```

第一个 `this` 是 Owner，表示谁拥有这套能力。第二个 `this` 是 Avatar，表示谁在场景里执行能力。本例两个身份正好都是这个演示 Actor。仅把 C++ 类编译进项目，关卡里还没有它的实例，`BeginPlay` 就不会运行。

源码开头还有一个 `if (!HasAuthority())`。GAS 要求由权威端授予技能。按本课的单机方式运行时，演示 Actor 具备该权限。

### ② 怎么让它学会技能？

```cpp
const FGameplayAbilitySpecHandle HelloHandle =
    AbilitySystem->GiveAbility(FGameplayAbilitySpec(UGA_Hello::StaticClass(), 1));
```

从括号最里面向外读。

- `UGA_Hello::StaticClass()` 指定要授予哪一种技能。
- `FGameplayAbilitySpec(..., 1)` 描述这次授予的技能，`1` 是技能等级。它和数字键 1 无关。
- `GiveAbility` 把这项能力交给当前 ASC 管理。
- `HelloHandle` 是这次授予记录的标识。后续拿它告诉 ASC 自己想释放哪一项能力。

如果到这里就停下，只会出现第 1 行日志。

### ③ 谁调用技能里的代码？

```cpp
AbilitySystem->TryActivateAbility(HelloHandle);
```

这行向 ASC 发起请求。GAS 会查找对应的授予记录，检查当前是否允许激活，通过后才会进入 `UGA_Hello::ActivateAbility`。这里不用自己创建 `UGA_Hello` 对象，也不用手动调用 `ActivateAbility`。

`TryActivateAbility` 的返回值用于判断激活请求是否成功发起。要确认逻辑实际执行到了哪一步，看技能内部的第 2 行日志。

### ④ 为什么还要 Commit 和 End？

`CommitAbility` 处理本次提交，包含已配置的消耗和冷却。本课没配蓝量或冷却，调用它不会凭空产生这些效果。提交失败时，示例按取消结束并立即返回，避免继续打印成功提示。

```cpp
if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
{
    EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
    return;
}

// 这里执行技能效果。示例中打印 Hello, GAS!
EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
```

`EndAbility` 的最后两个参数分别是“是否复制结束通知”和“这次是否被取消”。本例是单机、权威端执行，前者传 `false`。最后一个参数在正常结束时传 `false`，提交失败时传 `true`。

**结束这一次施放后，Actor 仍然会这个技能。** 只要授予记录还在，就可以用同一个句柄再次请求施放。

## 3. 两分钟练习，学一次，放两次

先猜一下，如果让同一个 Actor 连续释放两次，哪一条日志只应该出现一次？

在 `HelloAbilityDemo.cpp` 的 `BeginPlay()` 末尾，找到原本调用 `TryActivateAbility` 的整个 `if` 代码块。把下面这段加到该代码块之后、`BeginPlay()` 的最后一个右花括号之前。

```cpp
// 继续使用第一次 GiveAbility 返回的 HelloHandle。
AbilitySystem->TryActivateAbility(HelloHandle);
```

重新编译，再只生成一个演示 Actor。原本的技能会立刻结束，所以这里能直接尝试第二次激活。预期日志编号是 **1 → 2 → 3 → 2 → 3**。第 1 行只出现一次，因为没有重复授予技能。

如果你在控制台输入两次 `Summon`，会得到 **1 → 2 → 3 → 1 → 2 → 3**（使用原版代码时）。那是两个 Actor 各学一次、各放一次。这个区别就是本课最重要的知识点。

## 4. 没看到 Hello 时从哪一步排查？

| 现象 | 先检查 |
| --- | --- |
| 完全没有 `GAS01` 日志 | 是否重新编译并打开了 Nexus？是否点了播放并生成了 `HelloAbilityDemo`？只打开地图不会运行 `BeginPlay`。 |
| 控制台打不开，或找不到类 | 确认在游戏视口内，输入的类路径与上面一致。也可改用拖拽方式。 |
| `GiveAbility failed` | 检查 ASC 初始化、授予的技能类和执行端。这个例子按单机模式编写。 |
| 看到第 1 行，随后出现 `Activation rejected` | 已经拿到了技能，激活请求没有通过。检查句柄、Owner 和 Avatar 是否还有效。 |
| `Commit failed` | 已进入技能，但这次提交失败。若后来加了消耗或冷却，先看条件是否满足。 |
| 有三行日志，屏幕上没文字 | 先看游戏视口是否显示屏幕调试信息。三行齐全说明本次逻辑已执行完。 |
| `No GameplayCueNotifyPaths were specified` | GAS 没有找到专门配置的 GameplayCue 搜索目录，会回退到扫描 `/Game/`。第一课只打印文字，可先继续练习。 |

本课用 UE 5.6.1 在隔离的单机工程里编译并运行了上面的 `Summon` 命令。三行日志顺序正确，程序正常退出。测试使用引擎自带的空地图和无渲染模式，未目视检查 `MainMap` 中的绿色文字。

### 暂时不用背的两个设置

- `InstancedPerActor` 让同一个 ASC 上这条授予记录的多次激活复用技能实例。
- `ServerOnly` 让技能逻辑在服务器端执行。单机游戏本地就有权威端，因此本例能在本地看到消息。多人客户端要显示提示还需要额外处理。

第一课只要能说清这三个动作就够了。**`GiveAbility` 让它学会，`TryActivateAbility` 请求施放，`EndAbility` 结束这一次。**

下一课可以沿用同一个技能，把 `TryActivateAbility` 从开局自动调用改为按键调用。相关概念可查阅 [Epic 的 UE 5.6 Gameplay Ability 说明](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/using-gameplay-abilities-in-unreal-engine?application_version=5.6)。
