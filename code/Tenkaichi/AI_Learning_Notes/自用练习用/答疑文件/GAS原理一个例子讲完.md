# GAS 原理：一个例子讲完

> 不列四个部件、不画大图。就一个例子：**给角色加 50 点血**。看完这个，GAS 就通了。

---

## 先看这四行代码（加血的全过程）

```cpp
void Heal50(UAbilitySystemComponent* ASC)
{
    // ① 造一份"加血说明书"（GE = 治疗效果）
    FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(HealGE, 1.f, ASC->MakeEffectContext());

    // ② 在说明书上写"加 50"（SetByCaller 传数值）
    Spec.Data->SetSetByCallerMagnitude(TAG_Heal, 50.f);

    // ③ 把说明书贴到自己身上（执行治疗）
    ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());

    // ④ 血自动变了，UI 自动刷新，客户端自动同步 —— 都不用你写
}
```

**就三步**：造说明书 → 写加多少 → 贴身上。剩下的 GAS 全帮你做了。

---

## 这三步里藏着 GAS 的全部

| 你写的代码 | 背后的 GAS 部件 | 它在干嘛 |
|---|---|---|
| `HealGE` | **GE**（效果） | 那份"说明书"，编辑器里配好的 |
| `MakeOutgoingSpec` | **ASC**（总管） | 角色身上的总管，负责收发 |
| `50.f` | **AttributeSet**（属性） | 血量的数值，最后被改成 +50 |
| `ApplyGameplayEffectSpecToSelf` | 一步触发全部 | 改数值 + 同步 + 刷 UI |

**GAS 是什么**：就是把"加血"这件事，从你自己写 `Health += 50` 变成**填一张表（GE）交给总管（ASC）执行**——好处是联机同步、UI 刷新、技能条件这些**不用你管了**。

---

## 那"技能"和"标签"在哪

上面例子里没直接写技能（GA），因为**技能就是调用上面那个函数的东西**：

```cpp
// 玩家按 H → 技能（GA）触发 → 调上面的 Heal50
void ULyraGameplayAbility_Heal::ActivateAbility(...)
{
    Heal50(ASC);   // 技能里就这一句，剩下 GAS 处理
}
```

标签（`TAG_Heal`）就是第②步那个"50"的**名字**——GE 里写"我要一个叫 `TAG_Heal` 的数"，调用方按这个名字把 50 填进去。同一个 GE，填 50 就加 50，填 100 就加 100。

---

## 一句话记住

> **GAS = 你告诉它"用什么效果(GE)、加多少数值"，它帮你把数值改了、联机同步了、UI 刷了。**
>
> 技能（GA）只是"什么时候调用它"的外壳。

---

## 对照你见过的真实代码

权威源 `LyraCheatManager.cpp:338-350` 的治疗函数，和上面**一模一样**：

```cpp
// 拿 GE 类 → 造 Spec → 塞数值 → 应用
TSubclassOf<UGameplayEffect> HealGE = ...HealGameplayEffect_SetByCaller;
FGameplayEffectSpecHandle SpecHandle = LyraASC->MakeOutgoingSpec(HealGE, 1.0f, ...);
SpecHandle.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Heal, HealAmount);
LyraASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
```

四行就是 GAS 的核心。**你之前问的标签、属性、ATTRIBUTE_ACCESSORS，全是为这四行服务的零件。**

---

## 依据清单

- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Player\LyraCheatManager.cpp:338-350` —— 真实治疗调用（四步）
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameData.h:49` —— `HealGameplayEffect_SetByCaller` 配置
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraGameplayTags.cpp:68` —— `SetByCaller_Heal` 标签

**相关**：`GAS治疗从零讲透_一步步加.md`（同一段代码，更详细的四层拆解）
