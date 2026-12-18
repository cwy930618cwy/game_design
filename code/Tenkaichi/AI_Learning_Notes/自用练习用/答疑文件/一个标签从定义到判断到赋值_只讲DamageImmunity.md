# 只讲一个标签：`TAG_Gameplay_DamageImmunity` 从定义到判断

> 疑问来源：`Gameplay_Damage这些字符串标签名在哪.md:39-40`，你圈了 `TAG_Gameplay_Damage` 和 `TAG_Gameplay_DamageImmunity`，说"单独讲一个、举例那里调用那里赋值"。
>
> **这份只讲 `TAG_Gameplay_DamageImmunity`（你圈的第 40 行），其他 4 个标签一律不提。**

---

## 〇、先给你最想要的答案（一句话）

```
定义：LyraHealthSet.cpp:28   → 创建标签 "Gameplay.DamageImmunity"
判断：LyraHealthSet.cpp:124  → if (目标身上有这个标签) { 不扣血 }
赋值：★ C++ 里根本没有！★   → 谁给目标挂上这个标签？Lyra 的 C++ 源码里找不到
```

**你晕，是因为你在找"哪里给它赋值"——而答案会让你 surprising：Lyra 的 C++ 代码里没有任何一行给它赋值。** 它靠的是资产（GE/蓝图）配置，或者 GAS 的"给目标挂标签"机制。下面一层层说。

---

## 一、定义（出生）

`LyraHealthSet.h:24` 声明 + `LyraHealthSet.cpp:28` 定义：

```cpp
// .h:24  声明"有这个全局变量"
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_DamageImmunity);

// .cpp:28  创建变量 + 把字符串注册进引擎
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_DamageImmunity, "Gameplay.DamageImmunity");
```

这一行的效果（前面答疑讲过）：程序启动时造出一个全局 `FNativeGameplayTag` 变量，名字叫 `TAG_Gameplay_DamageImmunity`，肚子里装着字符串 `"Gameplay.DamageImmunity"`，并注册进引擎标签管理器。

**到这一步，它只是"一个存在的标签名字"**——还没有挂到任何人身上，不会改变任何行为。

---

## 二、判断（这就是它的用途）

唯一使用点：`LyraHealthSet.cpp:124`，在 `PreGameplayEffectExecute`（GE 执行**之前**的拦截函数）里：

```cpp
// LyraHealthSet.cpp:121-130（精简）
// 判断①：这次伤害是不是自爆
const bool bIsDamageFromSelfDestruct =
    Data.EffectSpec.GetDynamicAssetTags().HasTagExact(TAG_Gameplay_DamageSelfDestruct);

// 判断②：目标身上有没有"伤害免疫"标签，且不是自爆
if (Data.Target.HasMatchingGameplayTag(TAG_Gameplay_DamageImmunity) && !bIsDamageFromSelfDestruct)
{
    // 有免疫 → 把伤害量改成 0 → 拦截
    Data.EvaluatedData.Magnitude = 0.0f;
    return false;
}
```

### 2.1 这一行逐段拆

```cpp
Data.Target                                    // 被扣血的对象（ASC）
    .HasMatchingGameplayTag(                   // 问 ASC："你身上挂着这些标签吗？"
        TAG_Gameplay_DamageImmunity            // 要查的标签：Gameplay.DamageImmunity
    )
```

**翻译成人话**：*"被打的这个人，身上有没有挂 `Gameplay.DamageImmunity` 这个标签？"*

- 有 → 条件成立 → 伤害改成 0、`return false`（GE 不执行）→ **不掉血**
- 没有 → 条件不成立 → 继续往下走 → 正常扣血

### 2.2 为什么写在 `PreGameplayEffectExecute`

这个函数是 GAS 的**拦截钩子**——GE 真正改属性**之前**调用。在这里把 `Magnitude` 改成 0 并 `return false`，伤害就**根本不会发生**，比事后加回来干净。

| 钩子 | 时机 | 这里用它干嘛 |
|---|---|---|
| `PreGameplayEffectExecute`（`.h:88`） | GE 改属性**之前** | 判断免疫 → 拦截（把伤害清零） |
| `PostGameplayEffectExecute`（`.h:90`） | GE 改属性**之后** | 把 Damage 折算进 Health、广播事件 |

---

## 三、赋值 —— 你找了半天找不到的东西

### 3.1 残酷的真相：C++ 里没有

我把整个权威源 `E:\ue5\LyraStarterGame5.6\LyraStarterGame` 全搜了一遍，`TAG_Gameplay_DamageImmunity` 只出现 3 次：

| 位置 | 是什么 |
|---|---|
| `LyraHealthSet.h:17` | 声明 |
| `LyraHealthSet.cpp:16` | 定义 |
| `LyraHealthSet.cpp:82` | **判断**（你看到的那行） |

**没有第 4 次——没有任何一行"给它赋值/挂到目标身上"。**

对比另一个标签 `TAG_Gameplay_DamageSelfDestruct` 就很清楚：它有 `LyraHealthComponent.cpp:299` 的 `Spec->AddDynamicAssetTag(...)` 明确赋值。而免疫标签没有。

### 3.2 那"免疫"状态到底怎么来的

答案：**不是 C++ 代码挂的，是资产配置的**。GAS 里给对象挂标签有两条路：

**路线 A：GE 资产的 GrantedTags（最可能）**

策划在编辑器里建一个"免疫 Buff"GE 资产，在它的 `GrantedTags`（授予标签）里填上 `Gameplay.DamageImmunity`。谁吃了这个 GE（技能/道具），ASC 就自动获得这个标签，直到 GE 结束。

```
GE_ImmuneBuff 资产（编辑器里配）
  ├─ Duration: 5秒
  └─ GrantedTags: Gameplay.DamageImmunity    ← 这就是"赋值"
       ↓ 角色吃了这个 GE
角色 ASC 身上就有了这个标签
       ↓ 挨打时
LyraHealthSet.cpp:124 判断命中 → 不扣血
```

**路线 B：C++ 运行时调用（Lyra 没用，但你可以这么写）**

```cpp
// 给目标挂上免疫标签
ASC->AddLooseGameplayTag(TAG_Gameplay_DamageImmunity);
// 或
ASC->AddTag(FGameplayTag::RequestGameplayTag(FName("Gameplay.DamageImmunity")));
```

**关键区别**：

| | 路线 A（GE 资产配置） | 路线 B（C++ 调用） |
|---|---|---|
| 写在哪 | 编辑器里配 GE 资产 | 代码里写 |
| 谁来做 | 策划 | 程序 |
| Lyra 用了吗 | 是（标签就是给资产用的） | 这个标签没用 |
| 你去哪找赋值 | **去 Content 里找 GE 资产，源码里找不到** | 搜 `AddLooseGameplayTag` |

### 3.3 还有一个证据：测试代码里也只有"判断"

权威源 ShooterTests 插件里（`ShooterTestsMapTests.cpp:106,115`）：

```cpp
.StartWhen([this]() { return !AbilitySystemComponent->HasMatchingGameplayTag(TAG_Gameplay_DamageImmunity); })
```

测试也在**等这个标签消失**（`!HasMatchingGameplayTag`）——说明它确实是"某个东西挂上去、会消失的临时状态"，符合 GE 授予标签的行为（GE 结束 → 标签移除）。

---

## 四、完整链路：一句话讲清"定义→赋值→判断→效果"

```
① 定义（出生）
   LyraHealthSet.cpp:28
   UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_DamageImmunity, "Gameplay.DamageImmunity")
   → 引擎里注册了 "Gameplay.DamageImmunity" 这个标签

② 赋值（挂到角色身上）—— ★ 不在 C++
   编辑器里某个 GE 资产（如免疫 Buff）的 GrantedTags 配了它
   → 角色吃了 GE → ASC 身上挂上这个标签

③ 判断（挨打时）
   LyraHealthSet.cpp:124
   if (Data.Target.HasMatchingGameplayTag(TAG_Gameplay_DamageImmunity) && ...) 
   → 问 ASC："你有这个标签吗？" → 有

④ 效果（拦截）
   Data.EvaluatedData.Magnitude = 0.0f;
   return false;
   → 伤害被清零，GE 不执行 → 不掉血
```

---

## 五、和"自爆标签"的对照（为什么说这个标签特殊）

你的直觉"总得有个地方赋值吧"是对的——只是这个标签的赋值藏在资产里。对照同文件另一个标签就明白了：

| | `TAG_Gameplay_DamageImmunity`（你问的） | `TAG_Gameplay_DamageSelfDestruct`（对照） |
|---|---|---|
| 定义 | `.cpp:28` | `.cpp:30` |
| **赋值** | **资产里配（C++ 找不到）** | **C++ 明确写**：`LyraHealthComponent.cpp:299` `Spec->AddDynamicAssetTag(...)` |
| 判断 | `.cpp:124` 查目标身上有没有 | `.cpp:121` 查伤害 GE 上有没有 |
| 含义 | 目标的状态："我免疫" | 伤害的标记："这次是自爆" |

**注意一个精妙设计**：`.cpp:124` 的判断是 `有免疫 && !自爆`——**自爆无视免疫**。所以即使目标挂了免疫标签，自爆伤害照样扣血（防止玩家用免疫躲掉"掉出世界"的自爆惩罚）。

---

## 六、几个要记住的点

1. **这个标签只做一件事**：判断"目标是否免疫伤害"（`.cpp:124`），有就不扣血。
2. **判断写法**：`Data.Target.HasMatchingGameplayTag(TAG_Gameplay_DamageImmunity)`——问 ASC 身上有没有这个标签。
3. **赋值不在 C++**：全权威源只出现 3 次（声明、定义、判断），没有赋值。
4. **赋值在资产里**：GE 的 `GrantedTags` 配了它，角色吃了 GE 就挂上；或在 C++ 用 `AddLooseGameplayTag`（Lyra 没用）。
5. **判断在 `Pre` 钩子**：GE 执行**前**拦截，把伤害清零 + `return false`。
6. **自爆无视免疫**：判断里 `&& !bIsDamageFromSelfDestruct`（`.cpp:124`）。
7. **找不到的赋值别硬找 C++**：去 Content 里翻 GE 资产，或用 `AddLooseGameplayTag` 全局搜。

---

## 依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h:24` —— 声明
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.cpp:28` —— 定义
- 同文件 `:115-145` —— `PreGameplayEffectExecute` 中的判断（`:124` 免疫判断）
- 同文件 `:156-196` —— `PostGameplayEffectExecute`（折算与广播）

**权威源（5.6）**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h:17` / `.cpp:16,82` —— 该标签全部 3 处出现（声明/定义/判断）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Character\LyraHealthComponent.cpp:299` —— 对照：自爆标签的 C++ 赋值（`AddDynamicAssetTag`）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Plugins\GameFeatures\ShooterTests\Source\ShooterTestsRuntime\Private\ShooterTestsMapTests.cpp:106,115` —— 测试里等这个标签消失

**相关答疑**
- `Gameplay_Damage这些字符串标签名在哪.md` —— 字符串路径的注册机制（本份只讲一个标签的完整链路）
- `HealthSet五个标签声明定义是干嘛的.md` —— 5 个标签各自的用途总览
