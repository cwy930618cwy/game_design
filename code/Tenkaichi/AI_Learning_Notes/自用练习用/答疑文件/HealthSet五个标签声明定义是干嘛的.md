# `LyraHealthSet` 头 + cpp 里这 5 个标签在干嘛

> 疑问来源：
> - `LyraHealthSet.h:21-30` —— 5 行 `UE_DECLARE_GAMEPLAY_TAG_EXTERN`
> - `LyraHealthSet.cpp:25-34` —— 5 行 `UE_DEFINE_GAMEPLAY_TAG`
>
> **一句话结论**：这 10 行是在**创建 5 个全局可用的"标签常量"**，给"伤害系统里的各种特殊情况"起名字。
> - `.h` 的 5 行 = **声明**（告诉别的 .cpp："有这 5 个变量"）
> - `.cpp` 的 5 行 = **定义**（真正创建变量，绑定字符串路径，如 `"Gameplay.Damage"`）
>
> 它们不是属性、不是函数、不是治疗逻辑——只是**5 个全局名字**，后面扣血逻辑靠它们判断"这是不是自爆伤害""目标有没有免疫""要不要广播伤害消息"。

---

## 一、为什么需要"标签"这个东西（先讲 why）

看你熟悉的做法：判断"是不是自爆伤害"，普通人会写：

```cpp
if (DamageType == EDamageType::SelfDestruct) { ... }
```

GAS 里不用枚举，用 **GameplayTag**——本质是**带层级路径的字符串**（`"Gameplay.Damage.SelfDestruct"`）。为什么：

| | 枚举 `EDamageType` | GameplayTag |
|---|---|---|
| 谁能扩展 | 改 C++ 枚举 | 在编辑器里直接加新标签，不改代码 |
| 层级关系 | 没有 | 有点号分层（`Gameplay.Damage.SelfDestruct` 属于 `Gameplay.Damage`） |
| 跨系统共享 | 要 include 枚举定义 | 标签管理器全局注册，谁都能按名字查 |
| 蓝图/资产能用 | 要转 | GE 资产里直接选标签 |

**原生标签（NativeGameplayTag）**是其中"在 C++ 里定义、编译时就确定"的一种——你圈的这 5 个就是。

---

## 二、这 10 行是"声明 + 定义"的固定配对

### 2.1 头文件 5 行 = 声明

```cpp
// LyraHealthSet.h:22
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_Damage);
// 展开 = extern FNativeGameplayTag TAG_Gameplay_Damage;
```

**只说"有这么个变量，定义在别处"**，不创建实体。作用在**别的 .cpp**：include 这个头文件后，就能用 `TAG_Gameplay_Damage` 这个名字。

### 2.2 cpp 5 行 = 定义（真正创建）

```cpp
// LyraHealthSet.cpp:26
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_Damage, "Gameplay.Damage");
// 展开 ≈ FNativeGameplayTag TAG_Gameplay_Damage(...模块名..., "Gameplay.Damage", ...);
```

**这才真正创建了变量**，并把它注册进标签管理器——程序启动时 `"Gameplay.Damage"` 这个标签就存在了。

### 2.3 配对关系（缺一不可）

| 情况 | 结果 |
|---|---|
| `.h` 声明 + `.cpp` 定义（你的写法） | ✅ 全工程都能用 |
| 只有 `.cpp` 定义，`.h` 没声明 | ❌ 别的 .cpp 用了编译报错"未声明的标识符" |
| `.h` 声明了，`.cpp` 忘了定义 | ❌ 链接报错 `unresolved external` |
| 改成 `UE_DEFINE_GAMEPLAY_TAG_STATIC` | 只在本 .cpp 能用（不需要 .h 声明）|

> 这套机制和之前答疑 `UE_DECLARE_GAMEPLAY_TAG_EXTERN有他没他举例.md` 讲的是同一个——那份讲单条，这份讲这 5 条分别干嘛用。

---

## 三、这 5 个标签各自是什么、在哪用

| 变量名 | 标签路径（字符串） | 干嘛的 | 用在哪（你的工程） |
|---|---|---|---|
| `TAG_Gameplay_Damage` | `"Gameplay.Damage"` | 标记"这是伤害" | 只在 h/cpp 定义；GE 资产里用字符串路径引用 |
| `TAG_Gameplay_DamageImmunity` | `"Gameplay.DamageImmunity"` | 目标身上的**免疫标记** | `LyraHealthSet.cpp:124` — 有它就不扣血 |
| `TAG_Gameplay_DamageSelfDestruct` | `"Gameplay.Damage.SelfDestruct"` | 标记"这是自爆伤害" | `LyraHealthSet.cpp:121,163` — 自爆无视免疫和 GodMode |
| `TAG_Gameplay_FellOutOfWorld` | `"Gameplay.Damage.FellOutOfWorld"` | 标记"掉出世界" | 权威源 `LyraHealthComponent.cpp:303` 加到 GE 上（本工程待复刻到那一步） |
| `TAG_Lyra_Damage_Message` | `"Lyra.Damage.Message"` | 伤害消息的**频道名** | `LyraHealthSet.cpp:196` — `Message.Verb = 它`，广播给其他系统 |

### 3.1 用得最多的两个：免疫 + 自爆

`LyraHealthSet.cpp:121-124`（`PreGameplayEffectExecute`，GE 执行前拦截）：

```cpp
// 看这次伤害有没有"自爆"标签
const bool bIsDamageFromSelfDestruct =
    Data.EffectSpec.GetDynamicAssetTags().HasTagExact(TAG_Gameplay_DamageSelfDestruct);

// 目标有"伤害免疫"标签，且不是自爆 → 把伤害改成 0，拦截
if (Data.Target.HasMatchingGameplayTag(TAG_Gameplay_DamageImmunity) && !bIsDamageFromSelfDestruct)
{
    Data.EvaluatedData.Magnitude = 0.0f;
    return false;
}
```

**翻译成人话**：
- 目标挂了 `Gameplay.DamageImmunity` → 普通伤害免疫
- 但自爆（`Gameplay.Damage.SelfDestruct`）**无视免疫**——防止玩家靠免疫作弊不掉出世界
- `LyraHealthSet.cpp:170-175` 的 GodMode 也是同样逻辑：自爆除外

**这就是标签的价值**：不用写枚举，只要在 GE 上打一个标签、在目标身上打一个标签，扣血逻辑就能按规则拦截。

### 3.2 消息频道：`TAG_Lyra_Damage_Message`

`LyraHealthSet.cpp:196`：

```cpp
FLyraVerbMessage Message;
Message.Verb = TAG_Lyra_Damage_Message;   // ← 用标签当消息类型
...
MessageSystem.BroadcastMessage(Message.Verb, Message);
```

**干嘛的**：扣血时广播一条"伤害消息"，其他系统（如伤害日志调试器、成就系统）可以**订阅这个标签**来监听所有伤害事件。权威源里 `LyraDamageLogDebuggerComponent.cpp:26` 就是 `RegisterListener(TAG_Lyra_Damage_Message, ...)`。

**好处**：扣血代码**不需要知道谁在听**——新加一个伤害统计系统，只要订阅这个标签，扣血代码一个字都不用改。

---

## 四、有他没它区别

### 4.1 没有"原生标签"机制（用字符串硬写）

```cpp
if (Data.EffectSpec.GetDynamicAssetTags().HasTagExact(
        FGameplayTag::RequestGameplayTag(FName("Gameplay.Damage.SelfDestruct"))))
{ ... }

Message.Verb = FGameplayTag::RequestGameplayTag(FName("Lyra.Damage.Message"));
```

问题：
- **每次都按字符串查表**，有运行时开销
- **拼错字符串不报错**——`"Gameplay.Damge.SelfDestruct"` 编译能通过，运行时才发现不生效
- 标签改路径要**满工程搜字符串替换**

### 4.2 有原生标签（你现在的写法）

```cpp
// .h 声明 → .cpp 定义 → 全工程直接用变量
if (...HasTagExact(TAG_Gameplay_DamageSelfDestruct)) { ... }
Message.Verb = TAG_Lyra_Damage_Message;
```

好处：
- **编译期变量**，拼写错误直接编译报错
- 变量在程序启动时注册一次，用的时候**直接引用**，不反复查表
- 改路径只改 `.cpp` 一处
- 蓝图/资产里也能选到同名标签（因为已注册进标签管理器）

### 4.3 只有 `.h` 没有 `.cpp`（忘定义）

别的 .cpp include 头文件后能用这个名字编译通过，但**链接时报 `unresolved external symbol`**——因为变量实体不存在。

### 4.4 只有 `.cpp` 没有 `.h`（忘声明）

本 .cpp 里能用（`LyraHealthSet.cpp:121,124,163,196` 就是在本文件内用），但**别的 .cpp 用不了**（权威源的 `LyraDamageLogDebuggerComponent.cpp` 就单独又写了一遍 `UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_Damage_Message)` 才能用）。

---

## 五、和"属性"的区别（别把标签和属性搞混）

你上一份答疑问的是 `ATTRIBUTE_ACCESSORS`（Health / Healing / Damage），这次是标签——两者完全不同：

| | 属性（Health / Damage / Healing） | 标签（这 5 个 TAG_） |
|---|---|---|
| 本质 | `FGameplayAttributeData`（有数值） | `FNativeGameplayTag`（只是名字） |
| 存在哪 | 每个角色的 AttributeSet 里（每个角色一份） | 全局唯一（全工程共享一个变量） |
| 能改吗 | 能（治疗/伤害改数值） | 不能（常量，只用来比较/标记） |
| 干嘛用 | 存"当前生命 100"这种**数据** | 标记"这次是伤害""目标免疫"这种**类型** |
| 定义处 | `.h:105-135` 的 UPROPERTY | `.h:22-30` 声明 + `.cpp:26-34` 定义 |

**一句话**：属性是"**数值**"，标签是"**名字/分类**"。扣血时两者配合——标签决定"该不该扣"，属性决定"扣多少、扣完剩多少"。

---

## 六、几个要记住的点

1. **`.h` 5 行是声明**（`extern`），**`.cpp` 5 行是定义**（创建变量 + 注册字符串路径）——必须配对。
2. **本质是 5 个全局常量**，值是带路径的标签（如 `"Gameplay.Damage.SelfDestruct"`）。
3. **`TAG_Gameplay_DamageImmunity`** → 目标身上有它就不扣血（`.cpp:124`）。
4. **`TAG_Gameplay_DamageSelfDestruct`** → 标记自爆，**无视免疫和 GodMode**（`.cpp:121,163,170`）。
5. **`TAG_Lyra_Damage_Message`** → 伤害消息的频道名，扣血时广播，别的系统订阅（`.cpp:196`）。
6. **`TAG_Gameplay_Damage` / `TAG_Gameplay_FellOutOfWorld`** → 本工程暂时只定义，权威源里由 GE/HealthComponent 使用（待后续轮次复刻到）。
7. **原生标签 vs 硬写字符串**：前者编译期检查、全局注册、改一处即可；后者拼错不报错、每次查表。
8. **标签 ≠ 属性**：标签是名字（分类），属性是数值（状态）。

---

## 依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h:21-30` —— 疑问处（5 行声明）
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.cpp:25-34` —— 疑问处（5 行定义）
- 同文件 `:115-145` —— `PreGameplayEffectExecute` 用免疫/自爆标签拦截
- 同文件 `:157-196` —— `PostGameplayEffectExecute` 用自爆标签 + 广播伤害消息
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\GameplayMessageProcessor.cpp:40` —— 消息监听器解绑（消息系统配套）

**权威源（5.6）**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h:16-20` —— 权威源多了 `LYRAGAME_API` 导出
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraDamageLogDebuggerComponent.cpp:12,26` —— 另一个文件单独声明并订阅 `TAG_Lyra_Damage_Message`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Character\LyraHealthComponent.cpp:299,303` —— 给 GE 加自爆 / 掉出世界标签

**相关答疑**
- `UE_DECLARE_GAMEPLAY_TAG_EXTERN有他没他举例.md` —— 单条标签的声明/定义机制（本份讲 5 条的实际用途）
- `GAS治疗从零讲透_一步步加.md` —— 属性 + GE + Meta 属性的完整链路
