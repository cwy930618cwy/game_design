# 一个标签的完整一生：创建 → 使用 → 判断 → 结束

> 疑问来源：`LyraHealthSet.cpp:26`
> ```cpp
> UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_Damage, "Gameplay.Damage");
> ```
>
> 这次**只用一个标签 `TAG_Gameplay_Damage`**，写一个最简单的完整例子：从它出生，到挂到角色身上，到被判断，到最后移除。全程用**查过的真实 API**（引擎 5.6），不编造函数名。

---

## 〇、先给你完整代码（4 步全在一起）

先一口气看完，下面再逐段拆：

```cpp
// ========== ① 创建（出生）：写在 .cpp 全局区，程序启动时执行一次 ==========
// 你的 LyraHealthSet.cpp:26 就是这一行
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_Damage, "Gameplay.Damage");
// （对应 .h 里要有：UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_Damage);）

void Example(UAbilitySystemComponent* ASC)
{
    // ========== ② 使用：把标签挂到角色身上 ==========
    ASC->AddLooseGameplayTag(TAG_Gameplay_Damage);

    // ========== ③ 判断：问角色身上有没有这个标签 ==========
    if (ASC->HasMatchingGameplayTag(TAG_Gameplay_Damage))
    {
        // 有 → 做点什么（比如打日志）
        UE_LOG(LogTemp, Log, TEXT("这个角色带有 Gameplay.Damage 标签"));
    }

    // ========== ④ 结束：把标签摘掉 ==========
    ASC->RemoveLooseGameplayTag(TAG_Gameplay_Damage);

    // 再判断一次 → 已经是 false
    bool bStillHas = ASC->HasMatchingGameplayTag(TAG_Gameplay_Damage);  // false
}
```

**四步一句话**：
1. 创建 = 给标签"上户口"（一次）
2. 使用 = 给角色"贴标签"
3. 判断 = 问角色"贴着没"
4. 结束 = 把标签"撕掉"

---

## 一、① 创建（出生）

```cpp
// .h：声明"有这么个变量"
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_Damage);

// .cpp：创建变量 + 注册字符串 "Gameplay.Damage"
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_Damage, "Gameplay.Damage");
```

**什么时候发生**：程序启动、加载 LyraGame 模块时，全局对象构造，自动把 `"Gameplay.Damage"` 注册进引擎标签字典。

**只发生一次**，之后全工程都能用 `TAG_Gameplay_Damage` 这个变量。

> 就像"给这个标签上户口"——上完户口，它就是一个合法存在的标签了。但此时**还没有贴到任何人身上**。

---

## 二、② 使用（贴标签）

引擎 `AbilitySystemComponent.h:654`：

```cpp
FORCEINLINE void AddLooseGameplayTag(const FGameplayTag& GameplayTag, int32 Count=1)
{
    UpdateTagMap(GameplayTag, Count);
}
```

用法：

```cpp
ASC->AddLooseGameplayTag(TAG_Gameplay_Damage);
```

**发生了什么**：ASC（角色的能力系统组件）内部有张"标签计数表"，这行把 `Gameplay.Damage` 的计数 +1——相当于给角色**贴上了这个标签**。

### 2.1 三种"使用"方式（的区别）

| 方式 | 代码 | 标签挂在谁身上 | 谁管移除 |
|---|---|---|---|
| Loose 标签（本例） | `ASC->AddLooseGameplayTag(TAG)` | 角色 ASC | **你自己调 `RemoveLooseGameplayTag`** |
| GE 授予标签 | GE 资产 `GrantedTags` 配 `Gameplay.Damage` | 角色 ASC | GE 结束时**自动移除** |
| GE 资产标签 | `Spec->AddDynamicAssetTag(TAG)` | **GE 自己**（不是角色） | GE 结束自动消失 |

**本例用 Loose 标签最直观**——加一个、判断、减一个，三步都是你手动控制。

---

## 三、③ 判断（问贴着没）

引擎 `AbilitySystemComponent.h:576`：

```cpp
FORCEINLINE bool HasMatchingGameplayTag(FGameplayTag TagToCheck) const override
{
    return GameplayTagCountContainer.HasMatchingGameplayTag(TagToCheck);
}
```

用法：

```cpp
if (ASC->HasMatchingGameplayTag(TAG_Gameplay_Damage))
{
    // 角色身上有这个标签
}
```

**发生了什么**：查 ASC 的标签计数表，看 `Gameplay.Damage` 的计数是不是 >0。

### 3.1 这就是你那份 `LyraHealthSet.cpp:124` 的写法

```cpp
// LyraHealthSet.cpp:124
if (Data.Target.HasMatchingGameplayTag(TAG_Gameplay_DamageImmunity) && ...)
```

`Data.Target` 就是目标的 ASC——和本例的 `ASC` 是同一个东西，只是换了变量名。所以你**已经见过这个 API 了**，只是之前没认出来。

### 3.2 父标签也会匹配（点号层级的妙用）

```cpp
ASC->AddLooseGameplayTag(
    FGameplayTag::RequestGameplayTag(FName("Gameplay.Damage.SelfDestruct")));  // 贴的是子标签

ASC->HasMatchingGameplayTag(TAG_Gameplay_Damage);   // true！
```

**贴子标签，查父标签也成立**——因为 `Gameplay.Damage.SelfDestruct` 属于 `Gameplay.Damage` 的子树。这就是点号分层（`"Gameplay.Damage.SelfDestruct"`）的实际用处。

---

## 四、④ 结束（撕标签）

引擎 `AbilitySystemComponent.h:664`：

```cpp
FORCEINLINE void RemoveLooseGameplayTag(const FGameplayTag& GameplayTag, int32 Count=1)
{
    UpdateTagMap(GameplayTag, -Count);
}
```

用法：

```cpp
ASC->RemoveLooseGameplayTag(TAG_Gameplay_Damage);
```

**发生了什么**：标签计数 -1。计数归 0 → 角色身上就没有这个标签了。再调 `HasMatchingGameplayTag` 会返回 `false`。

### 4.1 计数机制（为什么有 Count 参数）

`AddLooseGameplayTag` 是 **+1**，`RemoveLooseGameplayTag` 是 **-1**，内部都是 `UpdateTagMap`。所以：

```cpp
ASC->AddLooseGameplayTag(TAG);    // 计数 1 → has = true
ASC->AddLooseGameplayTag(TAG);    // 计数 2 → has = true（贴了两次）
ASC->RemoveLooseGameplayTag(TAG); // 计数 1 → has = true（还贴着一次）
ASC->RemoveLooseGameplayTag(TAG); // 计数 0 → has = false（终于没了）
```

**加几次就要减几次**——这是 Loose 标签的规则。如果你用 GE 授予标签，就不用管这些（GE 结束时自动减）。

---

## 五、四种写法一句话总结

| 阶段 | 代码 | 类比 |
|---|---|---|
| ① 创建 | `UE_DEFINE_GAMEPLAY_TAG(TAG, "Gameplay.Damage")` | 上户口（一次） |
| ② 使用 | `ASC->AddLooseGameplayTag(TAG)` | 贴标签 |
| ③ 判断 | `ASC->HasMatchingGameplayTag(TAG)` | 问"贴着没" |
| ④ 结束 | `ASC->RemoveLooseGameplayTag(TAG)` | 撕标签 |

**全程用的是同一个变量 `TAG_Gameplay_Damage`**——创建时它是"标签的名字"，后面三步它都是"这个标签"本身。你不用再碰那个字符串 `"Gameplay.Damage"`，字符串只出现在创建那一行。

---

## 六、和 Lyra 真实代码的对应

| 本例 | Lyra 里对应的地方 |
|---|---|
| ① 创建 | `LyraHealthSet.cpp:26`（你圈的） |
| ② 使用 | Lyra 用 GE 资产配 `GrantedTags`，或 `LyraHealthComponent.cpp:299` 的 `Spec->AddDynamicAssetTag(...)`（那是给 GE 贴，不是给角色贴） |
| ③ 判断 | `LyraHealthSet.cpp:124` 的 `Data.Target.HasMatchingGameplayTag(TAG_Gameplay_DamageImmunity)` |
| ④ 结束 | Loose 标签要手动 Remove；GE 标签随 GE 结束自动移除 |

**注意**：Lyra 里**没有**对 `TAG_Gameplay_Damage` 本身做判断（全工程只有定义那一行）——本例的 `if (HasMatchingGameplayTag(TAG_Gameplay_Damage))` 是**教学示例**，演示 API 怎么用。真要判断伤害，Lyra 判断的是 `Damage` 属性（`GetDamageAttribute()`），不是这个标签。

---

## 七、几个要记住的点

1. **四个动词**：`UE_DEFINE`（创建）→ `AddLooseGameplayTag`（贴）→ `HasMatchingGameplayTag`（问）→ `RemoveLooseGameplayTag`（撕）。
2. **创建只一次**（模块加载时），后面三步可以反复用同一个变量。
3. **字符串只写一次**：`"Gameplay.Damage"` 只出现在 `UE_DEFINE` 里，后面全用变量。
4. **Loose 标签手动管**：加几次减几次；GE 授予的标签则随 GE 自动来去。
5. **父标签匹配子标签**：贴 `Gameplay.Damage.SelfDestruct`，查 `Gameplay.Damage` 返回 true。
6. **判断 API 你早见过**：`LyraHealthSet.cpp:124` 就是同一个 `HasMatchingGameplayTag`。

---

## 依据清单

**你的还原工程**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.cpp:26` —— 疑问处（创建）
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h:22` —— 声明
- 同文件 `.cpp:124` —— 判断的真实用例（`HasMatchingGameplayTag`）

**引擎源码（5.6，示例 API 的出处）**
- `D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\GameplayAbilities\Source\GameplayAbilities\Public\AbilitySystemComponent.h:654` —— `AddLooseGameplayTag`（+1）
- 同文件 `:664` —— `RemoveLooseGameplayTag`（-1）
- 同文件 `:576` —— `HasMatchingGameplayTag`（查询）
- `D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\GameplayAbilities\Source\GameplayAbilities\Public\GameplayEffect.h:1149` —— `AddDynamicAssetTag`（给 GE 贴标签）
- 同文件 `:2147` —— `GetGrantedTags`（GE 授予角色的标签）

**相关答疑**
- `一个标签从定义到判断到赋值_只讲DamageImmunity.md` —— 那个标签的赋值藏在资产里（与本例的 Loose 标签对照）
- `Gameplay_Damage这些字符串标签名在哪.md` —— 字符串路径的注册机制
