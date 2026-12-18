# GAS 原理最简单版：四个部件、一条链

> **目标**：把 GAS（Gameplay Ability System）压到"能看懂全貌"的程度。不堆细节，只讲**它是什么、为什么存在、怎么跑起来**。
>
> **一句话结论**：GAS 是 UE 的一套**"技能 + 属性 + 效果"的标准框架**。它把游戏里"角色能干什么、数值怎么变、变化怎么同步"这件乱事，统一成 4 个部件协作。你之前问的标签、属性、治疗、属性集，全是这套框架里的零件。

---

## 一、先讲为什么：没有 GAS 会怎样

写一个"火球术"，朴素做法：

```cpp
void Fireball()
{
    if (Mana < 30) return;           // 查蓝
    Mana -= 30;                      // 扣蓝
    SpawnParticle();                 // 特效
    PlaySound();                     // 音效
    DamageTarget(50);                // 伤害
    // 联机？还得自己写 RPC、预测、同步、取消、冷却...
}
```

每加一个技能，都要重复这一坨，而且**联机、冷却、打断、网络预测**全要自己处理。

**GAS 的做法**：把上面每一步拆给专门的部件管，技能本身只写"我要干什么"。

---

## 二、四个部件（GAS 的全貌）

| 部件 | 英文 | 是什么 | 类比 |
|---|---|---|---|
| ① 能力系统组件 | `ASC` (AbilitySystemComponent) | **总管**，挂在角色身上，其他三样都归它管 | 角色的"操作系统" |
| ② 技能 | `GameplayAbility` (GA) | 角色**能做的事**（火球、跳跃、治疗） | 一个个"App" |
| ③ 效果 | `GameplayEffect` (GE) | 技能产生的**数值变化**（扣蓝、加血、上 buff） | App 发出的"指令" |
| ④ 属性集 | `AttributeSet` | 存**数值**的地方（血量、蓝量、攻击力） | "数据库" |

外加两个辅助概念：

| 概念 | 是什么 |
|---|---|
| `GameplayTag` | 给技能/效果/角色贴的**标签**（分类、状态、条件判断） |
| `GameplayCue` | 只管**表现**（特效、音效），服务器不管，客户端自己播 |

**四者关系一句话**：

```
ASC（总管）
 ├─ 装着：一堆 GA（技能）、AttributeSet（数值）、Tag（状态）
 └─ GA 释放 → 产生 GE → GE 改 AttributeSet 的数值 → Cue 播特效
```

---

## 三、一条链：放一个"治疗术"发生了什么

把上一条链具体化（这就是你之前问的"治疗"的完整版）：

```
① 初始化：角色身上有个 ASC，里面：
   - 装了 AttributeSet（Health=100, Mana=100）     ← 你的 LyraHealthSet
   - 授予了 GA_Heal（治疗技能）                    ← AbilitySet 批量给的
   - InitAbilityActorInfo 告诉 ASC "你是谁、控制谁"

② 玩家按 H → ASC 尝试激活 GA_Heal
   - GA 检查：蓝够吗？有沉默标签吗？冷却好了吗？
   - 通过 → 进入技能逻辑

③ GA 发出一个 GE（治疗 50 点）
   - 造 spec → SetByCaller 塞数值 50 → ApplyGameplayEffectSpecToSelf
   - （这就是你见过的 LyraCheatManager.cpp:338-350）

④ GE 改属性
   - GE 不直接改 Health，而是写 Healing 这个 Meta 属性 = 50
   - PostGameplayEffectExecute 把 Healing 折算进 Health：
     SetHealth(Clamp(GetHealth() + GetHealing(), 0, MaxHealth))
   - Healing 清零

⑤ SetHealth 走 ASC → 数值变化
   - 服务器数值更新 → ReplicatedUsing 同步到客户端
   - OnHealthChanged 广播 → UI 血条刷新
   - GameplayCue 播治疗特效（客户端）

⑥ 结束
   - GE 是 Instant（瞬时），执行完就结束
   - GA 进入冷却（又是一个 GE）
   - 标签/临时状态按需移除
```

**这一条链里，你之前问的每个东西都对上号了**：
- 标签（21-30 行）→ ②里检查"有沉默吗"
- ATTRIBUTE_ACCESSORS（55-63 行）→ ④里的 `GetHealth/SetHealth`
- Healing Meta 属性 → ④的临时记账本
- 网络同步 → ⑤

---

## 四、四个部件分别干嘛（再展开一点）

### 4.1 ASC（总管）

- 挂在角色上（`ALyraPlayerState` 上有，权威源 `LyraPlayerState.cpp:171-172`）
- 初始化：`InitAbilityActorInfo(Owner, Avatar)`——告诉它"数据归谁、身体是谁"（`LyraPlayerState.cpp:172`）
- 授予技能：`GiveAbility(Spec)`（`LyraAbilitySet.cpp:120`）
- 激活技能、应用 GE、管标签、管网络复制——全找它

**为什么 ASC 在 PlayerState 上（不是 Pawn 上）**：玩家换角色（死亡重生）时 Pawn 会换，但技能/属性要保留——放 PlayerState 上就不会丢。

### 4.2 GA（技能）

- 基类 `ULyraGameplayAbility`（权威源 `Abilities/LyraGameplayAbility.h:101`）
- 一个技能一个类：跳跃、交互、治疗、 Reset、死亡…
- 管的是"**能不能放**（消耗、冷却、条件）+ **放的时候做什么**"
- 由 `AbilitySet` 批量授予（`LyraAbilitySet.cpp:104-126`）

### 4.3 GE（效果）

- **数据资产**（编辑器里配），不是代码
- 管"**数值怎么变**"：加血、扣蓝、加 buff、持续伤害、冷却
- 三个关键设置：
  - Duration Policy：Instant（瞬时）/ Infinite（永久）/ HasDuration（持续）
  - Modifier：改哪个属性、加多少
  - SetByCaller：数值由调用方传（同一个 GE 能传不同值）

### 4.4 AttributeSet（属性集）

- 存数值的容器（你的 `ULyraHealthSet`）
- 每个角色一份，挂 ASC 上
- 属性用 `FGameplayAttributeData`（Base + Current 两个值）
- 靠 `ATTRIBUTE_ACCESSORS` 生成 `Get/Set/Init` 函数
- Meta 属性（Healing/Damage）做"临时记账本"，在钩子里结算

---

## 五、两个辅助概念

### 5.1 GameplayTag（标签）

- 不是数值，是**名字/分类**（全局注册的字符串路径）
- 用途：技能分类、状态标记（免疫、自爆）、消息频道、条件判断
- 你问的 5 个标签、Boolean 判断，全属这类

### 5.2 GameplayCue（表现）

- 只管**看得见听得到的东西**：粒子、音效、震屏
- 服务器不播，客户端收到"cue 事件"自己播——省网络带宽
- 权威源里有 `GCN_Character_Heal`（治疗特效）、`CS_Character_Heal`（震屏）

---

## 六、为什么要这么拆（GAS 的价值）

| 拆开前的痛点 | GAS 怎么解决 |
|---|---|
| 每个技能重复写"查蓝/扣蓝/检查条件" | GA 基类统一管消耗、冷却、条件 |
| 数值改动散落各处 | GE 是数据资产，编辑器里集中配 |
| 联机同步自己写 | ASC 统一处理复制、预测 |
| 加血/伤害的特效音效混在逻辑里 | GameplayCue 独立管表现 |
| 技能和状态硬编码，加新技能要改一堆 | 标签 + 数据驱动，加内容不改代码 |

**一句话**：GAS 用"**标准化分工**"换"**少写重复代码 + 联机自动搞定**"。代价是初学绕——你现在觉得晕，是因为它把一个简单动作拆到了 4 个部件里。

---

## 七、一张图记全

```
┌─────────────────────────────────────────────┐
│  ASC（AbilitySystemComponent）= 总管         │
│  挂在 PlayerState 上，换 Pawn 不丢           │
├─────────────────────────────────────────────┤
│                                             │
│  GA（技能）          GE（效果）               │
│  "能做什么"    →→→   "数值怎么变"             │
│  Jump/Heal/Interact   Instant/Duration/Modifier│
│       │                    │                  │
│       │ 释放               │ 修改              │
│       ▼                    ▼                  │
│  AttributeSet（属性集）= 数值仓库              │
│  Health/Mana/Healing/Damage                  │
│  Get/Set/Init 由 ATTRIBUTE_ACCESSORS 生成      │
│                                             │
│  Tag（标签）= 分类/状态   Cue（表现）= 特效音效  │
└─────────────────────────────────────────────┘
         │
         └─→ ReplicatedUsing 自动同步客户端 → UI 刷新
```

---

## 八、几个要记住的点

1. **四个部件**：ASC（总管）、GA（能做什么）、GE（数值怎么变）、AttributeSet（数值存哪）。
2. **两个辅助**：Tag（标签/状态）、Cue（特效音效，客户端播）。
3. **一条链**：初始化 ASC → 激活 GA → 发 GE → 改 AttributeSet → 同步 + 播 Cue。
4. **ASC 放 PlayerState**（不是 Pawn）——换角色不丢技能属性。
5. **GE 是资产不是代码**——策划在编辑器配数值。
6. **GE 改属性走 Meta 属性结算**——Healing/Damage 是临时记账本，用清零。
7. **你之前问的每样都是零件**：标签 = Tag，`ATTRIBUTE_ACCESSORS` = AttributeSet 的存取函数，治疗 = GA 发 GE 改属性。

---

## 依据清单

**你的还原工程（已建的零件）**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h:21-30,55-63` —— 标签声明 + `ATTRIBUTE_ACCESSORS`
- 同文件 `.cpp:25-34,115-196` —— 标签定义 + 治疗/伤害结算
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameData.h:44-49` —— 伤害/治疗 GE 配置

**权威源（5.6，ASC / GA / AbilitySet 还没复刻到你的工程）**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Player\LyraPlayerState.cpp:162-172` —— ASC 在 PlayerState + `InitAbilityActorInfo`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraAbilitySet.cpp:104-126` —— `GiveAbility` 批量授予技能
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility.h:101` —— GA 基类
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraAbilitySystemComponent.cpp:39-47` —— ASC 初始化
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Player\LyraCheatManager.cpp:338-350` —— 治疗 GE 调用（链的第③步）

**相关答疑（本总纲的零件，逐个讲透）**
- `GAS治疗从零讲透_一步步加.md` —— 属性层到 GE 的四层拆解
- `ATTRIBUTE_ACCESSORS最简单例子_一个Health走完.md` —— AttributeSet 的 4 个函数
- `一个标签的完整一生_以Gameplay_Damage为例.md` —— Tag 的创建/使用/判断/结束
- `HealthSet五个标签声明定义是干嘛的.md` —— 5 个标签的用途
