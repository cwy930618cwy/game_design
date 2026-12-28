# Gameplay Tags 到底干嘛用？从 Nexus 的 1、2、3 键到判断能不能放技能

> 适用项目为 Nexus，UE 5.6.1。第 1～3 节用现有工程就能练习。后面的火球术是教学示例，项目目前没有实现这个技能。

**Gameplay Tag 是一个有层级的名字，用来描述游戏里的对象、状态或行为。** 例如 `State.Alive` 表示存活，`State.Control.Stunned` 表示眩晕。游戏代码可以根据这些名字决定一次操作是否允许。

假设你按下火球术，角色明明活着，却被敌人打晕了。三个系统都需要知道这件事。

| 谁在读状态 | 查询到眩晕后要做什么 |
| --- | --- |
| 技能系统 | 拒绝这次施法 |
| UI | 把技能图标变灰，显示“眩晕中” |
| 动画系统 | 根据状态切换到受控动画 |

三个系统可以读取**同一个角色身上的同一个标签**。眩晕结束时，负责眩晕的逻辑移除它，其他系统再读取时就能看到新状态。**加标签只改变数据。** 禁止施法、刷新图标、播放动画都需要各自的代码或蓝图执行。

## 1. 先动手，按一遍 1 → 2 → 2 → 1 → 3 → 3

打开 `内容 → self → maps → MainMap`，点「播放」，在游戏画面内点一下，按键盘主键区的数字键。屏幕提示和「输出日志」都可以看，日志里搜索 `按1`、`按2` 或 `按3`。

以一个刚创建、标签为空的 `WBP_KeyInput` 为例，按下面顺序操作。表里是按当前源码推导出的预期结果。

| 按键 | 执行的操作 | 面板此时拥有的标签 | 你能看到什么 |
| --- | --- | --- | --- |
| `1` | 列出系统登记的标签 | 空 | 列表里已经有 `State.Alive` |
| `2` | 添加 `State.Alive` | `State.Alive` | 当前背包数量 1 |
| `2` | 再加一次相同标签 | `State.Alive` | 仍然是 1 |
| `1` | 再查系统列表 | `State.Alive` | 系统总数没有因按 2 而增加 |
| `3` | 移除 `State.Alive` | 空 | 当前背包数量 0 |
| `3` | 再移除一次 | 空 | 仍然是 0 |

这时再按 `1`，你仍然能找到 `State.Alive`。**按 3 移除的是这个面板当前拥有的标签，系统依旧认识这个名字。**

项目 2026-12-22 的一次运行日志里，按 `1` 的确打印过“系统标签总数 15”和 `State.Alive`。数字 15 只是当时的结果，插件和项目注册的标签变化后，总数也会变。当前代码用 `UE_LOG(LogTemp, Warning, ...)` 输出演示信息，所以这些打印显示为黄色。

## 2. 分清三件事，注册、持有、判断

用同一局游戏里的两名角色来理解。

```text
系统登记过的名字  State.Alive、State.Control.Stunned

角色 A 的标签     { State.Alive }
角色 B 的标签     { State.Alive, State.Control.Stunned }

同一条施法规则    要存活，并且没有眩晕
角色 A            通过
角色 B            拒绝
```

如果只问系统“有没有注册过眩晕”，A 和 B 得到的答案永远相同。要知道谁正处于眩晕，必须查**那名角色自己的容器**。

| 代码里的名字 | 表示什么 | 适合回答的问题 |
| --- | --- | --- |
| `UGameplayTagsManager` | 管理已注册标签及其层级的引擎对象 | 系统认识哪些名字？ |
| `FGameplayTag` | 单个标签值 | 这次要检查哪个状态？ |
| `FGameplayTagContainer` | 一组标签，可以加、删、查 | 当前对象拥有哪些状态？ |
| `FGameplayTagQuery` | 可组合、可配置的匹配条件 | 是否满足“全部具备、至少一个、一个都不能有”等组合规则？ |

如果你熟悉 JavaScript，可以先把容器想成一个 `Set`。常用的 `AddTag` 会去重。UE 还会识别父子层级，所以查一个父标签时可以匹配到子标签。

## 3. 逐行读懂 Nexus 现在的代码

这几个 C++ 文件都在 `Source/Nexus/GameplayAbilitySystem/GameplayTagsDemo/`。`Source/Nexus/Nexus.Build.cs` 已经列出了 `GameplayTags` 依赖，跟着现有示例学习不用改构建配置。

### 3.1 注册一个名字

`NexusGameplayTags.h` 在命名空间里声明变量，其他 C++ 文件包含这个头文件后，就知道该用哪个名字。

```cpp
namespace NexusGameplayTags
{
    NEXUS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Alive);
}
```

`NexusGameplayTags.cpp` 在同一个命名空间里定义它，模块加载时注册标签。

```cpp
namespace NexusGameplayTags
{
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Alive, "State.Alive", "存活状态");
}
```

| 写法 | 谁在用 |
| --- | --- |
| `State_Alive` | C++ 变量名，下划线方便写标识符 |
| `NexusGameplayTags::State_Alive` | 在命名空间外使用这个变量的完整写法 |
| `"State.Alive"` | UE 标签名，点号分隔层级，蓝图选择器里按这个名字找 |
| `"存活状态"` | 给开发者看的说明 |

严格说，宏定义的变量类型是 `FNativeGameplayTag`。它能转成 `FGameplayTag`，所以可以直接传给 `AddTag`。以后也可以在「编辑 → 项目设置 → Gameplay Tags → 管理 Gameplay 标签」里添加配置标签。已经用原生宏注册过的 `State.Alive` 不需要再注册一遍。

### 3.2 按 1 查的是登记表

`KeyInputWidget.cpp` 的 `OnPrintAllClicked()` 中有两行关键代码。

```cpp
FGameplayTagContainer AllTags;
UGameplayTagsManager::Get().RequestAllGameplayTags(AllTags, true);
```

`AllTags` 是这次调用临时创建的容器。`true` 表示只取明确登记的标签。比如只注册了 `State.Alive`，自动生成的父级 `State` 不会仅因为有这个子级就被单独列出。引擎、插件和项目明确登记的标签都可能出现在列表中。

### 3.3 按 2 和 3 改的是这个控件的成员变量

`KeyInputWidget.h` 第 20 行声明了 `FGameplayTagContainer OwnedTags;`。下面三行分别展示增加、查询和移除。项目已有增加和移除，查询这一行是补充示例。

```cpp
OwnedTags.AddTag(NexusGameplayTags::State_Alive);
const bool bAlive = OwnedTags.HasTagExact(NexusGameplayTags::State_Alive);
OwnedTags.RemoveTag(NexusGameplayTags::State_Alive);
```

执行第 2 行时，`bAlive` 是 `true`。执行第 3 行后，**重新调用** `HasTagExact` 才会得到 `false`。前面存进 `bAlive` 的值不会自己跟着变。

`AddTag` 对同一标签只保留一份。`RemoveTag` 成功移除时返回 `true`，没有找到时返回 `false`。`Num()` 数的是显式存入的标签个数，不会把自动匹配的父级再算进去。

### 3.4 为什么我按了 2，角色没有变化？

```text
MainMap 里引用的 WBP_KeyInput
    └─ UKeyInputWidget 实例 → 自己的 OwnedTags

WBP_TagPanel 的按钮
    └─ UTagPanelWidget 实例 → 另一个 OwnedTags

ANexusCharacterBase
    └─ 当前这份 C++ 基类还没有接入上述两个容器
```

两个控件都把变量取名为 `OwnedTags`，每个实例仍有自己的数据。按键盘 `2` 后，再去另一个按钮面板按“减标签”，它可能直接显示 0。即使把同一种控件创建两次，也会得到两份独立容器。

真正做战斗时，把角色状态放在角色、状态组件或 GAS 的能力系统组件里。键盘负责发起操作，技能和 UI 都查询同一份状态。这样重建 UI 时，角色身上的眩晕仍然存在。

## 4. 点号有什么用？一次看懂父子标签

假设你打算这样组织状态。

```text
State
├── Alive
├── Silenced
└── Control
    ├── Stunned
    └── Frozen
```

`State.Control.Stunned` 同时属于 `State.Control` 和 `State`。因此“有没有受到任意控制”和“有没有眩晕”可以用不同的查询来回答。

| 容器里明确加了什么 | 查询 | 结果 | 原因 |
| --- | --- | --- | --- |
| `State.Control.Stunned` | `HasTag(State.Control)` | 真 | 眩晕属于控制 |
| `State.Control.Stunned` | `HasTagExact(State.Control)` | 假 | 没有单独加入父标签 |
| `State.Control.Stunned` | `HasTagExact(State.Control.Stunned)` | 真 | 完整名字一致 |
| `State.Control` | `HasTag(State.Control.Stunned)` | 假 | 只知道受控，推不出具体是眩晕 |
| `State.Control.Frozen` | `HasTag(State.Control.Stunned)` | 假 | 冰冻和眩晕是同级标签 |

表中用点分名字简写查询。实际 C++ 参数要传标签值。下面只用项目已有的 `State.Alive` 演示，粘贴到已经包含 `NexusGameplayTags.h` 和 `GameplayTagContainer.h` 的函数体内即可。

```cpp
const FGameplayTag Alive = NexusGameplayTags::State_Alive;
const FGameplayTag State = Alive.RequestDirectParent();

FGameplayTagContainer Tags;
Tags.AddTag(Alive);

const bool bA = Tags.HasTag(State);       // true
const bool bB = Tags.HasTagExact(State);  // false
const bool bC = Alive.MatchesTag(State);  // true
const bool bD = State.MatchesTag(Alive);  // false
```

**方向记法**是拿“我实际拥有的具体标签”去匹配“你要求的类别”。`Tags.RemoveTag(State)` 只尝试删除显式的 `State`，不会连带删除 `State.Alive`。

| 想表达的规则 | 适合的方法 |
| --- | --- |
| 角色有某种状态吗？ | `HasTag` |
| 我只认这个完整名字 | `HasTagExact` |
| 禁止条件里面是否命中任意一个？ | `HasAny` |
| 必需条件是不是全部具备？ | `HasAll` |
| 两个单独的标签有没有从子到父的匹配关系？ | `MatchesTag` |
| 必须存活，且拥有法杖或法书，同时没有眩晕 | 可用 `FGameplayTagQuery` 组合 All、Any、No 条件，再用 `Tags.MatchesQuery(Query)` 判断 |

如果要求列表为空，`HasAll(空容器)` 返回真，因为没有缺少任何必需项。`HasAny(空容器)` 返回假，因为没有命中任何项。

## 5. 纯蓝图练习，只用现有的 State.Alive

想先看到结果，可以新建一个练习用 Actor 蓝图 `BP_TagPractice`，把它拖入测试关卡。这样不需要改现有的键盘面板。

1. 在蓝图中创建变量 `PracticeTags`，类型选 **Gameplay Tag Container**，默认留空。再创建一个 `AliveTag`，类型选 **Gameplay Tag**。编译后在默认值里选 `State.Alive`。
2. 在事件图里，从 `PracticeTags` 的 Get 引脚拖出，搜索 `Add Gameplay Tag`。把 `AliveTag` 接到 `Tag` 输入。用同一个容器创建 `Remove Gameplay Tag`。
3. 放两个 `Has Tag` 节点，容器均接 `PracticeTags`，标签都接 `AliveTag`，勾选 `Exact Match`。每个节点的布尔结果接到一个 `Print String`，如有需要先转换为字符串。
4. 按下图连接白色执行线。`Has Tag` 是纯查询节点，接到 `Print String` 的数据输入上即可。

```text
Event BeginPlay
    ↓
Add Gameplay Tag      容器 PracticeTags，标签 AliveTag
    ↓
Print String          读取 Has Tag 的结果，预期 true
    ↓
Remove Gameplay Tag   容器 PracticeTags，标签 AliveTag
    ↓
Print String          再查一次，预期 false
```

如果想让判断产生实际分支，把 `Has Tag` 的结果接到 `Branch` 的 `Condition`。真分支打印“允许施法”，假分支打印“未存活”。这里先只演示存活这个条件。

**注意变量来源。** `UTagPanelWidget` 的三个按钮方法有 `BlueprintCallable`，可从蓝图调用。现有的 `OwnedTags` 成员没有标注蓝图可读的 `UPROPERTY`，所以在蓝图里搜不到它的 Get 节点。上面的练习使用自己创建的 `PracticeTags`。

## 6. C++ 实战，写一条能复用的火球术规则

本节是可选扩展。假设火球术要求角色存活，并且眩晕或沉默时均不能释放。先只验证判断结果，不播放动画，也不扣蓝量。

### 第一步，在原来的命名空间中新增两个标签

保留已有的 `State_Alive`。在 `NexusGameplayTags.h` 的 `namespace NexusGameplayTags` 花括号内追加以下两行。

```cpp
NEXUS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Control_Stunned);
NEXUS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Silenced);
```

在 `NexusGameplayTags.cpp` 的同名命名空间内追加定义。

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Control_Stunned, "State.Control.Stunned", "眩晕");
UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Silenced, "State.Silenced", "沉默");
```

### 第二步，定义施法条件

在 `KeyInputWidget.cpp` 中所有 `#include` 之后、`UKeyInputWidget::NativeConstruct()` 之前添加下面的函数。它只读取传进来的容器，便于用不同角色的状态测试同一条规则。

```cpp
static bool CanCastFireball(const FGameplayTagContainer& States)
{
    using namespace NexusGameplayTags;

    FGameplayTagContainer Required;
    Required.AddTag(State_Alive);

    FGameplayTagContainer Blocked;
    Blocked.AddTag(State_Control_Stunned);
    Blocked.AddTag(State_Silenced);

    return States.HasAll(Required) && !States.HasAny(Blocked);
}
```

从左向右读最后一行。`HasAll(Required)` 检查所有必需项。`HasAny(Blocked)` 检查有没有命中任何禁止项。前面的 `!` 把结果取反，表示一个禁止项都不能有。`&&` 要求左右两边同时成立。

### 第三步，用现有按键跑一遍

把下面代码放进 `UKeyInputWidget::OnPrintAllClicked()` 函数末尾，也就是函数最后一个右花括号之前。保留原本打印标签列表的代码。这里用临时变量 `TestStates`，不会影响按 `2` 和 `3` 操作的 `OwnedTags`。

```cpp
using namespace NexusGameplayTags;
FGameplayTagContainer TestStates;

auto ShowResult = [&TestStates](const TCHAR* Step)
{
    UE_LOG(LogTemp, Display, TEXT("[Fireball] %s -> %s"),
        Step, CanCastFireball(TestStates) ? TEXT("允许") : TEXT("拒绝"));
};

ShowResult(TEXT("刚创建"));
TestStates.AddTag(State_Alive);
ShowResult(TEXT("存活"));
TestStates.AddTag(State_Control_Stunned);
ShowResult(TEXT("眩晕"));
TestStates.AddTag(State_Silenced);
TestStates.RemoveTag(State_Control_Stunned);
ShowResult(TEXT("眩晕已解除，仍沉默"));
TestStates.RemoveTag(State_Silenced);
ShowResult(TEXT("沉默也解除"));
```

新增原生标签后，关闭编辑器，编译 `NexusEditor` 的 Development Editor / Win64 配置，再打开 `MainMap` 播放。按 `1`，在输出日志搜索 `[Fireball]`。预期按以下顺序出现结果。

```text
[Fireball] 刚创建 -> 拒绝
[Fireball] 存活 -> 允许
[Fireball] 眩晕 -> 拒绝
[Fireball] 眩晕已解除，仍沉默 -> 拒绝
[Fireball] 沉默也解除 -> 允许
```

第四行最值得看。解除眩晕只移除了一个禁止项，沉默仍然存在。如果这里误用 `!States.HasAll(Blocked)`，只有同时眩晕和沉默才会被拦住，单独眩晕反而能施法。

**再做一个小实验。** 把 `FGameplayTagContainer TestStates;` 改成 `FGameplayTagContainer TestStates = OwnedTags;`。先按 `2` 再按 `1`，这次第一行就会变成“允许”。因为测试从当前控件的状态副本开始，后面修改副本仍然不会影响原容器。

## 7. 什么时候用标签，什么时候用别的数据？

| 需求 | 推荐表达 | 理由 |
| --- | --- | --- |
| 一个面板是否已经展开 | `bool bExpanded` | 局部开关，只有是和否 |
| 当前装备槽只能在主手、副手之间选一个 | 枚举 `enum` | 明确要求互斥 |
| 角色同时存活、燃烧、眩晕 | `FGameplayTagContainer` | 多个状态可并存，技能、UI、AI 都可以查 |
| 药水属于哪种物品 | 单个 `FGameplayTag`，如 `Item.Potion.Health` | 可按具体物品或上级类别检索 |
| 生命值剩 35，冷却还剩 1.8 秒 | 数值、计时器或 GAS 属性与效果 | 标签适合表达“正在冷却”，剩余时间要另外记录 |
| 临时用 Actor 自带的 Tags 搜场景对象 | Actor Tags（`FName` 数组） | 和 Gameplay Tags 分开存储，`Actor Has Tag` 不会读取 `OwnedTags` |

标签容器也不会自动维护互斥关系。比如同时添加 `State.Alive` 和 `State.Dead`，容器可以同时保留它们。死亡逻辑要主动移除存活状态，或把互斥状态交给更合适的数据结构统一管理。

**两个敌人分别施加眩晕怎么办？** 对普通容器调用两次 `AddTag(Stunned)` 仍只有一份。第一个效果结束就直接 `RemoveTag`，第二个效果会被提前解除。实际项目需要记录效果来源或计数，等最后一个来源结束后再移除标签。

## 8. 和 GAS 怎么配合？

Gameplay Tags 可以独立用。Nexus 现在的按键示例就是普通容器的增删。以后接入 Gameplay Ability System（GAS）时，可让能力系统组件（`AbilitySystemComponent`，简称 ASC）管理角色的能力和相关标签。

| 火球术需要表达什么 | GAS 里可以怎么配置 |
| --- | --- |
| 只有活着时能开始施法 | `Activation Required Tags` 填 `State.Alive` |
| 眩晕或沉默时不能开始施法 | `Activation Blocked Tags` 填 `State.Control.Stunned`、`State.Silenced` |
| 在施法期间让其他系统知道角色正在施法 | `Activation Owned Tags` 填 `State.Casting`，这个示例标签也需要事先注册 |

这几个属性读取或修改的是能力拥有者在 GAS 中的状态。即使控件里的 `OwnedTags` 已经有 `State.Alive`，ASC 也不会自动收到它。

再区分两个时机。**按键时已经眩晕**，阻止激活的条件可以拦下这次施法。**已经开始施法才被眩晕**，还要设计取消能力或中断施法的逻辑。只配置激活条件，不能保证正在执行的技能会被打断。

## 9. 出问题先查哪一层？

| 现象 | 先查这里 |
| --- | --- |
| 按 1 看不到新标签 | 看是否完成原生定义、重新编译并启动编辑器。只写头文件声明不够。若只找不到父级，检查 `RequestAllGameplayTags` 的第二个参数。 |
| 按 1 能看到，`HasTag` 却是 false | 确认是否对当前对象的容器执行了 `AddTag`，是否刚刚创建了另一个控件实例。 |
| 按 1、2、3 都没反应 | 检查是否在 `MainMap` 播放，游戏视口是否获得焦点。再看 `WBP_KeyInput` 是否创建并添加到视口，以及 `NativeConstruct` 执行时 `PC->InputComponent` 是否有效。屏幕提示在绑定条件之外，看到提示也不能保证绑定成功。 |
| 加了子标签，精确查父标签却返回假 | 需要匹配整个类别时用 `HasTag`，蓝图中取消勾选 `Exact Match`。 |
| 已有标签，技能仍能释放 | 检查真正执行技能的入口是否调用了判断函数，以及它读取的是控件、角色还是 ASC 的数据。 |

最后回到最初的问题。想知道**有哪些名字可用**，查管理器。想知道**这名角色现在是什么状态**，查角色持有的标签。想知道**他能不能施法**，把这些状态交给技能规则判断。

### 继续对照

- [为什么要 AddTag，能不能直接读取系统标签](./为什么要AddTag能不能直接读取系统标签.md)
- [TagPanelWidget 蓝图创建和按钮绑定教程](./TagPanelWidget蓝图创建和按钮绑定教程.md)
- [Epic 的 UE 5.6 Gameplay 标签说明](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/using-gameplay-tags-in-unreal-engine?application_version=5.6)涵盖注册、容器和组合查询。
- [Epic 的 UE 5.6 Gameplay Ability 说明](https://dev.epicgames.com/documentation/en-us/unreal-engine/using-gameplay-abilities-in-unreal-engine?application_version=5.6)列出了能力激活相关的标签属性。
