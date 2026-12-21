# `GA_Hero_Death.uasset` 分析

> 资产路径：`E:\ue5\LyraStarterGame5.6\LyraStarterGame\Content\Characters\Heroes\Abilities\GA_Hero_Death.uasset`
> 这是**英雄死亡的技能蓝图**。注意：它自己几乎不写逻辑，真正的死亡流程在 C++ 父类 `LyraGameplayAbility_Death` 里，蓝图只做"表现层"（相机、GameplayCue、等待时长）。

---

## 一、这个资产是什么（strings 实测）

从 uasset 里提取到的关键字符串：

| 提取到的内容 | 说明 |
|---|---|
| `Class'/Script/LyraGame.LyraGameplayAbility_Death'` | **父类**：C++ 的 `ULyraGameplayAbility_Death` |
| `Default__LyraGameplayAbility_Death` | 父类的 CDO（类默认对象） |
| `Ability.Type.Action`、`Ability.Type.StatusChange.Death` | 技能自身打的 AbilityTags |
| `K2_ActivateAbilityFromEvent` | 蓝图重写的"从事件激活"事件 |
| `K2_EndAbility` | 蓝图重写的"技能结束"事件 |
| `/Game/Characters/Cameras/CM_ThirdPerson_Death` | 死亡相机模式（变量注释写的是 `Death Camera Mode`） |
| `GameplayCue.Character.Death` | 死亡时播的 GameplayCue |
| `K2_ExecuteGameplayCueWithParams`、`MakeGameplayCueParameters` | 蓝图节点：执行带参数的 GameplayCue |
| `WaitDelay`、`OnFinish` | 蓝图节点：延迟等待（olon 注释见下） |
| `Duration` 变量 | 注释原文："How long the Hero should remain in the Dying (Ragdoll) state before calling DeathFinished on the HealthComponent and cleaning up the actor." |

**结论**：父类是 C++ 的 `LyraGameplayAbility_Death`，蓝图里就干了三件事——**设死亡相机、播死亡 Cue、等一段时间再结束**。

---

## 二、C++ 父类干了什么（`LyraGameplayAbility_Death.h/.cpp`）

### 构造函数（`.cpp:14-30`）

```cpp
InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
bAutoStartDeath = true;

// 给 CDO 注册触发器：收到 GameplayEvent.Death 就自动激活这个技能
FAbilityTriggerData TriggerData;
TriggerData.TriggerTag = LyraGameplayTags::GameplayEvent_Death;
TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
AbilityTriggers.Add(TriggerData);
```

### 激活时（`.cpp:32-57`）

```cpp
// 1. 取消所有正在跑的技能，但放过带 Ability.Behavior.SurvivesDeath 的
FGameplayTagContainer AbilityTypesToIgnore;
AbilityTypesToIgnore.AddTag(LyraGameplayTags::Ability_Behavior_SurvivesDeath);
LyraASC->CancelAbilities(nullptr, &AbilityTypesToIgnore, this);

// 2. 死亡技能自己不许被取消
SetCanBeCanceled(false);

// 3. 切到 Exclusive_Blocking 组，挡住其他独占技能
ChangeActivationGroup(ELyraAbilityActivationGroup::Exclusive_Blocking);

// 4. 自动开始死亡
if (bAutoStartDeath) StartDeath();
```

### 结束时（`.cpp:59-68`）

```cpp
FinishDeath();   // 兜底：就算蓝图忘了调，也会收尾
```

`StartDeath()` / `FinishDeath()`（`.cpp:70-90`）就是去调 `HealthComponent` 的同名函数，把死亡状态机往前推。

---

## 三、完整死亡链路（谁触发它）

```
受到致命伤害
  → HealthComponent::HandleOutOfHealth()        [LyraHealthComponent.cpp:148]
  → 发 GameplayEvent.Death（服务器）             [:153-166]
  → ASC.HandleGameplayEvent
  → 命中 GA_Hero_Death 的 AbilityTriggers        （C++ 构造函数注册）
  → 自动激活技能
  → C++ 父类 ActivateAbility：
      取消其他技能（放过 SurvivesDeath）
      → 不可取消 + 切 Exclusive_Blocking
      → StartDeath() → HealthComponent 状态 NotDead → DeathStarted
  → 蓝图 K2_ActivateAbilityFromEvent：
      设死亡相机 CM_ThirdPerson_Death
      → 播 GameplayCue.Character.Death
      → WaitDelay(Duration) 等尸体/布娃娃
  → 蓝图 K2_EndAbility
  → C++ 父类 EndAbility → FinishDeath()
  → HealthComponent 状态 DeathStarted → DeathFinished
```

**状态机**（`LyraHealthComponent.cpp:235-277`）：

| 状态 | 打上的 tag | 事件 |
|---|---|---|
| `NotDead` | — | — |
| `DeathStarted` | `Status.Death.Dying`（`:246`） | `OnDeathStarted.Broadcast` |
| `DeathFinished` | `Status.Death.Dead`（`:268`） | `OnDeathFinished.Broadcast` |

三个标签定义在 `LyraGameplayTags.cpp:44-46`：`Status.Death` / `Status.Death.Dying` / `Status.Death.Dead`。之前讲的 `Ability_ActivateFail_IsDead` 特判用的就是 `Status_Death`（`:44`，父标签），Dying/Dead 都是它的子标签。

---

## 四、蓝图和 C++ 的分工（重点）

| 谁 | 干什么 |
|---|---|
| **C++ 父类** `ULyraGameplayAbility_Death` | 自动触发、取消技能、互斥组、开关死亡状态机（逻辑） |
| **蓝图** `GA_Hero_Death` | 死亡相机、播 Cue、等多久（表现） |

这种分层是 Lyra 的惯用套路：**C++ 写不可变的规则，蓝图留给美术/策划调表现参数**。所以你打开这个蓝图，看不到"怎么死"的逻辑，只看到相机、Cue、Duration。

---

## 五、一句话记住

> `GA_Hero_Death` = **死亡技能蓝图**：父类 C++ 负责"收到死亡事件 → 取消技能 → 推死亡状态机"，蓝图只负责"死亡相机 + 死亡 Cue + 等多久再收尾"。

---

## 依据清单

- 资产 `Content\Characters\Heroes\Abilities\GA_Hero_Death.uasset` —— strings 提取的父类、标签、相机、Cue、Duration 注释
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility_Death.h:21-48` —— 父类声明
- 同上 `.cpp:14-30,32-57,59-68,70-90` —— 构造函数、激活、结束、StartDeath/FinishDeath
- 权威源 5.6 `Character\LyraHealthComponent.cpp:148-167` —— 发 `GameplayEvent.Death`
- 同上 `.cpp:235-277` —— 死亡状态机 + 打 `Status.Death.Dying/Dead`
- 权威源 5.6 `LyraGameplayTags.cpp:32,44-46` —— 死亡事件与状态标签定义
- 权威源 5.6 `Config\DefaultGameplayTags.ini:43` —— `GameplayCue.Character.Death` 注册

**相关**：`AbilityActivateFail_IsDead哪里调用哪里监听.md`（`Status_Death` 怎么触发失败标签）、`LyraGameplayAbility_h这个文件干嘛的.md`（技能基类总览）
