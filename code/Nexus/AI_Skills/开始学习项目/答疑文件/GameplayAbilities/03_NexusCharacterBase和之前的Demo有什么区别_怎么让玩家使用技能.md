# 第 3 课 · 你写的 NexusCharacterBase 和之前的 Demo 有什么区别？

**你写的是一个能接入技能系统的角色基类。** 它给每个角色创建一份技能组件（ASC），在控制器接管角色时初始化组件，还允许外部代码通过接口拿到它。当前这两个文件里没有授予或激活具体技能，所以单独把角色拖进关卡，技能不会自动执行。

最容易看懂的办法是沿用上一课的踏板。**这次把踏板的目标从木桥换成你写的玩家角色，把技能从显现换成 Hello。** 玩家踩进去，屏幕左上角出现绿色的 `Hello, GAS!`。

[先看区别](#compare) · [读你写的代码](#character) · [先处理编译问题](#fix) · [跟着编辑器操作](#play) · [以后用作默认玩家](#default)

> 对照范围为你跟着视频写下的 [NexusCharacterBase.h](../../../../Source/Nexus/GameplayAbilitySystem/Characters/NexusCharacterBase.h)、[NexusCharacterBase.cpp](../../../../Source/Nexus/GameplayAbilitySystem/Characters/NexusCharacterBase.cpp) 和 Nexus 现有示例。没有视频原片，下面只讨论当前文件里的实现。行号按本次读到的源码标注。

<a id="compare"></a>

## 1. 四个例子分别做到了哪一步？

| 代码 | 谁创建 ASC | 什么时候初始化 | 谁负责施放技能 |
| --- | --- | --- | --- |
| [第 1 课 Hello](../../../../Source/Nexus/demo/GameplayAbilitiesDemo/HelloAbilityDemo.cpp) | 演示 Actor 的构造函数 | `BeginPlay` | Actor 自己授予并激活 `GA_Hello` |
| [单独的接口示例](../../../../Source/Nexus/demo/AbilitySystemInterfaceDemo/AbilitySystemInterfaceDemo.cpp) | 演示角色的构造函数 | `BeginPlay` 里通过接口取到组件后初始化 | 只演示取组件，没有授予技能 |
| [第 2 课木桥](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/InterfaceHelloDemo.cpp) | 在木桥蓝图里手动添加 | `PostInitializeComponents`，组件准备好时 | 踏板找到桥的 ASC，再请求激活所选技能 |
| **你的 `ANexusCharacterBase`** | **角色构造函数第 16 行** | **`PossessedBy` 和 `OnRep_PlayerState`** | **角色本身还没写这部分，可以继续由踏板触发** |

你的写法最接近**单独的接口示例**。它多考虑了控制器何时接管角色，以及联网时客户端何时拿到玩家状态。又因为你的角色和木桥都实现了 `IAbilitySystemInterface`，原来的踏板可以操作它们两个。

### 换了目标以后，哪些东西跟着变？

```text
上一课    玩家踩踏板 → 踏板问木桥要 ASC → 木桥的 ASC 激活显现技能 → 桥出现
这一课    玩家踩踏板 → 踏板问玩家要 ASC → 玩家的 ASC 激活 Hello  → 显示文字
```

[DemoAbilityTrigger.cpp 第 28～29 行](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/DemoAbilityTrigger.cpp) 仍然是相同的代码。

```cpp
const IAbilitySystemInterface* Target = Cast<IAbilitySystemInterface>(TargetActor.Get());
UAbilitySystemComponent* ASC = Target ? Target->GetAbilitySystemComponent() : nullptr;
```

把 `Target Actor` 选成玩家时，第 29 行就会调用你写的 `ANexusCharacterBase::GetAbilitySystemComponent()`。**你的第 86 行 `return AbilitySystemComponent;` 返回给踏板的正是这一行左边的 `ASC`。**

<a id="character"></a>

## 2. 按你写的代码看，角色做了什么？

### ① 构造函数第 16～18 行，每个角色自己带一份 ASC

```cpp
AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
AbilitySystemComponent->SetIsReplicated(true);
AbilitySystemComponent->SetReplicationMode(AscReplicationMode);
```

| 代码 | 传进去的值 | 实际含义 |
| --- | --- | --- |
| `CreateDefaultSubobject` | `UAbilitySystemComponent` 是组件类型，`TEXT("AbilitySystemComponent")` 是它在角色内部的名字 | 创建组件并把指针保存在角色成员变量里。两个角色各有各的组件 |
| `SetIsReplicated(true)` | `true` 开启组件复制 | 联机时，组件随参与网络复制的角色同步相应数据。角色是否复制和网络归属仍要正确设置 |
| `SetReplicationMode(AscReplicationMode)` | 取自头文件第 27 行，默认 `Mixed` | 控制客户端收到多少 [Gameplay Effect（技能效果）信息](https://dev.epicgames.com/documentation/unreal-engine/API/Plugins/GameplayAbilities/EGameplayEffectReplicationMode?lang=en-US)。拥有者获得较完整的信息，其他模拟代理获取精简信息 |

**是否又把技能写死了？** 这次 C++ 固定的是“这个角色一定带 ASC”。具体学哪招、几级、由谁触发，仍然可以交给编辑器配置。创建角色蓝图后，组件列表里已经有继承来的 ASC，**不要照着木桥教程再加一份**。

有一个配置细节值得留意。`AscReplicationMode` 虽然在头文件标了 `EditAnywhere`，但目前只在 C++ 构造函数里读取了一次。蓝图或关卡实例后来覆盖这个变量，不会自动再次调用组件的 `SetReplicationMode`。如果希望每个蓝图配置不同模式，可在 `PostInitializeComponents()` 中、`Super::PostInitializeComponents()` 之后把最终值应用给 ASC。单机练习先沿用 `Mixed` 即可。

### ② 第 63～81 行，为什么初始化写了两遍？

| 函数 | 谁在什么时候调用 | 传入的值 |
| --- | --- | --- |
| `PossessedBy(AController* NewController)` | 单机或服务器上，控制器接管这个角色时由 UE 调用 | `NewController` 是接管它的控制器，可以是玩家控制器，也可以是 AI 控制器 |
| `OnRep_PlayerState()` | 客户端收到这个 Pawn 的 `PlayerState` 引用复制更新时由 UE 回调 | 无入参，角色上的 `PlayerState` 已更新 |

两个函数都先调父类实现，再调用同一个 [InitAbilityActorInfo](https://dev.epicgames.com/documentation/unreal-engine/API/Plugins/GameplayAbilities/UAbilitySystemComponent/InitAbilityActorInfo?lang=en-US) 完成初始化。

```cpp
AbilitySystemComponent->InitAbilityActorInfo(this, this);
```

- 第一个 `this` 是 **OwnerActor**，逻辑上持有这套技能的角色。
- 第二个 `this` 是 **AvatarActor**，实际在关卡里施放技能的角色。
- 两个 `this` 都指向当前 `ANexusCharacterBase`。`NewController` 用来接管角色，本例没有把它当作技能持有者。

构造时，角色可能还没有控制器。接管后执行初始化，ASC 可以重新取得相关的控制器资料。联机时客户端有自己的角色副本，需要在本地刷新资料。**这是同一套初始化在不同时间、不同机器上执行。** 单机主要看 `PossessedBy`，不必等第二个回调。

特别注意，函数名里有 `PlayerState` 并不表示组件保存在 `PlayerState`。看第 16 行就知道，ASC 是角色自己创建的。角色销毁并重新生成后，新角色会得到一份新的 ASC，旧角色的技能记录需要重新授予或由项目另行恢复。

### ③ 第 84～87 行，接口只是返回现有组件

```cpp
UAbilitySystemComponent* ANexusCharacterBase::GetAbilitySystemComponent() const
{
    return AbilitySystemComponent;
}
```

木桥要调用 `FindComponentByClass`，因为它从蓝图里找组件。你的角色在构造函数中已经保存了组件指针，直接返回即可。调用者拿到的是同一份 ASC。

### ④ 角色移动和技能系统是两部分

第 21～37 行调整胶囊体、朝向、跳跃和移动参数。`MaxWalkSpeed = 500.f` 设置行走速度上限，`JumpZVelocity = 600.f` 设置起跳初速度。这些数值本身不会创建移动输入。你现在的 `SetupPlayerInputComponent` 只调用了父类实现，尚未在这里绑定 WASD、跳跃或技能键。第 4 节会沿用项目已有的第三人称蓝图。

<a id="fix"></a>

## 3. 先看这里，为什么编辑器里可能找不到新角色？

以下是对当前源码的静态阅读结果。**本篇只记录问题和处理建议，没有改动源文件，也没有运行编译。** 如果编辑器里已经能选到新类，可以先看第 4 节。若显示的是以前编译的版本，运行结果可能与当前源码不同。

| 位置 | 目前看到的内容 | 需要注意什么 |
| --- | --- | --- |
| [NexusCharacterBase.cpp](../../../../Source/Nexus/GameplayAbilitySystem/Characters/NexusCharacterBase.cpp) 第 23 行 | `bUserControlRotation = false;` | 当前角色没有声明这个成员，UE 5.6 的 Pawn 也没有这个统一开关。基类分别提供 `bUseControllerRotationYaw`、`bUseControllerRotationPitch` 和 `bUseControllerRotationRoll` 三个开关。没有自定义该成员时，这行会阻碍编译。 |
| 同一文件第 37 行 | `GetCharacterMovement()->MaxOutsideWaterDepth` | 本机 `UCharacterMovementComponent` 中找不到这个成员。先核对视频中想设置的属性。`MaxOutOfWaterStepHeight` 表示从水中跨出的最大台阶高度，和水深是两个概念。 |
| [NexusCharacterBase.h](../../../../Source/Nexus/GameplayAbilitySystem/Characters/NexusCharacterBase.h) 第 25～27 行 | `BlueprintReadWrite` 暴露 `EGameplayEffectReplicationMode` | 本机 UE 5.6.1 里该枚举标为 `UENUM()`。若 UnrealHeaderTool 提示蓝图不支持此类型，只要求在详情面板调整时，可保留 `EditAnywhere` 并去掉 `BlueprintReadWrite`。 |
| [旧 HelloAbilityDemo.h](../../../../Source/Nexus/demo/GameplayAbilitiesDemo/HelloAbilityDemo.h) 第 12～19 行 | `protected` 少了英文冒号，`UGA_Hello` 类里也没有声明构造函数和 `ActivateAbility` | [对应的 .cpp](../../../../Source/Nexus/demo/GameplayAbilitiesDemo/HelloAbilityDemo.cpp) 第 38、44 行已经定义了这两个函数。头文件需要有匹配声明。两个 Demo 和新角色都属于 Nexus 模块，旧文件的语法问题也会影响新角色的编译。 |

另一个问题只影响操作手感。第 24～26 行让角色跟随控制器的偏航、俯仰和翻滚，第 28 行又启用了朝移动方向旋转。**如果希望第三人称角色朝跑动方向转身**，常见配置是关闭这三项控制器旋转，开启 `Orient Rotation to Movement`。如果做瞄准类角色，再按需要保留偏航跟随。

<a id="play"></a>

## 4. 跟着点一遍，让玩家自己施放 Hello

这个练习以已经能在编辑器里找到 `NexusCharacterBase`、`DemoAbilityTrigger` 和 `GA_Hello` 为前提。下面按**单机、关卡中预先放好一个玩家**的方式操作，先不用更改项目默认 GameMode。

### 第一步，复制一个能走路的角色

1. 打开项目里现有的 `Content/ThirdPerson/Lvl_ThirdPerson`，也可以打开你平时用的 `Content/self/maps/MainMap`。在平地上练习更方便。
2. 按 `Ctrl + Space` 打开内容侧滑菜单，进入 **Content → ThirdPerson → Blueprints**。
3. 找到 `BP_ThirdPersonCharacter`，右键点「复制资产」（Duplicate），或者选中后按 `Ctrl + W`。把副本命名为 `BP_NexusPlayer`。
4. 双击打开**副本**。选择顶部「文件 → 重新指定蓝图父类」（[Reparent Blueprint](https://dev.epicgames.com/documentation/unreal-engine/menu-for-the-blueprints-visual-scripting-editor-in-unreal-engine)），搜索 `NexusCharacterBase`，选中它。列表里的 C++ 类名一般省略开头的 `A`。
5. 在蓝图编辑器中点击「编译」。展开左侧「组件」，应能看到继承来的 `AbilitySystemComponent`。保留这一份即可。确认原来的相机、模型和移动输入仍在，保存副本。

**为什么先复制？** 你现在的 C++ 基类没有配置玩家相机、外观或按键映射。沿用原来的第三人称蓝图，可以保留它已经配置的部分。若原蓝图依赖原父类的特有节点，改父类后需先处理副本里的报错，原资产不受影响。

### 第二步，指定玩家控制谁

1. 切回关卡窗口，把 `BP_NexusPlayer` 从内容浏览器拖到地面上方，胶囊底部贴近地面。
2. 在世界大纲中单击刚拖进去的角色，按 `F2`，命名为 **我的玩家**。
3. 在右侧「详情」搜索 `Auto Possess Player`（自动接管玩家），选择 **Player 0**。
4. 保证场景里只有这一个角色设为 Player 0。单人模式下点「播放」，确认能控制你放置的角色，按 `Esc` 停止播放。

这一步和你代码的联系最直接。玩家控制器接管“我的玩家”时，引擎调用 `PossessedBy`，第 69 行初始化这个角色自己的 ASC。

### 第三步，放置踏板并指定技能

如果上一课的踏板正在控制木桥，可以另放一个 `BP_Pad`。如果还没创建过，右键内容浏览器空白处，选择「蓝图类 → 所有类」，搜 `DemoAbilityTrigger` 作为父类，命名为 `BP_Pad`，再把它拖到玩家正前方。

在**世界大纲**里单击关卡中的踏板，右侧「详情 → Ability Demo」按下表设置。

| 字段 | 这次怎么点 |
| --- | --- |
| `Target Actor` | 点吸管，再点场景里的 **我的玩家**。也能在下拉列表里按名字选它 |
| `Ability Class` | 打开类下拉列表，搜 `Hello`，选 **GA_Hello** |
| `Ability Level` | 填 `1` |
| `Activate On Overlap` | 勾选 |

**只要选技能类，不需要把 `HelloAbilityDemo` 也拖进场景。** 它会在开局自动施放一次，容易让你分不清是哪一个对象触发了文字。

注意踏板里的两个变量。`OtherActor` 是走进盒子的对象，`TargetActor` 是你用吸管选中的对象。这个练习里两者恰好都是“我的玩家”，是因为你手动指定了同一个对象。当前踏板代码不会自动把施放目标改成踩上去的人。

### 第四步，播放并看结果

1. 保证玩家出生位置在触发盒外面。选择正常的单人「播放」，不要选「模拟」。
2. 玩家走进触发盒。预期屏幕左上角出现约 5 秒的绿色 `Hello, GAS!`。
3. 走出触发盒再进入，应该能再次触发。踏板会在这次施放结束后收回临时授予的技能，因此重新进入时可以再次临时授予。

```text
玩家被控制器接管
  └─ NexusCharacterBase.cpp 第 69 行，初始化玩家 ASC

玩家走进踏板
  ├─ DemoAbilityTrigger.cpp 第 29 行，向目标查询 ASC
  │    └─ NexusCharacterBase.cpp 第 86 行，返回玩家自己的 ASC
  ├─ DemoAbilityTrigger.cpp 第 36～48 行，查技能，缺少时临时授予
  ├─ DemoAbilityTrigger.cpp 第 59 行，请求激活
  │    └─ HelloAbilityDemo.cpp 第 44～65 行，执行 Hello 并结束
  └─ DemoAbilityTrigger.cpp 第 64 行，只收回本次临时授予的记录
```

| 碰到的情况 | 先看哪里 |
| --- | --- |
| 点播放后视角跑到另一个角色 | 世界大纲中检查是否有两个玩家角色，确认预放角色的 `Auto Possess Player` 是 `Player 0` |
| 能走路，踏板没反应 | 先看踏板的目标是否选成“我的玩家”，再检查目标蓝图父类、触发盒与玩家胶囊体的重叠设置 |
| 角色滑动或跟镜头一起歪头 | 在角色蓝图的类默认值里核对控制器的三个旋转开关和移动组件的朝向设置 |
| 刚播放就出现 Hello | 玩家是否一开始就在触发盒里？场景里是否还放着旧的 `HelloAbilityDemo`？ |

<a id="default"></a>

## 5. 以后想让每张地图都生成这个角色怎么办？

上面的练习把角色预先放在地图里，是为了让踏板吸管能选中它。正式使用时也可以让 GameMode 在运行时从 `PlayerStart` 生成角色。

项目的 `Config/DefaultEngine.ini` 把全局默认 GameMode 指向 `BP_ThirdPersonGameMode`。想先在单张练习地图切换，可以复制这个 GameMode 为 `BP_NexusGameMode`，在副本的「类默认值 → Default Pawn Class」中选择 `BP_NexusPlayer`，再在该地图「世界设置 → GameMode Override」里选择副本。其他地图仍用原配置。参见 [UE 的 GameMode 设置](https://dev.epicgames.com/documentation/unreal-engine/setting-up-a-game-mode-in-unreal-engine)。

**两种生成方式不要混用。** 改用 GameMode 生成角色后，不再依靠预放角色的 Player 0 设置。运行时生成的玩家在编辑关卡时还不存在，踏板吸管无法提前选到他。若需求变成“谁踩上去就给谁放技能”，需要让踏板从重叠事件的 `OtherActor` 取得目标。当前代码尚未实现这个分支。

最后区分一下两个目标。**想让角色能接受外部授予的技能**，用你现在写的接口和 ASC 即可。**想让角色出生就拥有固定技能、按键主动施放**，还要在权威端初始化后授予常驻技能，并将输入绑定到激活请求。当前这两个角色文件还没有实现后者。
