# S10 — GAS 核心（AbilitySystem）—— 阶段总 md

> **依据**：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\`（路线总纲原清单 51 个文件；其中 7 个已在 S06/S07 讲过，**剩 44 个文件**）
> **阶段目标**：**GAS（Gameplay Ability System）核心** —— 属性集、伤害/治疗执行、能力基类与消耗、能力系统组件（ASC）、能力集（AbilitySet）、GamePhase 阶段。让「能力可以被授予、激活、消耗、失败有反馈」。
> **本轮进度**：约 **17 轮**（见下表）。

---

## 一、这个阶段解决什么问题（为什么）

🔑 **一句话比喻**：S09 管「谁跟谁一队」，S10 装上的是**战斗和技能的发动机** —— 血条（AttributeSet）、扣血/回血（Execution）、技能（GameplayAbility）、技能消耗（AbilityCost）、技能开关与冷却（ASC）、阶段状态机（GamePhase）。

```text
ASC（ULyraAbilitySystemComponent）
├─ 授予 / 移除技能（GiveAbility / AbilitySet）
├─ 输入 → 激活技能（AbilityInputPressed / Released / Held）
├─ 标签互斥表（AbilityTagRelationshipMapping）
└─ 状态：死亡 / 眩晕 / 冷却标签

属性（AttributeSet）
├─ CombatSet：BaseDamage / BaseHeal
└─ HealthSet：Health / MaxHealth + 治疗与伤害 Meta Attribute（IncomingHealing / IncomingDamage）

执行（Execution）
├─ LyraDamageExecution：扣血（IncomingDamage → -Health）
└─ LyraHealExecution：回血（IncomingHealing → +Health）

技能（GameplayAbility）
├─ LyraGameplayAbility（基类：激活策略 / 相机模式 / 失败消息 / 冷却）
├─ 子类：Death / Jump / Reset
└─ 消耗（AbilityCost）：InventoryItem / ItemTagStack / PlayerTagStack

GamePhase（阶段）
└─ LyraGamePhaseSubsystem：用 Phase 能力做阶段状态机（RoundStart / Playing / GameOver ...）
```

---

## 二、44 个文件怎么分组（5 组，约 17 轮）

### 组 ① 属性集与执行（5 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 01 | `Attributes\LyraAttributeSet.h/.cpp` | 61 + 28 | AttributeSet.h + LyraAbilitySystemComponent.h | ✅ 已发 / 已验收 |
| 02 | `Attributes\LyraCombatSet.h/.cpp` | 49 + 36 | LyraAttributeSet.h | ✅ 已发 / 已验收 |
| 03 | `Attributes\LyraHealthSet.h/.cpp` | 97 + 234 | LyraAttributeSet.h + LyraLogChannels.h | ✅ 已发，待还原 |
| 04 | `Executions\LyraDamageExecution.h/.cpp` | 29 + 139 | LyraHealthSet.h + LyraTeamSubsystem.h | ⬜ |
| 05 | `Executions\LyraHealExecution.h/.cpp` | 29 + 56 | LyraHealthSet.h | ⬜ |

### 组 ② 能力基类与消耗（8 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 06 | `Abilities\LyraGameplayAbility.h/.cpp` | 213 + 546 | LyraAbilitySystemComponent.h + LyraAbilityCost.h | ⬜ |
| 07 | `Abilities\LyraAbilityCost.h` | 60 | — | ⬜ |
| 08 | `Abilities\LyraGameplayAbility_Death.h/.cpp` | 48 + 91 | LyraGameplayAbility.h | ⬜ |
| 09 | `Abilities\LyraGameplayAbility_Jump.h/.cpp` | 39 + 71 | LyraGameplayAbility.h | ⬜ |
| 10 | `Abilities\LyraGameplayAbility_Reset.h/.cpp` | 42 + 60 | LyraGameplayAbility.h | ⬜ |
| 11 | `Abilities\LyraAbilityCost_InventoryItem.h/.cpp` | 44 + 53 | LyraAbilityCost.h | ⬜ |
| 12 | `Abilities\LyraAbilityCost_ItemTagStack.h/.cpp` | 47 + 60 | LyraAbilityCost.h | ⬜ |
| 13 | `Abilities\LyraAbilityCost_PlayerTagStack.h/.cpp` | 42 + 51 | LyraAbilityCost.h | ⬜ |

### 组 ③ ASC 与配套（7 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 14 | `LyraAbilitySystemComponent.h/.cpp` | 106 + 536 | AbilitySystemComponent.h + TagRelationshipMapping | ⬜ |
| 15 | `LyraAbilitySet.h/.cpp` | 149 + 148 | LyraAbilitySystemComponent.h | ⬜ |
| 16 | `LyraAbilityTagRelationshipMapping.h/.cpp` | 60 + 63 | — | ⬜ |
| 17 | `LyraAbilitySystemGlobals.h/.cpp` | 20 + 20 | AbilitySystemGlobals.h | ⬜ |
| 18 | `LyraGlobalAbilitySystem.h/.cpp` | 81 + 156 | WorldSubsystem + ASC | ⬜ |
| 19 | `LyraGameplayEffectContext.h/.cpp` | 82 + 67 | GameplayEffectContext.h | ⬜ |
| 20 | `LyraGameplayAbilityTargetData_SingleTargetHit.h/.cpp` | 45 + 32 | GameplayAbilityTargetTypes.h | ⬜ |

### 组 ④ GamePhase（3 轮）

| 轮 | 文件 | 行数 | 依赖 | 状态 |
|---|---|---|---|---|
| 21 | `Phases\LyraGamePhaseLog.h` | 7 | — | ⬜ |
| 22 | `Phases\LyraGamePhaseAbility.h/.cpp` | 45 + 64 | LyraGameplayAbility.h | ⬜ |
| 23 | `Phases\LyraGamePhaseSubsystem.h/.cpp` | 106 + 224 | WorldSubsystem + LyraGamePhaseAbility | ⬜ |

> 📌 **已在 S06/S07 讲过的 7 个文件**（不重复）：`LyraAbilitySimpleFailureMessage.h`、`LyraAbilitySourceInterface.h/.cpp`、`LyraTaggedActor.h/.cpp`、`LyraGameplayCueManager.h/.cpp`。

---

## 三、依赖分析（谁卡谁）

```text
组① 属性与执行（01 → 02/03 → 04/05）
 └─ 组③ ASC 与配套（14 → 15/16/17/18/19/20）
     ├─ 组② 能力基类（06 → 07 → 08~13）
     └─ 组④ GamePhase（21 → 22 → 23）
```

| 依赖 | 状态 |
|---|---|
| `AbilitySystemComponent.h` / `AttributeSet.h` / `GameplayAbility.h` | 引擎 GAS 模块 ✅ |
| `LyraLogChannels.h`（`LogLyraAbilitySystem`） | **S00 已建** ✅ |
| `System\GameplayTagStack.h`（`FGameplayTagStackContainer`） | **S06 已建** ✅ |
| `Teams\LyraTeamSubsystem.h` | **S09 已建** ✅ |
| `Character\LyraHealthComponent.h` | **S11 才建** ⚠️ |
| `Player\LyraPlayerState.h` | **S12 才建** ⚠️ |
| `Character\LyraPawnExtensionComponent.h` | **S11 才建** ⚠️ |
| `Equipment\LyraEquipmentInstance.h` 等 | **S14 才建** ⚠️ |

> ⚠️ S10 起会有 **S11/S12/S14 悬空 include** —— 在每轮讲义里明说。

---

## 四、怎么教（推进节奏）

1. **一轮一个文件（或一对 `.h/.cpp`）** —— 发完就停，等「下一步」。
2. **每轮两件**（总 md + 复制文件 md），默认不出 json（除非你单独说「看不懂，新建 json」）。
3. **验收前必做**：剔注释逐字比对，报 `codeOurs / codeEngine / diff`，`diff=0` 才推进。
4. **遇到悬空 include**：在该轮讲义里明说「本轮编译不过，等 SNN 补上」。
5. **写完每份 md 必跑围栏扫描**。

---

## 五、进度追踪

| 组 | 轮次 | 文件数 | 状态 |
|---|---|---|---|
| ① 属性集与执行 | 01~05 | 10 | ⬜ 03 已发（待还原），04~05 未发 |
| ② 能力基类与消耗 | 06~13 | 15 | ⬜ 0/8 轮 |
| ③ ASC 与配套 | 14~20 | 14 | ⬜ 0/7 轮 |
| ④ GamePhase | 21~23 | 5 | ⬜ 0/3 轮 |
| **合计** | **23 轮？** | **44 个文件** | |

> 注：上表轮次为初步划分，实际按文件大小可合并（例如 07 号无 `.cpp`）。

---

## 六、S10 产出的两件套清单

| 轮 | 总 md | 复制文件 md |
|---|---|---|
| 01 | `01_LyraAttributeSet_总md.md` | `01_LyraAttributeSet复制文件.md` |
| 02 | `02_LyraCombatSet_总md.md` | `02_LyraCombatSet复制文件.md` |
| 03 | `03_LyraHealthSet_总md.md` | `03_LyraHealthSet复制文件.md` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\` 实查（51 个文件，其中 7 个已在 S06/S07）
- `AI_Learning_Notes\Lyra复刻\01_复刻路线总纲.md:501-541`（S10 原始分组）

---

**下一步**：第 03 轮等用户敲完 → 验收 → 第 04 轮 `Executions\LyraDamageExecution.h` + `.cpp`。