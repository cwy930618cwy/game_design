# 04 — `System\LyraGameData.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameData.h`（**42 行**）+ `.cpp`（**15 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameData.h` + `.cpp`
> **⚠️ S06 第 4 个文件**，第一个「全局单例数据资产」。
> **⚠️ 本轮 `.cpp` 里有一个源项目 bug（第 12 行多写了 `ULyraGameData::`），必须原样保留。**

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**全局配置的公共储物柜**——凡是「全游戏只有一份、所有系统都要读」的资产，都挂在这里。

```text
如果没有它：
├─ 属性系统要用「伤害 GE」→ 自己硬编码路径 "/Game/GameplayEffects/GE_Damage"
├─ 治疗系统要用「治疗 GE」→ 自己再硬编码一遍
└─ 改路径时 → 全工程搜字符串

有了它：
├─ 在 DA_LyraGameData 资产里填三个 GE
└─ 任何系统写 ULyraGameData::Get().DamageGameplayEffect_SetByCaller 就拿到了
```

**为什么是「三合一」**：Lyra 把这三项放一起，是因为它们**同类且被广泛引用**

| 字段 | 谁会用 |
|---|---|
| `DamageGameplayEffect_SetByCaller` | 所有造成伤害的地方（近战 / 子弹 / 爆炸） |
| `HealGameplayEffect_SetByCaller` | 所有治疗来源（药包 / 技能 / 再生） |
| `DynamicTagGameplayEffect` | 需要「临时挂标签」的逻辑（如「正在被击中」） |

---

## 二、三个设计要点（本文件的核心价值）

### ① `Const` 说明符（第 17 行）

```cpp
UCLASS(BlueprintType, Const, Meta = (...))
```

```text
Const 不是 C++ 的 const，是 UCLASS 的说明符：
├─ 作用：把本类所有 UPROPERTY 在运行时标为只读（蓝图与 C++ 都改不了）
├─ 配合第 15 行注释 "Non-mutable data asset"（不可变数据资产）
└─ 好处：全局配置一旦加载就不会被某个系统意外改掉
```

### ② `TSoftClassPtr` 而非 `TSubclassOf`（第 33/37/41 行）

```text
TSubclassOf<UGameplayEffect>       → 硬引用，加载本资产时立刻加载 GE 类
TSoftClassPtr<UGameplayEffect>     → 软引用，只在用到时才加载

为什么用软引用：
├─ 全局数据资产几乎每个系统都读
├─ 若用硬引用 → 加载 DA_LyraGameData 会连带加载几十个 GE 类
└─ 用软引用 → 用到哪个才加载哪个
```

### ③ `static const ULyraGameData& Get()`（第 27 行）

```text
├─ static：不需要实例就能调
├─ 返回 const 引用：调用方拿不到可写引用（配合第 17 行 Const）
└─ 实现：转发到 ULyraAssetManager::Get().GetGameData()
   → 真正的持有者是 AssetManager，本类只是「类型说明书」
```

```text
┌─────────────────────────┐        ┌──────────────────────────────┐
│ ULyraGameData::Get()    │───────▶│ ULyraAssetManager::Get()     │
│  （本文件，只是门面）    │        │  .GetGameData()  ← 真正持有者│
└─────────────────────────┘        └──────────────────────────────┘
```

---

## 三、内部结构全景

```text
LyraGameData.h（42 行）
├─ 版权注释（1）
├─ #pragma once（3）
├─ #include "Engine/DataAsset.h"（5）
├─ #include "LyraGameData.generated.h"（7）★ 必须最后
├─ 前置声明（9~10）UGameplayEffect / UObject
├─ 块注释（12~16）
├─ UCLASS(BlueprintType, Const, Meta=...)（17）
├─ class ULyraGameData : public UPrimaryDataAsset（18）
│  ├─ GENERATED_BODY()（20）
│  ├─ 构造函数声明（24）
│  ├─ static Get() 声明（27）
│  ├─ DamageGameplayEffect_SetByCaller（31~33）
│  ├─ HealGameplayEffect_SetByCaller（35~37）
│  └─ DynamicTagGameplayEffect（39~41）
└─ };（42）

LyraGameData.cpp（15 行）
├─ 版权注释（1）
├─ #include "LyraGameData.h"（3）
├─ #include "LyraAssetManager.h"（4）★ 依赖下一轮的文件
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（6）
├─ 空构造函数（8~10）
└─ Get() 实现（12~15）★ 第 12 行有多写类名的源项目 bug
```

---

## 四、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `UPrimaryDataAsset` | 带主资产 ID 的数据资产基类 | `Engine\Classes\Engine\DataAsset.h:46`（`UDataAsset` 在 20） |
| `TSoftClassPtr` | 类的软引用 | `CoreUObject\Public\UObject\SoftObjectPtr.h:762` |
| `UGameplayEffect` | GE 类（仅前置声明） | `GameplayAbilities` 模块 |
| `ULyraAssetManager` | Get() 的真实持有者 | **下一轮（05）才教** |

> ⚠️ **本轮 `.cpp` 会编译不过**：第 4 行 include 的 `LyraAssetManager.h` 还不存在。这是路线刻意的顺序——`.h` 零依赖可以先写，`.cpp` 留到 05 一起编。写完不影响进度。

---

## 五、必须原样照抄的源项目 bug

### `.cpp` 第 12 行：多写了一次类名

```cpp
const ULyraGameData& ULyraGameData::ULyraGameData::Get()
                     └──────────┬──────────┘
                        类名写了两遍
```

```text
正确写法应该是：
const ULyraGameData& ULyraGameData::Get()

Epic 在这里多写了一次 ULyraGameData:: —— 这是源项目的笔误。
★ 但它能编译通过！因为 ULyraGameData::ULyraGameData 是合法的「类内限定」写法
   （第一个 :: 进类作用域，第二个 :: 找嵌套类型 ULyraGameData 的静态成员 Get）
   而 ULyraGameData 里没有嵌套同名类，编译器做了注入类名解析，最终仍指向同一个 Get

★ 铁律：源项目细节原样保留，不许「顺手修正」
```

### `.h` 第 22/29 行：两个空行 + 两个 `public:`

```cpp
public:
                        ← 第 23 行空行
	ULyraGameData();

	static const ULyraGameData& Get();

public:                 ← 第二个 public:
                        ← 第 30 行空行
```

```text
源项目把成员分成两组（函数 / 数据），每组前都写了一次 public:。
逻辑上多余，但结构清晰：读者一眼看出「上面是接口，下面是数据」。
★ 原样保留
```

---

## 六、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp` 两个文件：总 md + 复制文件 md + 2 个 json。
2. ⚠️ `.cpp` 第 12 行的双类名**必须照抄**。
3. ⚠️ `.cpp` 第 4 行 include 的 `LyraAssetManager.h` 现在不存在，**照写，暂时不编译**。
4. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 05 `LyraPawnData.h/.cpp`。

---

## 七、本文件在项目里的位置

```text
现在：纯数据资产，还没有任何使用者
往后：
├─ S09（伤害/治疗）用 DamageGameplayEffect_SetByCaller
├─ S10（GAS）用 DynamicTagGameplayEffect 做临时状态
└─ 全靠 ULyraAssetManager（05 号文件）把它持起来
```

---

**下一步**：第 5 个文件 `Source\LyraGame\Character\LyraPawnData.h` + `.cpp`（Pawn 的配置数据，会用到本轮讲的前置声明技巧）。