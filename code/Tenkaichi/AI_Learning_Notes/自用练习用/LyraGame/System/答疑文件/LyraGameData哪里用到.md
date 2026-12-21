# `LyraGameData.h` 哪里用到

> 这个类是个**全局游戏数据资产**，装着 3 个默认 GE（伤害/治疗/动态标签）。
> 一句话：**它是"全局 GE 的配置中心"——谁要用默认的伤害 GE、治疗 GE、动态标签 GE，都通过 `ULyraGameData::Get().XXX` 去取，而不是自己配。** 主要在 HealthComponent、AbilitySystemComponent、CheatManager 三处用。

---

## 一、这个类是什么

`LyraGameData.h:26-53`：

```cpp
UCLASS(BlueprintType, Const, Meta = (DisplayName = "Lyra Game Data", ...))
class ULyraGameData : public UPrimaryDataAsset
{
public:
    // 三个默认 GE（都是 TSoftClassPtr，软引用，按需加载）
    TSoftClassPtr<UGameplayEffect> DamageGameplayEffect_SetByCaller;   // 伤害 GE
    TSoftClassPtr<UGameplayEffect> HealGameplayEffect_SetByCaller;     // 治疗 GE
    TSoftClassPtr<UGameplayEffect> DynamicTagGameplayEffect;           // 动态标签 GE
};
```

三个字段：

| 字段 | 作用 |
|---|---|
| `DamageGameplayEffect_SetByCaller` | 施加伤害的 GE，数值用 SetByCaller 传 |
| `HealGameplayEffect_SetByCaller` | 施加治疗的 GE，数值用 SetByCaller 传 |
| `DynamicTagGameplayEffect` | 增删动态标签用的 GE |

**怎么取到这个数据资产**：`ULyraGameData::Get()`（`.cpp:12-15`）：

```cpp
const ULyraGameData& ULyraGameData::Get()
{
    return ULyraAssetManager::Get().GetGameData();   // 从 AssetManager 拿
}
```

所以它是**单例式访问**：任何地方 `ULyraGameData::Get()` 就能拿到全局配置，不用自己 new 或引用资产。

> ⚠️ **还原工程状态**：还原工程 `.h:39` 把 `Get()` 声明**注释掉了**（`// static const ULyraGameData& Get();`），说明这一轮还没复刻到。下面讲的使用点都在权威源 5.6。

---

## 二、哪里用到（3 个字段，各自的使用点）

### ① `DamageGameplayEffect_SetByCaller`（伤害 GE）

**使用点 A**：`LyraHealthComponent.cpp:283-286` —— 自爆/掉出世界时施加致命伤害：

```cpp
const TSubclassOf<UGameplayEffect> DamageGE = ULyraAssetManager::GetSubclass(ULyraGameData::Get().DamageGameplayEffect_SetByCaller);
if (!DamageGE)
{
    UE_LOG(LogLyra, Error, TEXT("DamageSelfDestruct failed ... [%s]."), *ULyraGameData::Get().DamageGameplayEffect_SetByCaller.GetAssetName());
    return;
}
```

**逐行解释**：
- `:283` 从全局数据拿到伤害 GE 的软引用，用 `ULyraAssetManager::GetSubclass()` 加载成实际类
- `:286` 找不到时打错误日志，用 `.GetAssetName()` 打印资产名方便排查
- 拿到 GE 后（`:290-311`）用 `MakeOutgoingSpec` 创建 spec、`SetByCaller` 填伤害数值、`ApplyGameplayEffectSpecToSelf` 施加

**使用点 B**：`LyraCheatManager.cpp:306-312` —— 作弊命令 `DamageSelf`：

```cpp
TSubclassOf<UGameplayEffect> DamageGE = ULyraAssetManager::GetSubclass(ULyraGameData::Get().DamageGameplayEffect_SetByCaller);
FGameplayEffectSpecHandle SpecHandle = LyraASC->MakeOutgoingSpec(DamageGE, 1.0f, LyraASC->MakeEffectContext());
...
SpecHandle.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Damage, DamageAmount);
```

**解释**：作弊Manager 施加伤害用的是**同一个**伤害 GE——这就是"全局配置中心"的价值，游戏逻辑和作弊命令共享一个 GE 配置。

### ② `HealGameplayEffect_SetByCaller`（治疗 GE）

**使用点**：`LyraCheatManager.cpp:342-348` —— 作弊命令 `HealSelf`：

```cpp
TSubclassOf<UGameplayEffect> HealGE = ULyraAssetManager::GetSubclass(ULyraGameData::Get().HealGameplayEffect_SetByCaller);
...
SpecHandle.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Heal, HealAmount);
LyraASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
```

**解释**：和伤害 GE 完全对称——拿治疗 GE → SetByCaller 填治疗量 → 施加。

### ③ `DynamicTagGameplayEffect`（动态标签 GE）

**使用点 A/B**：`LyraAbilitySystemComponent.cpp:484-510` —— 增删动态标签：

```cpp
// AddDynamicTagGameplayEffect (:482-503)
const TSubclassOf<UGameplayEffect> DynamicTagGE = ULyraAssetManager::GetSubclass(ULyraGameData::Get().DynamicTagGameplayEffect);
...
Spec->DynamicGrantedTags.AddTag(Tag);           // :500 把要加的标签塞进 spec
ApplyGameplayEffectSpecToSelf(*Spec);            // :502

// RemoveDynamicTagGameplayEffect (:505-518)
const TSubclassOf<UGameplayEffect> DynamicTagGE = ULyraAssetManager::GetSubclass(ULyraGameData::Get().DynamicTagGameplayEffect);
FGameplayEffectQuery Query = FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(FGameplayTagContainer(Tag));
Query.EffectDefinition = DynamicTagGE;
RemoveActiveEffects(Query);                      // :517 移除带这个标签的 GE
```

**逐行解释**：
- 加标签：拿动态标签 GE → 创建 spec → `DynamicGrantedTags.AddTag(Tag)` 把标签塞进去 → 施加到自身（GE 持续期间角色就带着这个标签）
- 删标签：拿同一个 GE → 构造查询匹配带该标签的 GE → `RemoveActiveEffects` 移除

**使用点 C**：`LyraCheatManager.cpp` 的 `AddTagToSelf` / `RemoveTagFromSelf` / God 模式 / UnlimitedHealth（`:248,264,396,400,417,421`）——这些作弊命令底层都调 `LyraASC->AddDynamicTagGameplayEffect()` / `RemoveDynamicTagGameplayEffect()`，间接用到这个 GE。

---

## 三、使用版图

```
ULyraGameData::Get()  (从 AssetManager 拿全局配置)
  ├─ DamageGameplayEffect_SetByCaller
  │    ├─ LyraHealthComponent::DamageSelfDestruct   (自爆致命伤害)
  │    └─ LyraCheatManager::ApplySetByCallerDamage  (作弊 DamageSelf)
  ├─ HealGameplayEffect_SetByCaller
  │    └─ LyraCheatManager::ApplySetByCallerHeal    (作弊 HealSelf)
  └─ DynamicTagGameplayEffect
       ├─ ASC::AddDynamicTagGameplayEffect   ← CheatManager 的加标签类命令都走这
       └─ ASC::RemoveDynamicTagGameplayEffect
```

**观察**：三个字段里，**伤害 GE 在游戏逻辑里有真实使用**（HealthComponent 自爆），治疗 GE 和动态标签 GE 主要被作弊系统用（但 ASC 的增删动态标签函数是公共 API，游戏逻辑也可以调）。

---

## 四、为什么用 `TSoftClassPtr` + AssetManager

三个字段都是 `TSoftClassPtr<UGameplayEffect>`（软引用），不是硬引用：

- **软引用**：只存资产路径，不强制加载；用到时通过 `ULyraAssetManager::GetSubclass()` 才真正加载
- 好处：启动时不用把这三个 GE 全加载进内存，按需加载省资源

所以取用的固定套路是两步：

```cpp
// 第 1 步：从全局数据拿软引用
ULyraGameData::Get().XXX
// 第 2 步：用 AssetManager 加载成实际类
ULyraAssetManager::GetSubclass(...)
```

**记这个套路**：以后看到 `ULyraAssetManager::GetSubclass(ULyraGameData::Get().xxx)` 就知道是"从全局配置拿一个 GE 并加载"。

---

## 五、和之前讲的串起来

- `FindTagByString` / `AddTagToSelf`（作弊命令）：`AddTagToSelf` → `AddDynamicTagGameplayEffect` → **用到 DynamicTagGameplayEffect**（本文③）
- `SetByCaller_Heal`（GameplayTag 三个举例之一）：治疗作弊命令 `SetSetByCallerMagnitude(SetByCaller_Heal, ...)` 用的就是**本文②的治疗 GE**
- `Status.Death` / 死亡链路：自爆掉出世界时 `DamageSelfDestruct` 用**本文①的伤害 GE** 打死自己

---

## 六、一句话记住

> `ULyraGameData` = **全局默认 GE 的配置中心**，装伤害/治疗/动态标签三个 GE，通过 `ULyraGameData::Get()` 单例访问。
> 伤害 GE 用于自爆（HealthComponent）和作弊伤害；治疗 GE 用于作弊治疗；动态标签 GE 用于 `AddDynamicTagGameplayEffect`（作弊加标签类命令的底层）。
> 取值套路固定：`ULyraAssetManager::GetSubclass(ULyraGameData::Get().xxx)`（软引用按需加载）。

---

## 依据清单

- 还原工程 `System\LyraGameData.h:1-54` —— 类声明 + 三个字段（`:39` 的 `Get()` 被注释，未复刻）
- 权威源 5.6 `System\LyraGameData.cpp:12-15` —— `Get()` 实现（转发给 AssetManager）
- 权威源 5.6 `Character\LyraHealthComponent.cpp:283-311` —— 伤害 GE 使用（自爆）
- 权威源 5.6 `AbilitySystem\LyraAbilitySystemComponent.cpp:482-518` —— 动态标签 GE 使用（增删）
- 权威源 5.6 `Player\LyraCheatManager.cpp:306-312,342-348,248,264,396,400,417,421` —— 三个字段的作弊使用

**相关**：`FindTagByString在哪用到.md`（作弊加标签链路）、`控制台输入命令怎么生效的.md`（作弊命令机制）、`LyraGameplayTags三个tag举例.md`（SetByCaller_Heal）、`GA_Hero_Death资产分析.md`（自爆/死亡）
