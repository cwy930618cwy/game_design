# 02 — `GameModes\LyraExperienceActionSet.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceActionSet.h`（**41 行**）+ `.cpp`（**60 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraExperienceActionSet.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 2 轮**（目录 `Source\LyraGame\GameModes\` 已建）。
> ⚠️ **`UCLASS(BlueprintType, NotBlueprintable)`** —— 首次出现 `NotBlueprintable`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraExperienceActionSet.h`（41 行代码 / 61 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入数据资产头；UPrimaryDataAsset（本类的父类）在这里
#include "Engine/DataAsset.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraExperienceActionSet.generated.h"

// 前置声明 GameFeature 动作基类；第 36 行的数组元素类型
class UGameFeatureAction;

/**
 * 进入某个 Experience 时要执行的一组动作的定义
 */
// 声明为 UCLASS；★ BlueprintType 可当蓝图变量，NotBlueprintable 禁止拿它派生蓝图子类
UCLASS(BlueprintType, NotBlueprintable)
// 继承主数据资产；★ 没有 LYRAGAME_API
class ULyraExperienceActionSet : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// 构造函数声明；实现在 .cpp 第 14~16 行（空实现）
	ULyraExperienceActionSet();

	//~UObject 接口
// 编辑器专属条件编译（IsDataValid 只在编辑器有）
#if WITH_EDITOR
	// 覆写：数据校验（与 01 号同款）
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
// 编辑器专属条件编译结束
#endif
	//~UObject 接口结束

	//~UPrimaryDataAsset 接口
// 仅编辑器数据条件编译（UpdateAssetBundleData 只在编辑器数据里）
#if WITH_EDITORONLY_DATA
	// 覆写：更新资产的 Bundle 数据（与 01 号同款）
	virtual void UpdateAssetBundleData() override;
// 仅编辑器数据条件编译结束
#endif
	//~UPrimaryDataAsset 接口结束

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	// 这个 Experience 加载 / 激活 / 停用 / 卸载时要执行的动作列表
	// ★ EditAnywhere（对比 01 号的 EditDefaultsOnly）；Category 带引号且含空格
	UPROPERTY(EditAnywhere, Instanced, Category="Actions to Perform")
	// 字段本体：GameFeature 动作指针数组
	TArray<TObjectPtr<UGameFeatureAction>> Actions;

	// 这个 Experience 想要激活的 Game Feature 插件列表
	// ★ Category 带引号且含空格
	UPROPERTY(EditAnywhere, Category="Feature Dependencies")
	// 字段本体：插件名字符串数组
	TArray<FString> GameFeaturesToEnable;
};
```

---

## 二、`LyraExperienceActionSet.cpp`（60 行代码 / 89 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraExperienceActionSet.h"
// 引入 GameFeature 动作基类头；第 24 / 28 / 49 行用到
#include "GameFeatureAction.h"

// 编辑器专属条件编译（DataValidation 头只在编辑器需要）
#if WITH_EDITOR
// 引入数据校验头；FDataValidationContext / EDataValidationResult 在这里
#include "Misc/DataValidation.h"
// 编辑器专属条件编译结束
#endif

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraExperienceActionSet)

// 定义本地化命名空间（LOCTEXT 宏需要）
#define LOCTEXT_NAMESPACE "LyraSystem"

// 构造函数：空实现
ULyraExperienceActionSet::ULyraExperienceActionSet()
{
}

// 编辑器专属条件编译
#if WITH_EDITOR
// 覆写 IsDataValid：校验 Actions 每个元素
EDataValidationResult ULyraExperienceActionSet::IsDataValid(FDataValidationContext& Context) const
{
	// 结果 = 父类校验结果 与 Valid 合并
	EDataValidationResult Result = CombineDataValidationResults(Super::IsDataValid(Context), EDataValidationResult::Valid);

	// 遍历 Actions 时的下标
	int32 EntryIndex = 0;
	// 遍历每个动作
	for (const UGameFeatureAction* Action : Actions)
	{
		// 动作非空
		if (Action)
		{
			// 让动作自己校验
			EDataValidationResult ChildResult = Action->IsDataValid(Context);
			// 合并子结果
			Result = CombineDataValidationResults(Result, ChildResult);
		}
		// 动作是空指针
		else
		{
			// 标为无效
			Result = EDataValidationResult::Invalid;
			// 加一条错误：Actions 第 {0} 项是空的
			Context.AddError(FText::Format(LOCTEXT("ActionEntryIsNull", "Null entry at index {0} in Actions"), FText::AsNumber(EntryIndex)));
		}

		// 下标 +1
		++EntryIndex;
	}

	// 返回校验结果
	return Result;
}
// 编辑器专属条件编译结束
#endif

// 仅编辑器数据条件编译
#if WITH_EDITORONLY_DATA
// 覆写 UpdateAssetBundleData：把每个动作的额外 Bundle 数据加进来
void ULyraExperienceActionSet::UpdateAssetBundleData()
{
	// 先调父类
	Super::UpdateAssetBundleData();

	// 遍历每个动作
	for (UGameFeatureAction* Action : Actions)
	{
		// 动作非空
		if (Action)
		{
			// 把动作的额外 Bundle 数据加进本资产的 AssetBundleData
			Action->AddAdditionalAssetBundleData(AssetBundleData);
		}
	}
}
// 仅编辑器数据条件编译结束（带注释版）
#endif // WITH_EDITORONLY_DATA

// 取消本地化命名空间宏
#undef LOCTEXT_NAMESPACE
```
---

## 本段新元素

### ① `UCLASS(BlueprintType, NotBlueprintable)`（`.h` 第 13 行）★

```cpp
UCLASS(BlueprintType, NotBlueprintable)
class ULyraExperienceActionSet : public UPrimaryDataAsset
```

```text
★ 与 01 号对比：把 `Const` 换成了 `NotBlueprintable`

| | 01 号 ExperienceDefinition | 02 号 ActionSet（本轮） |
|---|---|---|
| 说明符 | `BlueprintType, Const` | **`BlueprintType, NotBlueprintable`** |

├─ BlueprintType：蓝图里能当变量类型
├─ NotBlueprintable：**禁止创建它的蓝图子类**（只能在 C++ 里派生）
├─ ★ 为什么禁止：ActionSet 只是「一组动作的容器」，不允许蓝图再派生
└─ ★ 全工程首次出现 NotBlueprintable
```

### ② 与 01 号的 `.h` 差异（逐行对比）

```text
01 号 .h（52 行）              02 号 .h（41 行，本轮）
├─ 3 个前置声明               ├─ 只有 1 个（UGameFeatureAction）
├─ 4 个字段                   ├─ 只有 2 个字段
│  ├─ GameFeaturesToEnable    │  ├─ Actions
│  ├─ DefaultPawnData         │  └─ GameFeaturesToEnable
│  ├─ Actions                 │     ★ 顺序相反（本轮 Actions 在前）
│  └─ ActionSets              │     ★ 没有 DefaultPawnData / ActionSets
└─ 多 40 行「蓝图的蓝图」校验  └─ IsDataValid 只有 Actions 校验这一段
```

### ③ 两个字段的 `UPROPERTY` 写法（`.h` 第 35 / 39 行）★

```cpp
UPROPERTY(EditAnywhere, Instanced, Category="Actions to Perform")
TArray<TObjectPtr<UGameFeatureAction>> Actions;

UPROPERTY(EditAnywhere, Category="Feature Dependencies")
TArray<FString> GameFeaturesToEnable;
```

```text
★ 与 01 号的关键差异：

| 项 | 01 号 | 02 号（本轮） |
|---|---|---|
| Edit 级别 | `EditDefaultsOnly` | **`EditAnywhere`** |
| Category 写法 | `Category = Gameplay` / `Category=Gameplay` | **两边都带引号且含空格** |
| Category 值 | `Gameplay` / `"Actions"` | `"Actions to Perform"` / `"Feature Dependencies"` |

★ Actions 仍是 `Instanced`（随资产内联保存）
★ GameFeaturesToEnable 是 TArray<FString>
```

### ④ `.cpp` 与 01 号几乎一样（除了 IsDataValid 少了后段）

```text
02 号 .cpp（60 行）相比 01 号（82 行）：
├─ 少了 22 行：IsDataValid 里「找原生父类」那整段（第 40~60 行）
├─ 其余逐行几乎一致：
│  ├─ #include "LyraExperienceActionSet.h" + "GameFeatureAction.h"
│  ├─ #if WITH_EDITOR 包 #include "Misc/DataValidation.h"
│  ├─ #define LOCTEXT_NAMESPACE "LyraSystem"
│  ├─ 空构造函数
│  ├─ IsDataValid（只校验 Actions，第 19~41 行）
│  ├─ #if WITH_EDITORONLY_DATA UpdateAssetBundleData（第 45~56 行）
│  └─ #undef LOCTEXT_NAMESPACE
└─ ★ LOCTEXT 的 key 也叫 `ActionEntryIsNull`（与 01 号同名 —— 源项目原文）
```

### ⑤ `IsDataValid` 只校验 Actions（`.cpp` 第 19~41 行）

```cpp
EDataValidationResult Result = CombineDataValidationResults(Super::IsDataValid(Context), EDataValidationResult::Valid);
int32 EntryIndex = 0;
for (const UGameFeatureAction* Action : Actions)
{
	if (Action) { ... }
	else
	{
		Result = EDataValidationResult::Invalid;
		Context.AddError(FText::Format(LOCTEXT("ActionEntryIsNull", "Null entry at index {0} in Actions"), FText::AsNumber(EntryIndex)));
	}
	++EntryIndex;
}
return Result;
```

```text
├─ 没有 01 号的「禁止蓝图的蓝图」检查（因为本类本就 NotBlueprintable）
├─ 只做：逐个 Actions 元素非空校验 + 子校验结果合并
└─ ★ 第 34 行与 01 号第 34 行**逐字相同**（LOCTEXT key / 文案 / FText::AsNumber）
```

### ⑥ `UpdateAssetBundleData`（`.cpp` 第 45~56 行）

```cpp
void ULyraExperienceActionSet::UpdateAssetBundleData()
{
	Super::UpdateAssetBundleData();
	for (UGameFeatureAction* Action : Actions)
	{
		if (Action)
		{
			Action->AddAdditionalAssetBundleData(AssetBundleData);
		}
	}
}
```

- 与 01 号第 67~78 行**逐字同款**（只是类名不同）

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 41 行 / 含注释 61 行 |
| `.cpp` 行数 | 代码 60 行 / 含注释 89 行 |
| `.h` 第 13 行 | `UCLASS(BlueprintType, NotBlueprintable)` ★ 无 `Const` |
| `.h` 第 14 行 | `class ULyraExperienceActionSet : public UPrimaryDataAsset` |
| `.h` 第 8 行 | 只有 **1 个**前置声明 `class UGameFeatureAction;` |
| `.h` 第 33 行 | `public:` 第二次出现 |
| `.h` 第 35 行 | `UPROPERTY(EditAnywhere, Instanced, Category="Actions to Perform")` |
| `.h` 第 39 行 | `UPROPERTY(EditAnywhere, Category="Feature Dependencies")` |
| `.h` 第 36 行 | `Actions` 在前、第 40 行 `GameFeaturesToEnable` 在后（**顺序与 01 号相反**） |
| `.h` 第 10~12 行 | 块注释 `/** */` 三行（已译中文） |
| `.cpp` 第 12 / 59 行 | `#define LOCTEXT_NAMESPACE "LyraSystem"` / `#undef LOCTEXT_NAMESPACE` |
| `.cpp` 第 34 行 | `LOCTEXT("ActionEntryIsNull", ...)` —— 与 01 号同名 |
| `.cpp` IsDataValid | **没有**「蓝图的蓝图」检查那一段 |
| `.cpp` 行数比 01 号 | 少 22 行（82 → 60） |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceActionSet.h:1-41`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceActionSet.cpp:1-60`
- `UPrimaryDataAsset`：`Engine/DataAsset.h`
- `UGameFeatureAction`：`GameFeatureAction.h`
- `EDataValidationResult` / `FDataValidationContext`：`Misc/DataValidation.h`