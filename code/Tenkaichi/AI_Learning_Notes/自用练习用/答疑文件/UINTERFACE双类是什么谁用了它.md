# UINTERFACE 双类是什么、谁用了它（举例）

> 疑问来源：`LyraAbilitySourceInterface.h:23-32`
> ```cpp
> // 声明这是一个 UINTERFACE；空括号表示不额外加说明符
> UINTERFACE()
> // ★ U 开头的壳类：唯一作用是给 UHT 一个地方生成反射数据，本身不承载虚函数
> // ★ 必须继承 UInterface
> class ULyraAbilitySourceInterface : public UInterface
> {
> 	// ★ U 类专用宏；写成 GENERATED_BODY() 或 GENERATED_IINTERFACE_BODY() 都编译报错
> 	GENERATED_UINTERFACE_BODY()
> };
> ```
>
> **结论先行**：UE 的接口是**两个类配对**——`U` 开头的**空壳**（给反射系统用）+ `I` 开头的**真接口**（放纯虚函数）。你要实现的、要 `Cast` 的、要调用的，全是 `I` 那个；`U` 那个你几乎永远不碰。
>
> **这个接口用在哪里**：远程武器的"伤害衰减"——**距离越远伤害越低**、**打在不同物理材质上伤害不同**。实现它的是 `ULyraRangedWeaponInstance`（远程武器），调用它的是 `LyraDamageExecution`（伤害计算公式）。

---

## 一、U/I 双类到底是什么

### 1.1 同一个文件里有两个类

```cpp
// ① U 开头的壳（你圈的那段）
UINTERFACE()
class ULyraAbilitySourceInterface : public UInterface
{
	GENERATED_UINTERFACE_BODY()
};          // ← 空的！没有任何函数

// ② I 开头的本体（真正的接口，第 35-58 行）
class ILyraAbilitySourceInterface
{
	GENERATED_IINTERFACE_BODY()

	virtual float GetDistanceAttenuation(float Distance, ...) const = 0;
	virtual float GetPhysicalMaterialAttenuation(const UPhysicalMaterial*, ...) const = 0;
};
```

| | `ULyraAbilitySourceInterface` | `ILyraAbilitySourceInterface` |
|---|---|---|
| 前缀 | `U` | `I` |
| 继承 | `UInterface` | 什么都不继承 |
| 内容 | **空的**（只有宏） | 两个纯虚函数 |
| 谁用 | **UHT / 引擎反射系统** | **你写代码时** |
| 能不能实例化 | 引擎内部用 | 不能（有纯虚函数） |
| 你平时碰它吗 | ❌ 几乎不碰 | ✅ 实现/转换/调用都用它 |

### 1.2 为什么非要两个类

**原因**：UE 的反射系统（`UHT`）只认 `U` 开头的类——它需要一个 `UClass` 对象来记录"这个接口存在、叫什么名字"。但 C++ 的多重继承里，`UObject` 体系的东西不能随便混进普通类。

于是 Epic 的方案是：

```
ULyraAbilitySourceInterface（U 壳）  → 只给 UHT 生成反射数据
        ↕ 引擎自动关联（同名，只差首字母）
ILyraAbilitySourceInterface（I 本体） → 纯 C++ 接口，放纯虚函数
```

`Cast<ILyraAbilitySourceInterface>(SourceObject)` 能工作，就是靠这个关联——引擎把 U 壳的反射信息映射到 I 接口。

### 1.3 两个 GENERATED 宏为什么不能换

引擎 `ObjectMacros.h:732-735`：

```cpp
#define GENERATED_USTRUCT_BODY(...) GENERATED_BODY()
#define GENERATED_UCLASS_BODY(...) GENERATED_BODY_LEGACY()
#define GENERATED_UINTERFACE_BODY(...) GENERATED_BODY_LEGACY()   // U 壳用
#define GENERATED_IINTERFACE_BODY(...) GENERATED_BODY_LEGACY()   // I 本体用
```

虽然这版引擎里两个都展开成 `GENERATED_BODY_LEGACY()`，但**语义上分工明确**——UHT 会检查你有没有用对宏，用错了（比如在 U 壳里写 `GENERATED_BODY()`）会报错。照 Lyra 写法抄就行。

---

## 二、这个接口的两个纯虚函数是什么

```cpp
// 计算"距离衰减"的乘数
virtual float GetDistanceAttenuation(float Distance, ...) const = 0;

// 计算"物理材质衰减"的乘数
virtual float GetPhysicalMaterialAttenuation(const UPhysicalMaterial*, ...) const = 0;
```

**白话**：任何"技能伤害来源"（比如一把枪）都要回答两个问题：

1. **打远了伤害打几折？**——`GetDistanceAttenuation(距离)` 返回乘数（1.0 = 不衰减，0.5 = 伤害减半）
2. **打在不同材质上伤害打几折？**——`GetPhysicalMaterialAttenuation(材质)`（比如防弹材料返回 0.4）

`= 0` 是**纯虚函数**——接口只规定"你必须有这两个函数"，不提供实现；**谁实现这个接口，谁自己写函数体**。

---

## 三、谁实现了它（举例①：远程武器）

`LyraRangedWeaponInstance.h:19-20,227-230`：

```cpp
// 远程武器类：既是武器，又实现了这个接口
UCLASS()
class ULyraRangedWeaponInstance : public ULyraWeaponInstance, public ILyraAbilitySourceInterface
{
	GENERATED_BODY()
	...
	//~ILyraAbilitySourceInterface interface
	virtual float GetDistanceAttenuation(float Distance, ...) const override;
	virtual float GetPhysicalMaterialAttenuation(const UPhysicalMaterial*, ...) const override;
};
```

**注意多重继承**：`public ULyraWeaponInstance, public ILyraAbilitySourceInterface` —— 一把远程武器"是一个武器"同时"是一个技能来源"。

实现（`.cpp` 里）会根据武器自己的曲线资源算衰减：距离越远乘数越小（比如超过有效射程衰减到 0.2）。

---

## 四、谁把它塞进伤害上下文（举例②：技能）

`LyraGameplayAbility.cpp:428-440`：

```cpp
void ULyraGameplayAbility::GetAbilitySource(...) const
{
	OutAbilitySource = nullptr;
	// ★ 关键：从"技能来源对象"转成这个接口
	UObject* SourceObject = GetSourceObject(Handle, ActorInfo);
	OutAbilitySource = Cast<ILyraAbilitySourceInterface>(SourceObject);
}
```

技能（开火）知道自己是被谁赋予的——`GetSourceObject` 拿到的就是"那把枪"（`ULyraRangedWeaponInstance`）。用 `Cast<ILyraAbilitySourceInterface>` 转成接口指针，看看枪有没有实现这个接口。

然后（`LyraGameplayAbility.cpp:296`）：

```cpp
EffectContext->SetAbilitySource(AbilitySource, SourceLevel);
```

把接口指针存进 `FLyraGameplayEffectContext`（GE 上下文）——相当于给伤害计算"附上来源信息"。

`LyraGameplayEffectContext.cpp:48-57`：

```cpp
void FLyraGameplayEffectContext::SetAbilitySource(const ILyraAbilitySourceInterface* InObject, float InSourceLevel)
{
	AbilitySourceObject = MakeWeakObjectPtr(Cast<const UObject>(InObject));   // 转回 UObject 存弱引用
}

const ILyraAbilitySourceInterface* FLyraGameplayEffectContext::GetAbilitySource() const
{
	return Cast<ILyraAbilitySourceInterface>(AbilitySourceObject.Get());      // 用的时候再转回来
}
```

**这里有个来回转换**：`ILyra...*` → `UObject*` 存起来 → 用的时候 `UObject*` → `ILyra...*`。靠的就是 U/I 双类的关联机制。

---

## 五、谁最终调用它（举例③：伤害计算公式）

`LyraDamageExecution.cpp:116-131`：

```cpp
// 应用技能来源修正
float PhysicalMaterialAttenuation = 1.0f;
float DistanceAttenuation = 1.0f;

// ★ 从上下文里拿出来源接口
if (const ILyraAbilitySourceInterface* AbilitySource = TypedContext->GetAbilitySource())
{
	// 物理材质衰减：打在防弹材料上可能只有 0.4 倍
	if (const UPhysicalMaterial* PhysMat = TypedContext->GetPhysicalMaterial())
	{
		PhysicalMaterialAttenuation = AbilitySource->GetPhysicalMaterialAttenuation(PhysMat, SourceTags, TargetTags);
	}

	// 距离衰减：远距离伤害降低
	DistanceAttenuation = AbilitySource->GetDistanceAttenuation(Distance, SourceTags, TargetTags);
}

// 最终伤害 = 基础伤害 × 距离衰减 × 材质衰减 × 队伍关系
const float DamageDone = FMath::Max(
	BaseDamage * DistanceAttenuation * PhysicalMaterialAttenuation * DamageInteractionAllowedMultiplier, 0.0f);
```

**这就是整个接口的 payoff**：伤害计算公式**不需要知道"来源是一把枪、一个技能、还是一个陷阱"**——只要它实现了这个接口，就统一调那两个函数拿衰减乘数。

---

## 六、完整链路一张图

```
① 定义接口（你问的文件）
   U 壳：ULyraAbilitySourceInterface  → 给 UHT 反射用
   I 本体：ILyraAbilitySourceInterface → 两个纯虚函数

② 实现接口（远程武器）
   ULyraRangedWeaponInstance : public ILyraAbilitySourceInterface
      └─ 实现 GetDistanceAttenuation / GetPhysicalMaterialAttenuation
         （根据武器曲线算：远了伤害低，防弹材质伤害低）

③ 技能开火时（LyraGameplayAbility）
   GetSourceObject → 拿到"那把枪"
   Cast<ILyraAbilitySourceInterface>(枪) → 接口指针
   EffectContext->SetAbilitySource(接口) → 存进 GE 上下文

④ 伤害计算时（LyraDamageExecution）
   Context->GetAbilitySource() → 拿回接口
   → GetDistanceAttenuation(距离)
   → GetPhysicalMaterialAttenuation(材质)
   → 最终伤害 = 基础伤害 × 两个衰减 × 队伍系数
```

---

## 七、为什么要这样设计（接口的价值）

**不用接口的世界**（假如没有它）：

```cpp
// 伤害计算里要判断来源到底是什么类型
if ( weapon ) { ... 枪的衰减算法 ... }
else if ( ability ) { ... 技能衰减算法 ... }
else if ( trap ) { ... 陷阱衰减算法 ... }
```

每加一种新来源，都要回来改伤害计算公式——违反"开闭原则"。

**用接口的世界**（Lyra 的做法）：

```cpp
// 伤害计算只认接口，不认具体类型
if (AbilitySource)
{
	DistanceAttenuation = AbilitySource->GetDistanceAttenuation(...);
}
```

将来加"陷阱""无人机""环境伤害"作为来源，只要它们实现接口，**伤害计算公式一个字都不用改**。

---

## 八、几个要记住的点

1. **U/I 双类**：`U` 开头是空壳（给 UHT 反射用），`I` 开头是真接口（放纯虚函数）；你实现/转换/调用的全是 `I`。
2. **两个宏不能换**：U 壳用 `GENERATED_UINTERFACE_BODY()`，I 本体用 `GENERATED_IINTERFACE_BODY()`，照抄。
3. **接口内容**：两个纯虚函数——距离衰减、物理材质衰减，都是"伤害打几折"的乘数。
4. **实现者**：`ULyraRangedWeaponInstance`（远程武器），多重继承 `ULyraWeaponInstance + ILyraAbilitySourceInterface`。
5. **传递者**：`LyraGameplayAbility` 把枪转成接口存进 EffectContext；`GetAbilitySource`/`SetAbilitySource` 负责存取。
6. **调用者**：`LyraDamageExecution` 用两个衰减值算最终伤害。
7. **价值**：伤害计算不关心来源具体类型，新增来源不用改公式。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.h:20-58`（疑问处 + 两个纯虚函数）

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.h:13-40`、`.cpp:7-9`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraRangedWeaponInstance.h:19-20,227-230` —— 实现者
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility.cpp:289-300,428-440` —— 传递者
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraGameplayEffectContext.cpp:48-57` —— 存取
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.cpp:116-131` —— 最终调用

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\UObject\ObjectMacros.h:728-735` —— 四个 GENERATED 宏定义
