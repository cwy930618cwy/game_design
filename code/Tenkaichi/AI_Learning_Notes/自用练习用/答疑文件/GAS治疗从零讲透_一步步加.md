# GAS 治疗从零讲透：一开始怎么用，然后一步步加 GAS

> 疑问来源：`LyraHealthSet.h:21-30`（标签声明）+ `:55-63`（四个 `ATTRIBUTE_ACCESSORS`）
>
> **先说结论**：GAS 看着晕，是因为它把"扣血加血"这件事**拆成了 4 层**。你习惯的写法是"直接改血量"，GAS 偏要绕一圈——**这一圈是为了让伤害/治疗能被引擎统一管理**（网络同步、数值修正、事件广播、技能触发）。
>
> 这份 md 就按"**从最朴素的做法开始，一层层加 GAS**"来讲，每一层都说明**加了什么、解决什么问题、和上一层区别在哪**。

---

## 〇、先看你要理解的两段代码是什么

```cpp
// LyraHealthSet.h:21-30  —— ① 声明标签（只是名字，不是属性）
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_Damage);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_DamageImmunity);
...

// LyraHealthSet.h:55-63  —— ② 生成属性的存取函数
ATTRIBUTE_ACCESSORS(ULyraHealthSet, Health);
ATTRIBUTE_ACCESSORS(ULyraHealthSet, MaxHealth);
ATTRIBUTE_ACCESSORS(ULyraHealthSet, Healing);   // ← 治疗量 Meta 属性
ATTRIBUTE_ACCESSORS(ULyraHealthSet, Damage);    // ← 伤害量 Meta 属性
```

**这两段都不是"治疗逻辑"本身**：

- 第一段是**标签声明**（`extern` 声明，`.cpp` 里 `UE_DEFINE_GAMEPLAY_TAG` 定义）——给伤害/免疫/消息起个全局名字，方便到处引用
- 第二段是**宏**，展开后自动生成 4 个函数/属性——给你能写 `GetHealth()` / `SetHealth()` / `GetHealing()` 这些代码

真正的治疗逻辑在后面几层。

---

## 一、第 0 层：没有 GAS 时，你怎么写治疗

最朴素的写法，一个变量 + 一个函数：

```cpp
float Health = 100.0f;

void Heal(float Amount)
{
    Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
}
```

**这就够了吗？单机够。但联机/技能系统里立刻出问题**：

| 问题 | 朴素写法的下场 |
|---|---|
| 客户端加血，服务器不知道 | 作弊：客户端自己写 99999 |
| 想让"治疗加成 +50%"生效 | 每个治疗点都要手动改代码 |
| 治疗时要播特效、播音效、刷 UI | 每个治疗点都要手动调用 |
| 治疗要能被技能取消/打断 | 没法统一拦截 |

**GAS 就是来解决这四件事的**。下面一层层加。

---

## 二、第 1 层：把变量变成"属性"（Attributes）

### 2.1 加了什么

```cpp
// LyraHealthSet.h:105-113,127-135
UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, ...)
FGameplayAttributeData Health;      // 当前生命

UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, ...)
FGameplayAttributeData MaxHealth;   // 最大生命

FGameplayAttributeData Healing;     // 治疗量（Meta 属性）
FGameplayAttributeData Damage;      // 伤害量（Meta 属性）
```

`FGameplayAttributeData` 不是普通 `float`——它内部有 **BaseValue（基础值）** 和 **CurrentValue（当前值）** 两个数，GAS 靠这个区分"永久加成"和"临时加成"。

### 2.2 你圈的第 55-63 行在这里干什么

`ATTRIBUTE_ACCESSORS` 展开后（`AttributeSet.h:410-458`），对每个属性生成 **4 个函数**：

```cpp
// 以 Health 为例，宏展开后你能写：
static FGameplayAttribute GetHealthAttribute();  // ① 拿到"属性本身"（给 GE 指定改哪个属性）
float GetHealth() const;                         // ② 读当前值
void SetHealth(float NewVal);                    // ③ 改基础值（走 ASC，会触发网络同步）
void InitHealth(float NewVal);                   // ④ 初始化（base/current 一起设）
```

**区别**：没有宏，你得手写这 4 个函数；有了宏，一行搞定。四个属性 × 4 个函数 = 16 个函数，全是宏生成的。

### 2.3 和上一层的区别

| | 第 0 层 `float Health` | 第 1 层 `FGameplayAttributeData` |
|---|---|---|
| 存储 | 一个数 | Base + Current 两个数 |
| 访问 | 直接 `Health = ...` | `GetHealth()` / `SetHealth()`（走 ASC） |
| 网络 | 自己写复制 | `ReplicatedUsing = OnRep_Health`（`.h:106`）自动同步 |
| 谁能改 | 谁都能改 | 可 `HideFromModifiers`（`.h:106`）只允许特定路径改 |
| 被 GE 识别 | 不能 | 能——GE 靠 `GetHealthAttribute()` 找到它 |

---

## 三、第 2 层：加 GE（GameplayEffect）—— 治疗变成"一份可配置的说明书"

### 3.1 加了什么

不直接在代码里 `Health += 100`，而是写一个 **GE 资产**（`GE_Heal_SetByCaller.uasset`，引擎里配的）：

```
GE 资产里声明：
  - Duration Policy: Instant（瞬时）
  - Modifier: 给目标加 Healing 属性
  - 数值来源: SetByCaller（调用时再传具体数值）
```

GE 是**数据资产**——美术/策划能在编辑器里改治疗数值、改持续时间，不用改代码。

### 3.2 治疗调用点（权威源 `LyraCheatManager.cpp:338-350`）

```cpp
void ULyraCheatManager::ApplySetByCallerHeal(ULyraAbilitySystemComponent* LyraASC, float HealAmount)
{
    // ① 从 GameData 拿到治疗 GE 的类
    TSubclassOf<UGameplayEffect> HealGE = ULyraAssetManager::GetSubclass(
        ULyraGameData::Get().HealGameplayEffect_SetByCaller);

    // ② 用这个类造一份"说明书"（EffectSpec）
    FGameplayEffectSpecHandle SpecHandle = LyraASC->MakeOutgoingSpec(HealGE, 1.0f, LyraASC->MakeEffectContext());

    if (SpecHandle.IsValid())
    {
        // ③ 把"治多少"塞进说明书：用标签 SetByCaller_Heal 当 key
        SpecHandle.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Heal, HealAmount);

        // ④ 把说明书作用到自己身上
        LyraASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
    }
}
```

四步：**拿 GE 类 → 造 Spec → 塞数值 → 应用**。

### 3.3 你圈的第 21-30 行标签在这里用上了

`SetByCaller_Heal` 这个标签（`LyraGameplayTags.cpp:68` 定义）就是第 ③ 步的 **key**——GE 里写"我要一个叫 `SetByCaller.Heal` 的数值"，调用方就按这个标签塞值。

**为什么用标签而不是直接传 float**：GE 是资产，资产里没法写死一个变量名；用标签当约定的 key，双方都认这个字符串，数值由调用方决定——同一个 GE 能治 10 点也能治 100 点。

### 3.4 和上一层的区别

| | 第 1 层（只有属性） | 第 2 层（加 GE） |
|---|---|---|
| 改血方式 | 代码里 `SetHealth(Health + 100)` | GE 资产声明"加 Healing"，代码只传"加多少" |
| 数值写在哪 | 硬编码在代码里 | 可配置在资产里，或调用时传（SetByCaller） |
| 谁能改数值 | 改代码 | 编辑器改 GE，或用同一个 GE 传不同数值 |
| 额外能力 | — | GE 自带网络复制、堆叠、持续时间、条件、修正 |

---

## 四、第 3 层：加 Meta 属性（Healing / Damage）—— 这是你问的"治疗"核心

### 4.1 为什么要多一个 Healing，不直接改 Health

**这是整个 GAS 治疗最容易绕晕的地方**。答案：

> GE 不改 `Health`，它改的是 `Healing`（一个临时"记账本"）；然后 `PostGameplayEffectExecute` 把 `Healing` 折算成 `Health`。

### 4.2 真正加血的代码（权威源 `LyraHealthSet.cpp:151-156`）

```cpp
else if (Data.EvaluatedData.Attribute == GetHealingAttribute())
{
    // 把 Healing 折算成 +Health，并钳制在 0~MaxHealth
    SetHealth(FMath::Clamp(GetHealth() + GetHealing(), MinimumHealth, GetMaxHealth()));
    // 用完后清零 —— 它是临时的记账本，不是长期状态
    SetHealing(0.0f);
}
```

对照伤害（同一函数 `:128-150`）：

```cpp
if (Data.EvaluatedData.Attribute == GetDamageAttribute())
{
    SetHealth(FMath::Clamp(GetHealth() - GetDamage(), MinimumHealth, GetMaxHealth()));
    SetDamage(0.0f);   // 同样清零
}
```

**三段式套路**：GE 写入 `Healing/Damage` → `PostGameplayEffectExecute` 折叠进 `Health` → 立刻清零。

### 4.3 为什么这么绕（和上一层的区别）

| | 第 2 层直接改 Health | 第 3 层走 Meta 属性 |
|---|---|---|
| 多个 GE 同时加血 | 各改各的，难统一处理 | 都写进 Healing，统一在一个地方结算 |
| 加血前想拦截/修正 | 每个调用点都要写 | `PreGameplayEffectExecute`（`.h:88`）一处拦截 |
| 加血后要广播事件/播特效 | 每个调用点都要写 | `PostGameplayEffectExecute`（`.h:90`）一处处理 |
| 免疫/无敌判断 | 每个调用点都要写 | `:112-122` 一处判断（GodMode、自爆例外） |
| 上限钳制 | 每个调用点都要写 | `:154` 一处 `Clamp` |
| 治疗量统计 | 没地方记 | `Healing` 本身就是这一帧的治疗量，可被观察 |

**一句话**：`Healing` 是"**排队等结算的治疗请求**"，不是"玩家身上的治疗状态"。所以它用完就清零。

---

## 五、第 4 层：加网络同步和事件广播

### 5.1 加了什么

```cpp
// .h:106 —— Health 变了自动调 OnRep_Health
UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, ...)
FGameplayAttributeData Health;

// .cpp:34 —— 声明复制
DOREPLIFETIME_CONDITION_NOTIFY(ULyraHealthSet, Health, COND_None, REPNOTIFY_Always);

// .cpp:38-57 —— 收到复制后广播事件
void ULyraHealthSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraHealthSet, Health, OldValue);
    OnHealthChanged.Broadcast(...);        // UI 血条刷新的依据
    if (!bOutOfHealth && CurrentHealth <= 0.0f)
        OnOutOfHealth.Broadcast(...);      // 死亡事件
    bOutOfHealth = (CurrentHealth <= 0.0f);
}
```

服务器 `SetHealth` 后，客户端自动收到新值 → 自动刷血条 → 归零自动触发死亡。

### 5.2 和上一层的区别

| | 第 3 层（只结算数值） | 第 4 层（加同步+事件） |
|---|---|---|
| 客户端能看到血变化 | 不能 | `ReplicatedUsing` 自动同步 |
| UI 怎么知道要刷新 | 不知道 | `OnHealthChanged` 广播 |
| 死亡怎么触发 | 不知道 | `OnOutOfHealth` 广播 |
| 谁改的数值 | 不知道 | 广播里带 Instigator / Causer（`.cpp:124-126`） |

---

## 六、把四层串起来：一次"治疗 50 点"的完整旅程

```
① 调用方（技能/作弊命令）
   LyraCheatManager.cpp:338-350
   拿 GE 类 → MakeOutgoingSpec → SetSetByCallerMagnitude(SetByCaller_Heal, 50)
   → ApplyGameplayEffectSpecToSelf()

② GE 资产（GE_Heal_SetByCaller.uasset）
   Instant + Modifier 给目标 Healing +50（数值来自 SetByCaller）
   ↓
③ ASC 执行 GE → 写入目标的 Healing 属性（Meta 属性 = 临时记账本）

④ ULyraHealthSet::PostGameplayEffectExecute  LyraHealthSet.cpp:151-156
   发现改的是 Healing → SetHealth(Clamp(Health + Healing, 0, MaxHealth))
   → SetHealing(0) 清零

⑤ SetHealth 走 ASC → 服务器数值更新
   → ReplicatedUsing = OnRep_Health 同步到客户端
   → OnHealthChanged.Broadcast → UI 血条刷新
```

**伤害走完全相同的路**，只把 `Healing` 换成 `Damage`，中间多一层免疫/GodMode 拦截（`PreGameplayEffectExecute`，`.cpp:68-106`）。

---

## 七、四层区别总表（你要的"说出来区别"）

| 层 | 加的东西 | 解决什么 | 关键代码 |
|---|---|---|---|
| 0 | `float Health` | 单机最简 | 无 |
| 1 | `FGameplayAttributeData` + `ATTRIBUTE_ACCESSORS` | 能被引擎识别、能复制、Base/Current 分离 | `LyraHealthSet.h:57-63,105-135` |
| 2 | GE 资产 + SetByCaller 标签 | 数值可配置、统一施加、技能系统能调用 | `LyraCheatManager.cpp:338-350` |
| 3 | Meta 属性 `Healing`/`Damage` + 结算钩子 | 多处治疗统一拦截、修正、结算、清零 | `LyraHealthSet.cpp:128-156`；`.h:88-90` |
| 4 | `ReplicatedUsing` + 委托广播 | 客户端同步、UI 刷新、死亡事件 | `.h:65-72,106`；`.cpp:34-57` |

**每一步都是在上一步之上加能力，不是推倒重来**——这就是为什么 GAS 看着绕：它把"加个血"拆成了数据（属性）→ 行为（GE）→ 结算（Meta 属性）→ 表现（同步/事件）四层，每层都能被别的系统插手。

---

## 八、几个要记住的点

1. **你圈的 21-30 行是标签声明**，不是属性——`extern` 声明，`.cpp` 里 `UE_DEFINE_GAMEPLAY_TAG` 定义实体。
2. **你圈的 55-63 行是 `ATTRIBUTE_ACCESSORS` 宏**，每个属性生成 4 个函数（Get属性 / Get值 / Set值 / Init值），不是治疗逻辑。
3. **治疗不是直接改 Health**，而是 GE 写 `Healing` → `PostGameplayEffectExecute` 折算成 `Health` → `Healing` 清零。
4. **`Healing` / `Damage` 是 Meta 属性**（临时记账本），不是持久状态——用完清零（`.cpp:155,149`）。
5. **SetByCaller 让同一个 GE 能传不同数值**，靠标签 `SetByCaller_Heal` 当 key（`.cpp:347`）。
6. **伤害和治疗走同一条路**，区别只在伤害多了免疫/GodMode 拦截（`.cpp:76-99`）。
7. **网络同步靠 `ReplicatedUsing`**，UI 刷新靠 `OnHealthChanged` 广播，死亡靠 `OnOutOfHealth`。
8. **还原工程里 `LyraHealthSet.cpp` 还没建**（S10 后续轮次），本 md 的 `.cpp` 行号来自权威源 5.6。

---

## 依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h:21-30`（疑问处：标签声明）
- 同文件 `:55-63`（疑问处：四个 `ATTRIBUTE_ACCESSORS`）
- 同文件 `:65-72`（三个委托）、`:87-100`（GE 钩子/钳制）、`:105-135`（四个属性）
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameData.h:44-49` —— 伤害/治疗 GE 配置字段
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraGameplayTags.cpp:68` —— `SetByCaller_Heal` 标签定义

**权威源（5.6，workspace 已配置）**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.cpp:15-19` —— 标签实体定义
- 同文件 `:21-28` —— 构造函数（Health/MaxHealth 初始 100）
- 同文件 `:34-57` —— 复制声明 + OnRep
- 同文件 `:68-106` —— `PreGameplayEffectExecute`（免疫/GodMode 拦截）
- 同文件 `:108-174` —— `PostGameplayEffectExecute`（治疗/伤害折算）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Player\LyraCheatManager.cpp:338-350` —— 治疗调用点

**引擎源码（5.6）**
- `D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\GameplayAbilities\Source\GameplayAbilities\Public\AttributeSet.h:410-458` —— `ATTRIBUTE_ACCESSORS` 宏展开的 4 个函数

**相关答疑**
- `UE_DECLARE_GAMEPLAY_TAG_EXTERN有他没他举例.md` —— 标签声明/定义机制
