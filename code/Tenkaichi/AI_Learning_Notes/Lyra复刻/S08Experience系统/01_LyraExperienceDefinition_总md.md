# 01 — `GameModes\LyraExperienceDefinition.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceDefinition.h`（**52 行**）+ `.cpp`（**82 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraExperienceDefinition.h` + `.cpp`
> **⚠️ S08 第 1 轮 —— 新建目录 `Source\LyraGame\GameModes\`**（S08 全部 20 个文件都放这里）。
> **⚠️ 全工程第一次**：`UCLASS(BlueprintType, Const)`、`EDataValidationResult IsDataValid`、`UpdateAssetBundleData()`、`LOCTEXT_NAMESPACE` / `LOCTEXT` / `#undef`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**一局玩法的「菜单」** —— 上面写着：开哪几个 GameFeature 插件、玩家用哪个 Pawn、进场时执行哪些动作、还拼哪些 ActionSet。

```text
ULyraExperienceDefinition（UPrimaryDataAsset 数据资产）
│
├─ GameFeaturesToEnable : TArray<FString>          ← 要激活的 GameFeature 插件名
├─ DefaultPawnData      : TObjectPtr<const ULyraPawnData>  ← 玩家默认 Pawn
├─ Actions              : TArray<TObjectPtr<UGameFeatureAction>> ← 进场/退场动作（Instanced）
└─ ActionSets           : TArray<TObjectPtr<ULyraExperienceActionSet>> ← 额外动作集合
```

**它在本阶段的位置**：

```text
S08 Experience 系统（10 轮 / 20 文件）
01 ExperienceDefinition ← 本轮（一切的基础：数据资产）
02 ExperienceActionSet → 03 UserFacingExperienceDefinition → 04 Manager
→ 05 ManagerComponent → 06 AsyncAction_ExperienceReady → 07 WorldSettings
→ 08 GameState → 09 GameMode → 10 BotCreationComponent
```

---

## 二、十个要点

### ① `UCLASS(BlueprintType, Const)`（`.h` 15）

- `BlueprintType`：蓝图里能当变量类型
- `Const`：数据资产属性只读
- 对比：03 号 `UCLASS(Config = Game)`、04 号空 `UCLASS()`

### ② 父类 `UPrimaryDataAsset`（`.h` 16，`#include "Engine/DataAsset.h"`）

- 主数据资产基类，AssetManager 可按「类型 + 名字」找到它
- 带来两个可覆写点：`IsDataValid` / `UpdateAssetBundleData`

### ③ 两个编辑器条件编译（`.h` 24~26 / 30~32）

| 宏 | 含义 |
|---|---|
| `#if WITH_EDITOR` | 编辑器构建（含 PIE） |
| `#if WITH_EDITORONLY_DATA` | 编辑器专属数据存在时 |

第 25 行形参是 `class FDataValidationContext&`（形参前带 `class` 关键字，源项目原文）。

### ④ `LOCTEXT_NAMESPACE` / `LOCTEXT` / `#undef`（`.cpp` 12 / 34 / 54 / 81）★

```cpp
#define LOCTEXT_NAMESPACE "LyraSystem"
...
LOCTEXT("ActionEntryIsNull", "Null entry at index {0} in Actions")
...
#undef LOCTEXT_NAMESPACE
```

- 两个 key：`ActionEntryIsNull`、`ExperienceInheritenceIsUnsupported`
- ★ **`Inheritence` 是源项目拼写错误（不是 Inheritance），照抄**

### ⑤ `EDataValidationResult` + `CombineDataValidationResults`（`.cpp` 19~21）

- 三态：Valid / Invalid / NotValidated
- `Context.AddError(FText)` 加校验错误
- `FText::Format(LOCTEXT(...), FText::AsNumber(EntryIndex))` 拼占位文本

### ⑥ 找「原生父类」的 while 循环（`.cpp` 41~59）★

```cpp
if (!GetClass()->IsNative())
{
	const UClass* ParentClass = GetClass()->GetSuperClass();
	const UClass* FirstNativeParent = ParentClass;
	while ((FirstNativeParent != nullptr) && !FirstNativeParent->IsNative())
	{
		FirstNativeParent = FirstNativeParent->GetSuperClass();
	}
	if (FirstNativeParent != ParentClass) { ... }
}
```

**逻辑**：禁止「蓝图的蓝图」——蓝图层继承一次可以，嵌套继承不行。

### ⑦ `FText::AsCultureInvariant` + `GetPathNameSafe`（`.cpp` 55~56）

- `AsCultureInvariant`：不进本地化的文本
- `GetPathNameSafe(obj)`：空指针不崩
- 第 54 行 LOCTEXT 里 `{0}` `{1}` 两个占位

### ⑧ `UpdateAssetBundleData`（`.cpp` 67~78）

- 先 `Super::UpdateAssetBundleData()`
- 遍历 `Actions`，`Action->AddAdditionalAssetBundleData(AssetBundleData)`
- 整个函数在 `#if WITH_EDITORONLY_DATA` 里

### ⑨ 四个 `UPROPERTY` 字段（`.h` 37~51）★ 风格不统一要照抄

| 行 | 写法 |
|---|---|
| 37 | `Category = Gameplay`（等号两边**有空格**） |
| 42 | `Category=Gameplay`（**无空格**） |
| 46 | `Category="Actions"` + `Instanced` |
| 50 | `Category=Gameplay`（无空格） |

### ⑩ `.cpp` 6~8 行：include 也包在 `#if WITH_EDITOR` 里

```cpp
#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif
```

与 `.h` 第 24 行的开关呼应。

---

## 三、内部结构全景

```text
LyraExperienceDefinition.h（52 行 / 含注释 78 行）
├─ #pragma once（3）
├─ #include "Engine/DataAsset.h"（5）
├─ #include "LyraExperienceDefinition.generated.h"（6）★ 必须最后
├─ 3 个前置声明（8~10）
├─ /** 块注释 */（12~14）★ 已译中文
├─ UCLASS(BlueprintType, Const)（15）★ 首次
├─ class ULyraExperienceDefinition : public UPrimaryDataAsset（16~52）
│  ├─ GENERATED_BODY()（18）
│  ├─ public: 构造函数（20~21）
│  ├─ #if WITH_EDITOR IsDataValid（24~26）
│  ├─ #if WITH_EDITORONLY_DATA UpdateAssetBundleData（30~32）
│  └─ public:（35）四个字段（37~51）
└─ };

LyraExperienceDefinition.cpp（82 行 / 含注释 120 行）
├─ #include "LyraExperienceDefinition.h"（3）
├─ #include "GameFeatureAction.h"（4）
├─ #if WITH_EDITOR include DataValidation.h（6~8）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（10）
├─ #define LOCTEXT_NAMESPACE "LyraSystem"（12）★ 首次
├─ 构造函数（14~16）
├─ #if WITH_EDITOR IsDataValid（18~64）
├─ #if WITH_EDITORONLY_DATA UpdateAssetBundleData（66~79）
└─ #undef LOCTEXT_NAMESPACE（81）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `Engine/DataAsset.h` | `UPrimaryDataAsset` 基类 | 引擎 | ✅ |
| `GameFeatureAction.h` | `UGameFeatureAction` | GameFeatures 插件 | ✅ |
| `Misc/DataValidation.h` | 校验类型（仅编辑器） | 引擎 | ✅ |
| `ULyraPawnData` | 前置声明 | **S06 第 5 轮已建** | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ 先**新建目录** `Source\LyraGame\GameModes\`。
3. ⚠️ `.h` 15 行 `UCLASS(BlueprintType, Const)`。
4. ⚠️ `.h` 35 / 52 行 `public:` **出现两次**。
5. ⚠️ `.h` 37 行 `Category = Gameplay` 有空格；42 / 50 行无空格（照抄别统一）。
6. ⚠️ `.h` 46 行 `Category="Actions"` + `Instanced`。
7. ⚠️ `.h` 41 行 `//@TODO: Make soft?` 保留英文。
8. ⚠️ `.cpp` 54 行 `InheritenceIsUnsupported` —— 源项目拼写错误，照抄。
9. 敲完说「下一步」→ 剔注释逐字比对 → 发第 2 轮 `LyraExperienceActionSet.h` + `.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：Experience 系统的「数据定义」（一切的基础）
往后：
├─ 02 LyraExperienceActionSet（动作集合）
├─ 03 LyraUserFacingExperienceDefinition（面向用户的 Experience 描述）
├─ 05 LyraExperienceManagerComponent（加载器）
└─ 07 LyraWorldSettings / 08 LyraGameState / 09 LyraGameMode（引用它）
```

---

**下一步**：第 2 轮 `Source\LyraGame\GameModes\LyraExperienceActionSet.h` + `.cpp`（41 + 60 行）。