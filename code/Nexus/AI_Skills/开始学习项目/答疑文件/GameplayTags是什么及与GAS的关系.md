# GameplayTags 是什么，跟 GameplayAbilities 有什么关系

> 记录时间：2026-12-22
> 对应代码：`Nexus.Build.cs:13`
> `PrivateDependencyModuleNames.AddRange(new string[] { "GameplayAbilities", "GameplayTags" });`

## 一、一句话回答

**GameplayTags 是 UE 内置的一套「层级化标签系统」**，让你用 `State.Dead`、`Ability.Fire`、`Input.Move` 这种点分字符串给游戏对象打标记，用来替代大量布尔变量和枚举判断。

它和 GameplayAbilities 是**两个独立模块**：

- GameplayTags 不依赖 GAS，可以单独使用（比如输入映射、状态标记）
- GAS 重度依赖 GameplayTags，内部到处都在用 Tag

## 二、GameplayTags 是什么

### 2.1 定位

它不是插件，而是**引擎核心运行时模块**，位置在：

```text
D:\ue5\Epic Games\UE_5.6\Engine\Source\Runtime\GameplayTags\
├─ Classes/
│  ├─ GameplayTagContainer.h        标签容器 FGameplayTagContainer
│  ├─ GameplayTagsManager.h         标签管理器 UGameplayTagsManager
│  ├─ GameplayTagsSettings.h        标签设置
│  ├─ GameplayTagAssetInterface.h   标签资产接口 IGameplayTagAssetInterface
│  └─ BlueprintGameplayTagLibrary.h 蓝图函数库
└─ Public/
   ├─ GameplayTags.h                核心类型 FGameplayTag / FGameplayTagQuery
   ├─ NativeGameplayTags.h          原生标签声明宏（UE5 推荐）
   └─ GameplayTagNetSerializer.h    网络序列化
```

### 2.2 标签长什么样

标签是**点分层级的名字**，类似域名或文件路径：

```text
State.Dead
State.Stunned
State.Invincible
Ability.Fire
Ability.Ice
Ability.Fire.Enhanced
Input.Move
Input.Jump
Damage.Physical
Damage.Fire
```

层级关系的意义：`Ability.Fire.Enhanced` 同时拥有 `Ability.Fire` 和 `Ability` 两个父标签，所以查「是不是 Fire 系」时不用精确匹配。

### 2.3 它解决什么问题

传统写法里，你会写一堆布尔变量：

```cpp
bool bIsDead;
bool bIsStunned;
bool bIsInvincible;
bool bIsOnFire;
...
```

状态一多就爆炸，而且组合状态难以表达。GameplayTags 用一套统一的标签容器替代它们：

```cpp
FGameplayTagContainer Tags;
Tags.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Stunned")));
if (Tags.HasTag(FName("State.Dead"))) { ... }
```

## 三、怎么定义和使用标签

### 3.1 配置方式

在 `Config/DefaultGameplayTags.ini` 里注册：

```ini
[/Script/GameplayTags.GameplayTagsSettings]
+GameplayTagList=(Tag="State.Dead",Comment="死亡状态")
+GameplayTagList=(Tag="Ability.Fire",Comment="火系技能")
```

### 3.2 C++ 原生方式（UE5 推荐）

用 `NativeGameplayTags.h` 的宏，编译期检查、无需配 ini：

```cpp
// 头文件
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_State_Dead);

// 源文件
UE_DEFINE_GAMEPLAY_TAG(TAG_State_Dead, "State.Dead");
```

### 3.3 常用操作

```cpp
FGameplayTag Tag = FGameplayTag::RequestGameplayTag(FName("State.Dead"));
bool bHas = Tags.HasTag(Tag);                    // 精确匹配
bool bHasChild = Tags.HasTag(FName("Ability"));   // 层级匹配（父标签也算）
Tags.AddTag(Tag);
Tags.RemoveTag(Tag);
```

## 四、跟 GameplayAbilities 的关系

### 4.1 本质：两个独立模块

- `GameplayTags` 是引擎核心模块，不依赖 GAS
- `GameplayAbilities` 是引擎插件模块，**Public 依赖** `GameplayTags`（见引擎 `GameplayAbilities.Build.cs:18`）

依赖方向是单向的：

```text
GameplayAbilities  ──依赖──▶  GameplayTags
GameplayTags       ──不依赖──▶  GameplayAbilities
```

### 4.2 GAS 内部到处用 Tag

| GAS 概念 | Tag 的用途 |
| --- | --- |
| `UGameplayAbility` | `AbilityTags`、`BlockAbilitiesWithTag`、`CancelAbilitiesWithTag`、`ActivationOwnedTags` |
| `UGameplayEffect` | `GrantedTags`、`RequireTags`、`IgnoreTags`（施加/免疫条件） |
| `UGameplayCue` | 用 Tag 标识要播放哪个表现 |
| `UAttributeSet` | 属性用 Tag 标识类型 |
| `UAbilitySystemComponent` | 实现 `IGameplayTagAssetInterface`，对外暴露 Tag 容器 |

可以这样说：**GAS 把 GameplayTags 当作自己的「通用语言」**，技能之间能不能共存、效果能不能生效、该播什么表现，全靠 Tag 描述。

### 4.3 但 GameplayTags 不依附于 GAS

不用 GAS 也能用 Tag。Lyra 里典型的非 GAS 用法：

- 输入配置 `InputConfig` 用 `FGameplayTag` 映射 `InputAction`，把输入和具体动作解耦
- 用 `State.*` 标签标记角色状态，UI 或 AI 直接查 Tag
- 装备、物品的类型标记

## 五、为什么 `Build.cs` 里要单独加 `GameplayTags`

用户的疑问可能是：GAS 已经 Public 依赖 GameplayTags 了，为什么还要单独写？

```csharp
PrivateDependencyModuleNames.AddRange(new string[] { "GameplayAbilities", "GameplayTags" });
```

原因：

1. **显式声明是最佳实践**：只要你的 C++ 代码直接 `include "GameplayTags.h"` 或直接使用 `FGameplayTag`，就应该显式加上依赖，不要依赖传递来的「隐形依赖」。
2. **UHT 生成代码需要明确依赖**：`UPROPERTY` 里出现 `FGameplayTag` / `FGameplayTagContainer` 时，UHT 生成的代码也要能找到这些类型，显式依赖更稳妥。
3. **解耦**：如果哪天你不再用 GAS，但还在用 Tag，显式依赖让模块关系清晰。

注意：虽然 GAS 的 Public 依赖会传递，理论上不写也能编译，但**不推荐依赖这种传递**。

## 六、常见误区

- GameplayTags 不是 GAS 的一部分，它是独立模块，只是被 GAS 大量使用
- Tag 不是字符串比较，`FGameplayTag` 内部用 `FName` + 索引，有层级语义，比裸字符串高效且安全
- 别用一堆 `bool` 表示状态，Tag 容器更适合组合状态
- 标签要先注册（ini 或 `UE_DEFINE_GAMEPLAY_TAG`），否则 `RequestGameplayTag` 拿不到有效标签

## 七、和当前 Nexus 项目的关系

- `.uproject` 没启用 GameplayTags 插件——因为它是引擎核心模块，默认就存在，不需要在插件列表里启用
- `Nexus.Build.cs:13` 同时依赖 `GameplayAbilities` 和 `GameplayTags`，说明接下来要写的代码会直接用 Tag
- 下一步新建 GAS 角色/能力类时，大概率会用到 `AbilityTags`、`GrantedTags` 等，这个依赖是必要的

## 八、一句话总结

**GameplayTags ＝ 一套层级化标签系统，相当于给游戏对象贴「状态便利贴」；GAS ＝ 用这套标签系统作为通用语言的能力框架。两者独立，但 GAS 离不开 Tag。**

---

*本文件记录的是 2026-12-22 的概念说明。*
