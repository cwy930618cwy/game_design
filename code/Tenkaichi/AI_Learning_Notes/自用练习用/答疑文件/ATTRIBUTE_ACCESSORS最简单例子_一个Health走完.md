# `ATTRIBUTE_ACCESSORS` 最简单例子：一个 Health 走完全程

> 疑问来源：`LyraHealthSet.h:55-57`
> ```cpp
> // 生成 Health 的四个存取函数
> ATTRIBUTE_ACCESSORS(ULyraHealthSet, Health);
> ```
>
> **一句话结论**：这一行宏 = **自动帮你写 4 个函数**，让你能 `GetHealth()` 读、`SetHealth()` 改、`InitHealth()` 初始化、拿 `GetHealthAttribute()` 给 GE 用。不用你手写这 4 个函数。

---

## 〇、先给你完整代码（4 个函数全在一起）

先一口气看完，下面再逐段拆：

```cpp
// ========== 前提：属性本体（LyraHealthSet.h:105-108）==========
UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, ...)
FGameplayAttributeData Health;      // 真正的变量，装着数值

// ========== 一行宏生成 4 个函数（LyraHealthSet.h:57）==========
ATTRIBUTE_ACCESSORS(ULyraHealthSet, Health);
// 展开后你能调用下面这 4 个：

void Example(ULyraHealthSet* HealthSet)
{
    // ① 初始化：设初始值
    HealthSet->InitHealth(100.0f);          // Base=100, Current=100

    // ② 读取：拿当前值
    float Cur = HealthSet->GetHealth();     // 100.0f

    // ③ 修改：改数值（走 ASC，会触发网络同步和事件）
    HealthSet->SetHealth(80.0f);            // Health 变成 80

    // ④ 拿"属性本身"给 GE 用（不是数值，是属性的引用）
    FGameplayAttribute Attr = ULyraHealthSet::GetHealthAttribute();
}
```

**四个函数一句话**：
1. `InitHealth` = 设初始值
2. `GetHealth` = 读当前值
3. `SetHealth` = 改数值
4. `GetHealthAttribute` = 拿到"属性本身"（给 GE 用）

---

## 一、① 展开：一行宏生成四个函数

引擎 `AttributeSet.h:410-427` 的注释明确写了 `ATTRIBUTE_ACCESSORS(ClassName, PropertyName)` 会生成 4 个函数。你写的：

```cpp
ATTRIBUTE_ACCESSORS(ULyraHealthSet, Health);
```

展开后等价于（引擎 `AttributeSet.h:430-458`）：

```cpp
// ① 静态：拿到"属性本身"
static FGameplayAttribute GetHealthAttribute();

// ② 读：返回当前值
FORCEINLINE float GetHealth() const;

// ③ 写：改数值（走 ASC）
FORCEINLINE void SetHealth(float NewVal);

// ④ 初始化：直接设 Base + Current
FORCEINLINE void InitHealth(float NewVal);
```

**为什么用宏**：4 个属性 × 4 个函数 = 16 个函数，每个都长一个样——宏一行顶 4 个函数的手写。

---

## 二、② 读：`GetHealth()`

引擎 `AttributeSet.h:437-441`：

```cpp
#define GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
FORCEINLINE float Get##PropertyName##Value() const \
{ \
    return PropertyName.GetCurrentValue(); \
}
```

展开后：

```cpp
float GetHealth() const { return Health.GetCurrentValue(); }
```

**发生了什么**：读 `Health` 的当前值（`FGameplayAttributeData` 里存的两个数里的 CurrentValue）。

**注意**：这里读的是 **CurrentValue**，不是 BaseValue。临时加成算在 CurrentValue 里，所以 `GetHealth()` 拿到的是"当前实际血量"。

---

## 三、③ 写：`SetHealth(float)`

引擎 `AttributeSet.h:443-451`：

```cpp
#define GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
FORCEINLINE void Set##PropertyName(float NewVal) \
{ \
    UAbilitySystemComponent* AbilityComp = GetOwningAbilitySystemComponent(); \
    if (ensure(AbilityComp)) \
    { \
        AbilityComp->SetNumericAttributeBase(Get##PropertyName##Attribute(), NewVal); \
    }; \
}
```

用法：

```cpp
ASC->InitHealth(100.0f);              // 初始 100
SetHealth(80.0f);                     // 受击后 80
```

**关键点**：`SetHealth` **不是**直接写 `Health.CurrentValue = 80`，而是走 ASC 的 `SetNumericAttributeBase`。为什么要绕：

| 直接写 `Health = 80` | 走 `SetHealth(80)` |
|---|---|
| 只改本地数值 | ASC 统一处理 → **网络同步**到客户端 |
| 不触发任何回调 | 触发属性变化回调 → UI 血条刷新、死亡判断 |
| GAS 不知道 | GAS 知道 → GE、技能系统能响应 |

**这正是你上一个疑问的答案**： macroscopic "治疗" 最后落到 `SetHealth(GetHealth() + GetHealing())`，就是靠这个函数让加血同步到客户端并触发血条刷新。

### 3.1 和 `InitHealth` 的区别

引擎 `AttributeSet.h:453-458`：

```cpp
FORCEINLINE void Init##PropertyName(float NewVal)
{
    PropertyName.SetBaseValue(NewVal);      // 基础值
    PropertyName.SetCurrentValue(NewVal);   // 当前值
}
```

| | `InitHealth(100)` | `SetHealth(80)` |
|---|---|---|
| 改什么 | BaseValue 和 CurrentValue **两个都设** | 走 ASC 改 BaseValue（CurrentValue 由 GAS 维护） |
| 什么时候用 | 初始化（构造函数/开始时） | 运行时改血 |
| 网络 | 不走 ASC | 走 ASC，会同步 |

---

## 四、④ 给 GE 用：`GetHealthAttribute()`

引擎 `AttributeSet.h:430-435`：

```cpp
#define GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
static FGameplayAttribute Get##PropertyName##Attribute() \
{ \
    static FProperty* Prop = FindFieldChecked<FProperty>(ClassName::StaticClass(), GET_MEMBER_NAME_CHECKED(ClassName, PropertyName)); \
    return Prop; \
}
```

**它返回的不是数值，是"属性本身"**（一个 `FGameplayAttribute` 包装的 `FProperty` 指针）。

**干嘛用**：GE 资产里要指定"改哪个属性"——不是写 `Health` 这个名字，而是拿这个引用：

```cpp
// 代码里给 GE 指定改 Health
EffectSpec.SetSetByCallerMagnitude(
    ULyraHealthSet::GetHealthAttribute(), 50.0f);   // 给 Health 加 50
```

**这就是你上一份答疑里 `GetDamageAttribute()` / `GetHealingAttribute()` 的来历**——`LyraHealthSet.cpp:188` 的判断 `Data.EvaluatedData.Attribute == GetDamageAttribute()`，比较的就是这个"属性本身"。

---

## 五、四个函数区别总表（你要的"说出来区别"）

| 函数 | 返回/作用 | 改什么 | 典型用法 |
|---|---|---|---|
| `GetHealthAttribute()` | 返回属性引用（`FGameplayAttribute`） | 不改数值 | GE 指定"改哪个属性"、判断"改的是不是 Health" |
| `GetHealth()` | 返回当前血量（`float`） | 不改数值 | 读血条显示、算伤害、Clamp |
| `SetHealth(80)` | 设置血量 | 走 ASC，**会同步** | 治疗/伤害结算后写回血量 |
| `InitHealth(100)` | 初始化血量 | Base + Current **直接设** | 角色出生时设初始血 |

**一句话记**：`GetHealthAttribute` 是"属性的身份证"，`GetHealth` 是"看数值"，`SetHealth` 是"改数值（走官方渠道）"，`InitHealth` 是"开局设初值"。

---

## 六、和标签的区别（别搞混）

你前面问的标签（TAG_）和这次的属性（ATTRIBUTE_ACCESSORS）完全不同：

| | 标签 `TAG_Gameplay_Damage` | 属性 `Health` |
|---|---|---|
| 本质 | 一个名字（分类） | 一个数值（状态） |
| 有几个 | 全局唯一 | 每个角色一份 |
| 宏 | `UE_DEFINE_GAMEPLAY_TAG` | `ATTRIBUTE_ACCESSORS` |
| 生成什么 | 一个全局变量 | 4 个存取函数 |
| 改吗 | 不能改（常量） | 能改（SetHealth） |
| 用在哪 | 判断"是不是伤害" | 存"当前 100 血" |

---

## 七、几个要记住的点

1. **一行宏 = 4 个函数**：`GetHealthAttribute` / `GetHealth` / `SetHealth` / `InitHealth`。
2. **4 个属性 × 4 个函数 = 16 个**，LyraHealthSet.h 的 4 行 `ATTRIBUTE_ACCESSORS`（57-63）就是这么来的。
3. **`GetHealth` 读 CurrentValue**，`SetHealth` 走 ASC（同步 + 回调）。
4. **`InitHealth` 直接设 Base + Current**，用于初始化；`SetHealth` 用于运行时。
5. **`GetHealthAttribute` 返回属性引用不是数值**，GE 靠它指定改哪个属性。
6. **治疗最终落在 `SetHealth(GetHealth() + GetHealing())`**——上一份答疑里那行，用的就是这里的 2 个函数。

---

## 依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h:57-63` —— 疑问处（4 行 `ATTRIBUTE_ACCESSORS`）
- 同文件 `:105-113` —— `Health` / `MaxHealth` 属性本体（带 `ReplicatedUsing`）
- 同文件 `:127-135` —— `Healing` / `Damage` Meta 属性
- 权威源 `LyraHealthSet.cpp:154`（加血）、`:148`（扣血）—— `SetHealth(GetHealth() ± ...)` 的实际用法

**引擎源码（5.6，宏展开的出处）**
- `D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\GameplayAbilities\Source\GameplayAbilities\Public\AttributeSet.h:410-427` —— 宏注释：说明生成 4 个函数
- 同文件 `:430-435` —— `GAMEPLAYATTRIBUTE_PROPERTY_GETTER`（生成 `GetHealthAttribute`）
- 同文件 `:437-441` —— `GAMEPLAYATTRIBUTE_VALUE_GETTER`（生成 `GetHealth`）
- 同文件 `:443-451` —— `GAMEPLAYATTRIBUTE_VALUE_SETTER`（生成 `SetHealth`，走 ASC）
- 同文件 `:453-458` —— `GAMEPLAYATTRIBUTE_VALUE_INITTER`（生成 `InitHealth`，设 Base+Current）

**相关答疑**
- `GAS治疗从零讲透_一步步加.md` —— 属性这一层的完整讲解
- `一个标签的完整一生_以Gameplay_Damage为例.md` —— 标签 vs 属性的区别
