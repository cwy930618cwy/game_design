# 02 — `GameModes\LyraExperienceActionSet.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceActionSet.h`（**41 行**）+ `.cpp`（**60 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraExperienceActionSet.h` + `.cpp`
> **⚠️ S08 第 2 轮**（目录 `Source\LyraGame\GameModes\` 已建）。
> **⚠️ 全工程首次出现 `NotBlueprintable`**：`UCLASS(BlueprintType, NotBlueprintable)`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**可拼装的「动作包」** —— 01 号的 ExperienceDefinition 有 `ActionSets` 字段，指的就是它。多个 Experience 可以共用同一个 ActionSet。

```text
ULyraExperienceActionSet（UPrimaryDataAsset 数据资产）
│
├─ Actions              : TArray<TObjectPtr<UGameFeatureAction>>  ← 一组动作（Instanced）
└─ GameFeaturesToEnable : TArray<FString>                         ← 这包动作依赖哪些插件
```

**为什么需要它**：01 号的注释里说「Blueprint subclasses of Blueprint experiences is not currently supported (**use composition via ActionSets instead**)」—— 用 ActionSet 做**组合**代替蓝图继承。

```text
ExperienceDefinition.Actions + ExperienceDefinition.ActionSets[i].Actions 拼在一起用
```

---

## 二、六个要点

### ① `UCLASS(BlueprintType, NotBlueprintable)`（`.h` 13）★

| | 01 号 | 02 号 |
|---|---|---|
| 说明符 | `BlueprintType, Const` | **`BlueprintType, NotBlueprintable`** |

- `NotBlueprintable` = **禁止创建蓝图子类**（只能在 C++ 里派生）
- 为什么禁止：ActionSet 只是「一组动作的容器」，不许蓝图再派生

### ② 与 01 号的字段差异（`.h` 35 / 39）

| | 01 号 | 02 号 |
|---|---|---|
| 字段 | 4 个 | **2 个** |
| 字段顺序 | 先 `GameFeaturesToEnable` 后 `Actions` | **先 `Actions` 后 `GameFeaturesToEnable`** |
| 无 | — | 没有 `DefaultPawnData` / `ActionSets` |
| Edit 级别 | `EditDefaultsOnly` | **`EditAnywhere`** |
| Category | `Gameplay` / `"Actions"` | **带引号且含空格**：`"Actions to Perform"` / `"Feature Dependencies"` |

### ③ 前置声明只有 1 个（`.h` 8）

```cpp
class UGameFeatureAction;
```

（01 号有 3 个：`UGameFeatureAction` / `ULyraPawnData` / `ULyraExperienceActionSet`）

### ④ `IsDataValid` 只校验 Actions（`.cpp` 19~41）

- **没有** 01 号那段「找原生父类、禁止蓝图的蓝图」检查（第 40~60 行）
- 只做：逐个 `Actions` 元素非空校验 + 子校验结果合并
- 第 34 行 LOCTEXT `ActionEntryIsNull` 与 01 号**逐字相同**（同名 key 重复用）

### ⑤ `UpdateAssetBundleData`（`.cpp` 45~56）

- 与 01 号第 67~78 行**逐字同款**

### ⑥ 整体行数（`.cpp` 60 行 vs 01 号 82 行）

少 22 行 —— 就是少了那段蓝色父类检查。

---

## 三、内部结构全景

```text
LyraExperienceActionSet.h（41 行 / 含注释 61 行）
├─ #pragma once（3）
├─ #include "Engine/DataAsset.h"（5）
├─ #include "LyraExperienceActionSet.generated.h"（6）
├─ class UGameFeatureAction;（8）
├─ /** 块注释 */（10~12）★ 已译中文
├─ UCLASS(BlueprintType, NotBlueprintable)（13）★ 首次
├─ class ULyraExperienceActionSet : public UPrimaryDataAsset（14~41）
│  ├─ GENERATED_BODY()（16）
│  ├─ public: 构造函数（18~19）
│  ├─ #if WITH_EDITOR IsDataValid（22~24）
│  ├─ #if WITH_EDITORONLY_DATA UpdateAssetBundleData（28~30）
│  └─ public:（33）两个字段（35~40）
└─ };

LyraExperienceActionSet.cpp（60 行 / 含注释 89 行）
├─ #include "LyraExperienceActionSet.h"（3）
├─ #include "GameFeatureAction.h"（4）
├─ #if WITH_EDITOR include DataValidation.h（6~8）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（10）
├─ #define LOCTEXT_NAMESPACE "LyraSystem"（12）
├─ 构造函数（14~16）
├─ #if WITH_EDITOR IsDataValid（18~42）
├─ #if WITH_EDITORONLY_DATA UpdateAssetBundleData（44~57）
└─ #undef LOCTEXT_NAMESPACE（59）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `Engine/DataAsset.h` | `UPrimaryDataAsset` 基类 | 引擎 | ✅ |
| `GameFeatureAction.h` | `UGameFeatureAction` | GameFeatures 插件 | ✅ |
| `Misc/DataValidation.h` | 校验类型（仅编辑器） | 引擎 | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 13 行 `UCLASS(BlueprintType, NotBlueprintable)` —— 注意**没有 `Const`**。
3. ⚠️ `.h` 35 / 39 行 Category **带引号且含空格**：`"Actions to Perform"` / `"Feature Dependencies"`。
4. ⚠️ `.h` 36 / 40 行字段**顺序和 01 号相反**（Actions 在前）。
5. ⚠️ `.h` 33 行 `public:` 第二次出现。
6. ⚠️ `.cpp` 没有「蓝图的蓝图」校验段（比 01 号少 22 行）。
7. 敲完说「下一步」→ 剔注释逐字比对 → 发第 3 轮 `LyraUserFacingExperienceDefinition.h` + `.cpp`（75 + 50 行）。

---

## 六、本文件在项目里的位置

```text
现在：Experience 系统的「动作包」（被 01 号的 ActionSets 字段引用）
往后：
├─ 03 LyraUserFacingExperienceDefinition（面向玩家的 Experience 描述）
├─ 04 LyraExperienceManager
└─ 05 LyraExperienceManagerComponent（加载时把 01 + 02 的动作汇总）
```

---

**下一步**：第 3 轮 `Source\LyraGame\GameModes\LyraUserFacingExperienceDefinition.h` + `.cpp`（75 + 50 行）。