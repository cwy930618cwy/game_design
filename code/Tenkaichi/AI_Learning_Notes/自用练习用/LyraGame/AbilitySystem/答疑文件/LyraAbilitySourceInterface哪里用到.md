# `LyraAbilitySourceInterface.h` 哪里用到

> 对应源码：`E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\`
> 这个文件定义一个**接口**：`ILyraAbilitySourceInterface`，两个纯虚函数——距离衰减、物理材质衰减。
> 一句话：**只有 1 个实现者（远程武器实例），只有 1 个调用者（伤害计算），中间靠 `FLyraGameplayEffectContext::AbilitySourceObject` 这个弱指针成员把它从技能传给伤害计算。**

---

## 一、全景图：谁用到谁

```text
  接口（只有声明，没代码）
    ILyraAbilitySourceInterface（LyraAbilitySourceInterface.h:20）
      ├─ GetDistanceAttenuation(...)        距离衰减
      └─ GetPhysicalMaterialAttenuation(...) 物理材质衰减
         ▲ 类声明继承接口 + override 填内容
         │
  实现类（唯一）：ULyraRangedWeaponInstance
      ├─ .h:20    class ... : public ULyraWeaponInstance, public ILyraAbilitySourceInterface
      ├─ .h:228   GetDistanceAttenuation override → .cpp:125-129（查 DistanceDamageFalloff 曲线）
      └─ .h:229   GetPhysicalMaterialAttenuation override → .cpp:131-146（按材质 Tags 查 MaterialDamageMultiplier 表）
         ▲ Cast 成接口指针存进上下文
         │
  搬运工：FLyraGameplayEffectContext::AbilitySourceObject（弱指针成员）
      ├─ 写入：LyraGameplayAbility.cpp:278-301 MakeEffectContext
      │        → :428-440 GetAbilitySource：GetSourceObject → Cast<ILyraAbilitySourceInterface>
      │        → :296 EffectContext->SetAbilitySource(...)
      ├─ 存：LyraGameplayEffectContext.cpp:48-52
      └─ 取：LyraGameplayEffectContext.cpp:54-57
         ▲ 伤害计算取出调用
         │
  调用方（唯一）：ULyraDamageExecution（LyraDamageExecution.cpp:116-131）
      ├─ :119  AbilitySource = TypedContext->GetAbilitySource()
      ├─ :123  AbilitySource->GetPhysicalMaterialAttenuation(...)   → 材质衰减
      ├─ :126  AbilitySource->GetDistanceAttenuation(...)           → 距离衰减
      └─ :131  DamageDone = BaseDamage × 距离衰减 × 材质衰减 × 交互允许倍率
```

---

## 二、用到它的地方就 4 个

| # | 文件 | 行 | 干什么 |
|---|---|---|---|
| 1 | `AbilitySystem\LyraAbilitySourceInterface.h` | `:33`、`:35` | 接口定义：两个纯虚函数 |
| 2 | `Weapons\LyraRangedWeaponInstance.h` / `.cpp` | `.h:20` / `.h:228-229` / `.cpp:125-146` | 唯一实现类 |
| 3 | `AbilitySystem\LyraGameplayEffectContext.h` / `.cpp` | `.h:68-70` / `.cpp:48-57` | 存接口指针的成员 `AbilitySourceObject` |
| 4 | `AbilitySystem\Executions\LyraDamageExecution.cpp` | `:119-126` | 唯一调用处 |

`LyraGameplayAbility.cpp`（`:278-301` / `:428-440`）负责在技能创建效果上下文时把来源对象 Cast 成接口指针写进去——算搬运链的起点。

---

## 三、第 1 处：接口长什么样（`LyraAbilitySourceInterface.h:33,35`）

```cpp
virtual float GetDistanceAttenuation(float Distance, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr) const = 0;
```

```cpp
virtual float GetPhysicalMaterialAttenuation(const UPhysicalMaterial* PhysicalMaterial, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr) const = 0;
```

- `GetDistanceAttenuation` = 算**距离衰减**：`Distance` 是来源到目标的距离（枪就是子弹飞过的距离），返回乘数，1.0 = 不衰减。
- `GetPhysicalMaterialAttenuation` = 算**物理材质衰减**：打在不同材质上伤害不同（比如防弹材料 0.4）。
- 末尾 `= 0`：纯虚，谁继承谁必须写这两个函数。
- 两个标签形参默认 `nullptr`：不是所有场景都关心标签，可以不传。

---

## 四、第 2 处：唯一实现者 —— 远程武器实例

`Weapons\LyraRangedWeaponInstance.h:20`（类声明就是「挂上钩」的那一行）：

```cpp
class ULyraRangedWeaponInstance : public ULyraWeaponInstance, public ILyraAbilitySourceInterface
```

- 第一个继承 `ULyraWeaponInstance` 是「武器实例」身份。
- 第二个继承 `ILyraAbilitySourceInterface` 才是「我是技能来源」——接口靠这一行挂上。
- 接口里是纯虚函数，继承了就必须把两个都写出来，不然这个类不能被创建。

同文件 `:228-229`（`override` 声明，签名和接口一字不差）：

```cpp
virtual float GetDistanceAttenuation(float Distance, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr) const override;
virtual float GetPhysicalMaterialAttenuation(const UPhysicalMaterial* PhysicalMaterial, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr) const override;
```

- `override` = 「我在重写基类（接口）里的同名虚函数」，写错签名编译器会报错。

`.cpp:125-129`（距离衰减，注意**签名行**）：

```cpp
float ULyraRangedWeaponInstance::GetDistanceAttenuation(float Distance, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags) const
{
	const FRichCurve* Curve = DistanceDamageFalloff.GetRichCurveConst();
	return Curve->HasAnyData() ? Curve->Eval(Distance) : 1.0f;
}
```

- 签名行 `float ULyraRangedWeaponInstance::GetDistanceAttenuation(...)` 说明这是那个类的函数——接口钩子在签名行，不在函数体。
- `DistanceDamageFalloff` 是武器资产里配的「伤害随距离衰减」曲线（`FRichCurve`）。
- 曲线有数据就按 `Distance` 求值；没配就返回 `1.0`（不衰减）。
- 函数体不需要提接口名字，它只负责「算多少」。

`.cpp:131-146`（物理材质衰减，节选）：

```cpp
float ULyraRangedWeaponInstance::GetPhysicalMaterialAttenuation(const UPhysicalMaterial* PhysicalMaterial, ...) const
{
	float CombinedMultiplier = 1.0f;
	if (const UPhysicalMaterialWithTags* PhysMatWithTags = Cast<const UPhysicalMaterialWithTags>(PhysicalMaterial))
	{
		for (const FGameplayTag MaterialTag : PhysMatWithTags->Tags)
		{
			if (const float* pTagMultiplier = MaterialDamageMultiplier.Find(MaterialTag))
			{
				CombinedMultiplier *= *pTagMultiplier;
			}
		}
	}
	return CombinedMultiplier;
}
```

- 只有 `UPhysicalMaterialWithTags`（带标签的物理材质，弱点那套）才处理。
- 遍历材质身上的每个标签（如 `Gameplay.Zone.WeakSpot`），按标签查武器自己的倍率表 `MaterialDamageMultiplier`。
- 多个标签的倍率**连乘**；默认 1.0。

---

## 五、第 3 处：谁把接口指针存起来 —— `FLyraGameplayEffectContext`

`AbilitySystem\LyraGameplayEffectContext.h:68-70`：

```cpp
UPROPERTY()
TWeakObjectPtr<const UObject> AbilitySourceObject;
```

- 这是「技能 → 伤害计算」的搬运工：一个弱指针成员，存的是 `UObject*`（实际指向 `ULyraRangedWeaponInstance`）。
- 用弱指针：武器销毁后不悬挂；注释写了 `NOT replicated currently`——目前不同步网络。

存 `.cpp:48-52`：

```cpp
void FLyraGameplayEffectContext::SetAbilitySource(const ILyraAbilitySourceInterface* InObject, float InSourceLevel)
{
	AbilitySourceObject = MakeWeakObjectPtr(Cast<const UObject>(InObject));
}
```

- 接口指针 Cast 回 `UObject*`，再转弱指针存。

取 `.cpp:54-57`：

```cpp
const ILyraAbilitySourceInterface* FLyraGameplayEffectContext::GetAbilitySource() const
{
	return Cast<ILyraAbilitySourceInterface>(AbilitySourceObject.Get());
}
```

- 弱指针拿出来再 Cast 回接口指针；没存/对象已销毁返回 `nullptr`。

**谁往里存**：技能创建效果上下文时 `LyraGameplayAbility.cpp:278-301` 的 `MakeEffectContext` 里调 `GetAbilitySource`：

```cpp
void ULyraGameplayAbility::GetAbilitySource(FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, float& OutSourceLevel, const ILyraAbilitySourceInterface*& OutAbilitySource, AActor*& OutEffectCauser) const
{
	...
	UObject* SourceObject = GetSourceObject(Handle, ActorInfo);

	OutAbilitySource = Cast<ILyraAbilitySourceInterface>(SourceObject);
}
```

- `GetSourceObject` 拿「授予技能时挂在 Spec 上的来源对象」（武器实例）。
- 这个对象是 `ULyraRangedWeaponInstance`，实现了接口 → `Cast` 成功；不是武器 → `Cast` 失败返回 `nullptr`。
- 回到 `MakeEffectContext` 的 `:296`：`EffectContext->SetAbilitySource(AbilitySource, SourceLevel);` 存进上下文。

---

## 六、第 4 处：唯一调用者 —— 伤害计算

`AbilitySystem\Executions\LyraDamageExecution.cpp:119-126`：

```cpp
if (const ILyraAbilitySourceInterface* AbilitySource = TypedContext->GetAbilitySource())
{
	if (const UPhysicalMaterial* PhysMat = TypedContext->GetPhysicalMaterial())
	{
		PhysicalMaterialAttenuation = AbilitySource->GetPhysicalMaterialAttenuation(PhysMat, SourceTags, TargetTags);
	}

	DistanceAttenuation = AbilitySource->GetDistanceAttenuation(Distance, SourceTags, TargetTags);
}
```

一步步看：

1. `TypedContext->GetAbilitySource()` —— 从效果上下文把第 3 处存的接口指针取出来。取不到（非武器技能）就整段跳过。
2. `TypedContext->GetPhysicalMaterial()` —— 从命中结果拿物理材质（打中什么材质）。没有命中就跳过材质衰减。
3. `AbilitySource->GetPhysicalMaterialAttenuation(...)` —— **虚函数调用**：接口指针不知道实际类型，靠虚表跳到 `ULyraRangedWeaponInstance::GetPhysicalMaterialAttenuation`（第 2 处 `.cpp:131`）。
4. `AbilitySource->GetDistanceAttenuation(...)` —— 同款，跳到 `.cpp:125`。

结果怎么用（`:131`）：

```cpp
const float DamageDone = FMath::Max(BaseDamage * DistanceAttenuation * PhysicalMaterialAttenuation * DamageInteractionAllowedMultiplier, 0.0f);
```

- 最终伤害 = **基础伤害 × 距离衰减 × 材质衰减 × 交互允许倍率**（友伤规则：0 或 1）。
- 两个衰减默认 1.0（`:117-118`）——没接口就不衰减。

---

## 七、一句话记住

> 武器实例 `ULyraRangedWeaponInstance` 实现了 `ILyraAbilitySourceInterface`（距离衰减查曲线、材质衰减查倍率表）
> → 技能 `MakeEffectContext` 时把它 Cast 成接口指针，存进 `FLyraGameplayEffectContext::AbilitySourceObject`
> → 伤害计算 `ULyraDamageExecution` 取出来调那两个虚函数，把两个乘数乘进伤害。

---

## 依据清单

- `Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.h:33,35` —— 两个纯虚函数
- `Source\LyraGame\Weapons\LyraRangedWeaponInstance.h:20,228-229`、`.cpp:125-146` —— 唯一实现
- `Source\LyraGame\AbilitySystem\LyraGameplayEffectContext.h:68-70`、`.cpp:48-57` —— 存 / 取
- `Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility.cpp:278-301,428-440` —— 找来源 + `MakeEffectContext` 写入
- `Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.cpp:119-131` —— 唯一调用
- 全量扫描：`Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 中除上述外 0 命中
- 还原工程 `Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.cpp:4` —— 目前只有自己的 cpp include

**相关**：`实现类怎么和接口挂上钩.md`（类声明 / override / 虚表跳转一步步讲）、`PhysicalMaterialWithTags总结_就是做弱点的.md`
