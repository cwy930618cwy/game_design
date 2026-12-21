# `LyraGameplayTags` 太多了：只选三个讲用在哪

> 35 个标签看晕？就记这三个——**输入、初始化、作弊**，各代表一类用法。

---

## 这个文件是什么

```
LyraGameplayTags.h  → 35 行 UE_DECLARE_GAMEPLAY_TAG_EXTERN（声明"有这些标签"）
LyraGameplayTags.cpp → 35 行 UE_DEFINE_GAMEPLAY_TAG_COMMENT（定义 + 注册字符串路径）
```

和之前讲的 `TAG_Gameplay_Damage` 一样：**`.h` 声明、`.cpp` 定义**，只是这里包在 `namespace LyraGameplayTags` 里，用的时候要写 `LyraGameplayTags::XXX`。

---

## ① `InitState_Spawned` —— 初始化状态机

**定义**（`.cpp:50`）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_Spawned, "InitState.Spawned", "1: Actor/component has initially spawned...");
```

**用在哪**（`LyraGameInstance.cpp:157-159`）：

```cpp
// 注册初始化状态的先后顺序
ComponentManager->RegisterInitState(LyraGameplayTags::InitState_Spawned, false, FGameplayTag());
ComponentManager->RegisterInitState(LyraGameplayTags::InitState_DataAvailable, false,
                                    LyraGameplayTags::InitState_Spawned);  // ← 依赖 Spawned
```

**干嘛的**：告诉初始化管理器"有四步，第 2 步要等第 1 步完成"。四个标签（`Spawned`→`DataAvailable`→`DataInitialized`→`GameplayReady`）就是**四道关卡的名字**。

**代表一类用法**：用标签当**状态机的阶段 ID**。

---

## ② `Cheat_GodMode` —— 无敌判断

**定义**（`.cpp:71`）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cheat_GodMode, "Cheat.GodMode", "GodMode cheat is active on the owner.");
```

**用在哪**（`LyraHealthSet.cpp:135,172`）：

```cpp
// 扣血前判断：目标有 GodMode 标签 → 免疫（自爆除外）
if (Data.Target.HasMatchingGameplayTag(LyraGameplayTags::Cheat_GodMode) && !bIsDamageFromSelfDestruct)
{
    Data.EvaluatedData.Magnitude = 0.0f;   // 伤害清零
}
```

**干嘛的**：开了无敌的玩家身上挂这个标签，扣血代码一看"有 GodMode"就不扣——**用标签当"开关/状态标记"**。

**代表一类用法**：用标签当**布尔状态**（有/没有）。

---

## ③ `SetByCaller_Heal` —— 治疗数值的 key

**定义**（`.cpp:68`）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_Heal, "SetByCaller.Heal", "SetByCaller tag used by healing gameplay effects.");
```

**用在哪**（权威源 `LyraCheatManager.cpp:347`）：

```cpp
// 治疗 GE 调用：用这个标签当 key，把"加多少"塞进 GE
SpecHandle.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Heal, HealAmount);
```

**干嘛的**：GE 是资产，里面写"我要一个叫 `SetByCaller.Heal` 的数"；调用方按这个标签把数值填进去。**同一个 GE 传 50 就加 50，传 100 就加 100**。

**代表一类用法**：用标签当**参数的 key**（传递数值）。

---

## 三个标签三类用法（这就是全部套路）

| 标签 | 当什么用 | 代码怎么写 |
|---|---|---|
| `InitState_Spawned` | **阶段 ID**（状态机） | `RegisterInitState(标签, ...)` |
| `Cheat_GodMode` | **状态开关**（有/没有） | `HasMatchingGameplayTag(标签)` |
| `SetByCaller_Heal` | **参数 key**（传数值） | `SetSetByCallerMagnitude(标签, 数值)` |

**剩下 32 个标签全是这三类**——看名字就知道属于哪种：
- `Ability.ActivateFail.*` → 失败原因 ID
- `InputTag.*` → 输入动作 ID
- `GameplayEvent.*` → 事件名
- `Status.*` → 状态开关
- `Movement.Mode.*` → 移动模式 ID

---

## 一句话记住

> **标签就是"起名字"**：给阶段、状态、参数起个全局唯一的名字，各处代码按名字认领。`InitState_Spawned` 是阶段名，`Cheat_GodMode` 是开关名，`SetByCaller_Heal` 是参数名——三类用法覆盖全部 35 个。

---

## 依据清单

- `e:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraGameplayTags.h:40,54,76` —— 三个标签的声明
- 同目录 `.cpp:39,50,68,71` —— 三个标签的定义（字符串路径）
- `System\LyraGameInstance.cpp:157-159` —— `InitState_Spawned` 使用
- `AbilitySystem\Attributes\LyraHealthSet.cpp:135,172` —— `Cheat_GodMode` 使用
- 权威源 `Player\LyraCheatManager.cpp:347` —— `SetByCaller_Heal` 使用

**相关**：`Gameplay_Damage这些字符串标签名在哪.md`（标签字符串的注册机制）、`HealthSet五个标签声明定义是干嘛的.md`（另一组标签的用途）
