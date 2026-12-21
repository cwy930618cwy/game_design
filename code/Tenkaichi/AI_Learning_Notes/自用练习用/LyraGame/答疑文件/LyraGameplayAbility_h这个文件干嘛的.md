# `LyraGameplayAbility.h` 这个文件干嘛的

> 一句话：**Lyra 所有技能的基类**。GAS 给的是 `UGameplayAbility`，Lyra 在它上面加一层"自家规矩"——怎么触发、谁能同时放、额外消耗、失败提示、相机、弱点标签，全在这里统一管。
> 文件标了 `Abstract`，所以不能直接用，必须派生（蓝图技能也是它的子类）。

---

## 一、整个文件分四块

| 行号 | 块 | 干嘛的 |
|---|---|---|
| `1-31` | include + 前置声明 | 只声明用到的类指针，减少编译依赖 |
| `33-70` | 两个枚举 | 定义"怎么触发"和"跟别的技能什么关系" |
| `72-93` | 一个结构体 | 失败时播动画用的消息 |
| `95-219` | `ULyraGameplayAbility` 类 | 主体：接口 + 重写 + 属性 |

---

## 二、两个枚举（`:33-70`）

### `ELyraAbilityActivationPolicy`（:38-49）—— 什么时候尝试激活

| 值 | 意思 |
|---|---|
| `OnInputTriggered` | 输入触发时放一次（默认） |
| `WhileInputActive` | 按住输入期间一直尝试放 |
| `OnSpawn` | 技能授予给角色时自动尝试放 |

默认值在构造函数里定（`.cpp:44`）：`ActivationPolicy = OnInputTriggered`。

`OnSpawn` 那条路由 `TryActivateAbilityOnSpawn()`（`.cpp:442-465`）实现，由 `OnGiveAbility()`（`.cpp:180`）调用——技能一授予就试一次，还会判断本地/服务器该不该放。

### `ELyraAbilityActivationGroup`（:57-70）—— 跟别的技能怎么相处

| 值 | 意思 |
|---|---|
| `Independent` | 独立，谁也不影响（默认） |
| `Exclusive_Replaceable` | 独占，但可以被别的独占技能顶掉 |
| `Exclusive_Blocking` | 独占，挡住所有其他独占技能 |

默认 `Independent`（`.cpp:45`）。用途：

- `CanActivateAbility()`（`.cpp:150`）问 ASC `IsActivationGroupBlocked(ActivationGroup)`，被挡就塞 `Ability_ActivateFail_ActivationGroup` 失败标签——这就是之前那个失败标签的由来。
- `CanChangeActivationGroup()` / `ChangeActivationGroup()`（`.cpp:467-518`）允许技能运行中换组，换组时 ASC 里做移出/加入。

---

## 三、一个结构体（`:72-93`）

`FLyraAbilityMontageFailureMessage` = **技能放失败时"播个动画"的消息**：装了 PlayerController、AvatarActor、失败原因 `FailureTags`、要播的 `FailureMontage`。

注意别和 `FLyraAbilitySimpleFailureMessage` 搞混——后者在另一个文件 `LyraAbilitySimpleFailureMessage.h`，装的是"弹一句提示文字"。这里两个 TMap 属性分别对应这两种反馈。

---

## 四、类主体（`:95-219`）

### 1. 一堆便捷 getter（`:110-123`）

`GetLyraAbilitySystemComponentFromActorInfo()`、`GetLyraCharacterFromActorInfo()`、`GetHeroComponentFromActorInfo()`……全是从 `ActorInfo` 里取常用对象的语法糖，蓝图里也能调（`BlueprintCallable`）。

### 2. 失败处理（`:146-159`）

```cpp
void OnAbilityFailedToActivate(const FGameplayTagContainer& FailedReason) const
{
    NativeOnAbilityFailedToActivate(FailedReason);   // C++ 版
    ScriptOnAbilityFailedToActivate(FailedReason);  // 蓝图版
}
```

两个都调：C++ 版负责查表广播消息（`.cpp:102-134`），蓝图版留给技能蓝图自己写反馈。`IsDead`、`ActivationGroup` 那两个失败标签就是在这条链路上被消费的。

### 3. 重写的 GAS 虚函数（`:161-173`）

这是**整个文件最重的一块**，Lyra 在这些钩子里插入自己的逻辑：

| 函数 | 插入了什么 | 实现位置 |
|---|---|---|
| `CanActivateAbility` | 激活组互斥检查 → 塞失败标签 | `.cpp:136` |
| `DoesAbilitySatisfyTagRequirements` | 死亡特判 + 标签关系表扩展 | `.cpp:316` |
| `CheckCost` / `ApplyCost` | 遍历 `AdditionalCosts` 检查/扣费，支持"命中才扣" | `.cpp:202 / 224` |
| `MakeEffectContext` | 把技能来源、Instigator、SourceObject 塞进 GE 上下文 | `.cpp:278` |
| `ApplyAbilityTagsToGameplayEffectSpec` | **把命中的物理材质 Tags（弱点）加进 GE 的 TargetTags** | `.cpp:303` |
| `EndAbility` | 自动清掉技能相机模式 | `.cpp:195` |
| `OnGiveAbility` / `OnRemoveAbility` | 调蓝图事件 + 尝试 OnSpawn 激活 | `.cpp:174 / 183` |

其中 `ApplyAbilityTagsToGameplayEffectSpec` 就是之前 `PhysicalMaterialWithTags` 弱点链路的终点：射线命中 → 拿到带 Tags 的物理材质 → 把 `Gameplay.Zone.WeakSpot` 塞进 GE 的 TargetTags。

### 4. 蓝图事件（`:179-189`）

`K2_OnAbilityAdded`、`K2_OnAbilityRemoved`、`K2_OnPawnAvatarSet` —— 三个 `BlueprintImplementableEvent`，C++ 只负责在特定时机调，具体干什么交给技能蓝图。

### 5. 属性（`:191-218`）

| 属性 | 类型 | 配在哪 | 干嘛的 |
|---|---|---|---|
| `ActivationPolicy` | 枚举 | 技能蓝图 | 上面三种触发时机 |
| `ActivationGroup` | 枚举 | 技能蓝图 | 上面三种互斥关系 |
| `AdditionalCosts` | `TArray<ULyraAbilityCost*>` | 技能蓝图，`Instanced` | 额外消耗（可被替换、可命中才扣） |
| `FailureTagToUserFacingMessages` | `TMap<FGameplayTag, FText>` | 技能蓝图 Advanced | 失败标签 → 提示文字 |
| `FailureTagToAnimMontage` | `TMap<FGameplayTag, UAnimMontage*>` | 技能蓝图 Advanced | 失败标签 → 动画 |
| `bLogCancelation` | bool | 技能蓝图 Advanced | 取消时打日志（临时调试用） |
| `ActiveCameraMode` | `TSubclassOf<ULyraCameraMode>` | 运行时 | 当前技能设的相机模式 |

相机两个函数 `SetCameraMode` / `ClearCameraMode`（`.cpp:520-544`）是通过 `HeroComponent` 实现的，技能结束时自动清。

---

## 五、谁继承它（权威源 5.6 的 6 个直接子类）

```
ULyraGameplayAbility
  ├─ ULyraGameplayAbility_FromEquipment ── ULyraGameplayAbility_RangedWeapon（武器射击）
  ├─ ULyraGamePhaseAbility                 （阶段技能）
  ├─ ULyraGameplayAbility_Reset            （重置）
  ├─ ULyraGameplayAbility_Jump             （跳跃）
  ├─ ULyraGameplayAbility_Death            （死亡）
  └─ ULyraGameplayAbility_Interact         （交互）
```

**所有技能蓝图（GA_xxx）也是它的子类**——所以这个文件里配的属性，在每个技能蓝图的 Details 面板里都能看到。

---

## 六、一句话记住

> 这个文件 = **Lyra 技能的"总规矩"**：GAS 原生的技能只会"放/不放"，Lyra 这层加上了
> **什么时候放（Policy）、能不能一起放（Group）、额外花什么（AdditionalCosts）、放失败怎么反馈（两个 TMap）、相机怎么切（HeroComponent）、弱点标签怎么进 GE（ApplyAbilityTagsToGameplayEffectSpec）**。
> 所有技能都从它派生，改这里 = 改所有技能。

---

## 依据清单

- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.h:1-222` —— 本文件（枚举 / 结构体 / 类声明 / 属性）
- 权威源 5.6 `AbilitySystem\Abilities\LyraGameplayAbility.cpp:36-50` —— 构造函数默认值
- 同上 `.cpp:102-134,136-160,174-200,202-276,278-314,316-421,442-544` —— 各虚函数实现
- 权威源 5.6 `Equipment\LyraGameplayAbility_FromEquipment.h:18`、`Weapons\LyraGameplayAbility_RangedWeapon.h:47`、`AbilitySystem\Phases\LyraGamePhaseAbility.h:14`、`AbilitySystem\Abilities\LyraGameplayAbility_Reset.h:23`、`..._Jump.h:21`、`..._Death.h:22`、`Interaction\Abilities\LyraGameplayAbility_Interact.h:23` —— 子类

**相关**：`AbilityActivateFail_IsDead哪里调用哪里监听.md`（失败标签链路）、`AllBlockedTags从哪来.md`（标签来源）、`PhysicalMaterialWithTags总结_就是做弱点的.md`（弱点标签进 GE 的链路）
