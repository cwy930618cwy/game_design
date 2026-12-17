# 01 — `GameModes\LyraExperienceDefinition.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceDefinition.h`（**52 行**）+ `.cpp`（**82 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraExperienceDefinition.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 1 轮 —— 新建目录 `Source\LyraGame\GameModes\`**。
> ⚠️ **全工程第一次：`UCLASS(BlueprintType, Const)`、`EDataValidationResult IsDataValid`、`UpdateAssetBundleData()`、`LOCTEXT_NAMESPACE`**。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraExperienceDefinition.h`（52 行代码 / 78 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入数据资产头；UPrimaryDataAsset（本类的父类）在这里
#include "Engine/DataAsset.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraExperienceDefinition.generated.h"

// 前置声明 GameFeature 动作基类；第 47 行的数组元素类型
class UGameFeatureAction;
// 前置声明 Pawn 配置数据；第 43 行的 TObjectPtr 模板实参
class ULyraPawnData;
// 前置声明 Experience 动作集合；第 51 行的数组元素类型
class ULyraExperienceActionSet;

/**
 * 一个 Experience（一局玩法）的定义
 */
// 声明为 UCLASS；★ BlueprintType 允许蓝图当变量类型，Const 表示数据资产不可改
UCLASS(BlueprintType, Const)
// 继承主数据资产；★ 没有 LYRAGAME_API
class ULyraExperienceDefinition : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// 构造函数声明；实现在 .cpp 第 14~16 行（空实现）
	ULyraExperienceDefinition();

	//~UObject 接口
// 编辑器专属条件编译（IsDataValid 只在编辑器有）
#if WITH_EDITOR
	// 覆写：数据校验（编辑器里校验这个资产是否合法）
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
// 编辑器专属条件编译结束
#endif
	//~UObject 接口结束

	//~UPrimaryDataAsset 接口
// 仅编辑器数据条件编译（UpdateAssetBundleData 只在编辑器数据里）
#if WITH_EDITORONLY_DATA
	// 覆写：更新资产的 Bundle 数据（编辑器烘焙时收集依赖）
	virtual void UpdateAssetBundleData() override;
// 仅编辑器数据条件编译结束
#endif
	//~UPrimaryDataAsset 接口结束

// 访问修饰符 public（第二次出现 —— 源项目原文）
public:
	// 这个 Experience 想要激活的 Game Feature 插件列表
	// ★ 注意 Category = Gameplay 等号两边有空格
	UPROPERTY(EditDefaultsOnly, Category = Gameplay)
	// 字段本体：插件名字符串数组
	TArray<FString> GameFeaturesToEnable;

	/** 玩家出生时用的默认 Pawn 类 */
	// ★ 源项目留的 TODO（注释保留英文）
	//@TODO: Make soft?
	// 声明成可编辑属性（默认值可编辑，分类 Gameplay）
	UPROPERTY(EditDefaultsOnly, Category=Gameplay)
	// 字段本体：指向 const ULyraPawnData 的对象指针
	TObjectPtr<const ULyraPawnData> DefaultPawnData;

	// 这个 Experience 加载 / 激活 / 停用 / 卸载时要执行的动作列表
	// ★ Instanced：数组里的对象随本资产内联保存（不共享）
	UPROPERTY(EditDefaultsOnly, Instanced, Category="Actions")
	// 字段本体：GameFeature 动作指针数组
	TArray<TObjectPtr<UGameFeatureAction>> Actions;

	// 要组合进本 Experience 的额外动作集合列表
	UPROPERTY(EditDefaultsOnly, Category=Gameplay)
	// 字段本体：Experience 动作集合指针数组
	TArray<TObjectPtr<ULyraExperienceActionSet>> ActionSets;
};
```

---

## 二、`LyraExperienceDefinition.cpp`（82 行代码 / 120 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraExperienceDefinition.h"
// 引入 GameFeature 动作基类头；第 24 / 28 / 71 行用到
#include "GameFeatureAction.h"

// 编辑器专属条件编译（DataValidation 头只在编辑器需要）
#if WITH_EDITOR
// 引入数据校验头；FDataValidationContext / EDataValidationResult 在这里
#include "Misc/DataValidation.h"
// 编辑器专属条件编译结束
#endif

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraExperienceDefinition)

// 定义本地化命名空间（LOCTEXT 宏需要）
#define LOCTEXT_NAMESPACE "LyraSystem"

// 构造函数：空实现
ULyraExperienceDefinition::ULyraExperienceDefinition()
{
}

// 编辑器专属条件编译
#if WITH_EDITOR
// 覆写 IsDataValid：校验 Actions 与继承链
EDataValidationResult ULyraExperienceDefinition::IsDataValid(FDataValidationContext& Context) const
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

	// 确保用户没有「蓝图的蓝图」这样继承（蓝图层继承一次是允许的，不能继承两次）
	if (!GetClass()->IsNative())
	{
		// 取本类的父类
		const UClass* ParentClass = GetClass()->GetSuperClass();

		// 找原生的父类
		const UClass* FirstNativeParent = ParentClass;
		// 一路往上找，直到原生类或顶层
		while ((FirstNativeParent != nullptr) && !FirstNativeParent->IsNative())
		{
			// 再往上一层
			FirstNativeParent = FirstNativeParent->GetSuperClass();
		}

		// 找到的原生父类不是直接父类 → 说明中间隔了一层蓝图
		if (FirstNativeParent != ParentClass)
		{
			// 加错误：不支持「蓝图的蓝图」Experience，请改用 ActionSets 组合
			Context.AddError(FText::Format(LOCTEXT("ExperienceInheritenceIsUnsupported", "Blueprint subclasses of Blueprint experiences is not currently supported (use composition via ActionSets instead). Parent class was {0} but should be {1}."), 
				// 第 1 个实参：直接父类路径
				FText::AsCultureInvariant(GetPathNameSafe(ParentClass)),
				// 第 2 个实参：原生父类路径
				FText::AsCultureInvariant(GetPathNameSafe(FirstNativeParent))
			// 第 54 行开始的 FText::Format 调用结束
			));
			// 标为无效
			Result = EDataValidationResult::Invalid;
		}
	}

	// 返回校验结果
	return Result;
}
// 编辑器专属条件编译结束
#endif

// 仅编辑器数据条件编译
#if WITH_EDITORONLY_DATA
// 覆写 UpdateAssetBundleData：把每个动作的额外 Bundle 数据加进来
void ULyraExperienceDefinition::UpdateAssetBundleData()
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

### ① `UCLASS(BlueprintType, Const)`（`.h` 第 15 行）★

```cpp
UCLASS(BlueprintType, Const)
class ULyraExperienceDefinition : public UPrimaryDataAsset
```

```text
★ 本轮第一次同时看到 BlueprintType 与 Const

├─ BlueprintType：蓝图里可以把这个类当变量类型（下拉选它）
├─ Const：说明这个类的属性在实例里「只读」（数据资产只配不改）
├─ ★ 对比 03 号的 UCLASS(Config = Game) / 04 号的空 UCLASS()
└─ ★ 两个说明符逗号分隔、后面不带括号 —— 照抄
```

### ② 父类 `UPrimaryDataAsset`（`.h` 第 16 行）

```cpp
class ULyraExperienceDefinition : public UPrimaryDataAsset
```

```text
├─ UPrimaryDataAsset 是「主数据资产」基类（AssetManager 能按类型/名字找到它）
├─ include 是 "Engine/DataAsset.h"
├─ 它带来的两个可覆写点（`.h` 第 25 / 31 行）：
│   ├─ IsDataValid（编辑器数据校验，`#if WITH_EDITOR`）
│   └─ UpdateAssetBundleData（编辑器烘焙 Bundle，`#if WITH_EDITORONLY_DATA`）
└─ ★ 这是本轮两个「编辑器专属虚函数」的由来
```

### ③ 两个编辑器条件编译块（`.h` 第 24~26 / 30~32 行）★

```cpp
#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif

#if WITH_EDITORONLY_DATA
	virtual void UpdateAssetBundleData() override;
#endif
```

```text
★ 两个宏的区别：

| 宏 | 什么时候为真 |
|---|---|
| `WITH_EDITOR` | 编辑器构建（含编辑器里的 PIE） |
| `WITH_EDITORONLY_DATA` | 只要「编辑器专属数据」存在 —— 烘焙时也可能为真 |

├─ `#if` / `#endif` 顶格写、不缩进（铁律）
├─ 第 25 行的形参 `class FDataValidationContext&` 前面带 `class` 关键字 ——
│   （内联前置声明形参类型，源项目原文）
└─ ★ 两个 override 都用 virtual ... override 写法
```

### ④ `LOCTEXT_NAMESPACE` / `LOCTEXT` / `#undef`（`.cpp` 第 12 / 34 / 54 / 81 行）★

```cpp
#define LOCTEXT_NAMESPACE "LyraSystem"     // 第 12 行
...
LOCTEXT("ActionEntryIsNull", "Null entry at index {0} in Actions")
...
#undef LOCTEXT_NAMESPACE                    // 第 81 行
```

```text
★ 本地化文本的三件套：

├─ `#define LOCTEXT_NAMESPACE "LyraSystem"` 放在 .cpp 靠前
├─ 用 `LOCTEXT("key", "文本")` 取本地化 FText（两参：key + 文本，命名空间自动用上面那个）
├─ 文件尾 `#undef LOCTEXT_NAMESPACE` 收尾（防止污染别的 .cpp）
└─ ★ 本文件用了两次：`ActionEntryIsNull`（第 34 行）、`ExperienceInheritenceIsUnsupported`（第 54 行）
   —— 注意 `Inheritence` 是源项目的拼写（不是 Inheritance），照抄别改！
```

### ⑤ `EDataValidationResult` + `CombineDataValidationResults`（`.cpp` 第 19~21 行）

```cpp
EDataValidationResult ULyraExperienceDefinition::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = CombineDataValidationResults(Super::IsDataValid(Context), EDataValidationResult::Valid);
```

```text
├─ 返回值三态：Valid / Invalid / NotValidated（EDataValidationResult 枚举）
├─ 本函数先调父类校验，再与 Valid 合并（父类结果优先）
├─ `Context.AddError(FText)` 往校验报告里加一条错误（第 34 / 54 行）
├─ `FText::Format(LOCTEXT(...), FText::AsNumber(EntryIndex))` 拼带占位的文本
└─ 校验失败时 `Result = EDataValidationResult::Invalid;`（第 33 / 58 行）
```

### ⑥ `GetClass()->IsNative()` / `GetSuperClass()` 找原生父类（`.cpp` 第 41~59 行）★

```cpp
if (!GetClass()->IsNative())
{
	const UClass* ParentClass = GetClass()->GetSuperClass();
	const UClass* FirstNativeParent = ParentClass;
	while ((FirstNativeParent != nullptr) && !FirstNativeParent->IsNative())
	{
		FirstNativeParent = FirstNativeParent->GetSuperClass();
	}
	if (FirstNativeParent != ParentClass)
	{
		...
	}
}
```

```text
★ 这一段的逻辑：禁止「蓝图的蓝图」

├─ IsNative()：这个类是 C++ 类（true）还是蓝图类（false）
├─ GetSuperClass()：取父类
├─ while 循环：沿继承链往上爬，直到第一个 C++ 类（原生父类）
├─ 若原生父类 ≠ 直接父类 → 中间隔了一层蓝图 → 报错 Invalid
└─ ★ 用了 `FirstNativeParent != nullptr` 判断（先判空再调方法，安全）
```

### ⑦ `FText::AsCultureInvariant` + `GetPathNameSafe`（`.cpp` 第 55~56 行）

```cpp
FText::AsCultureInvariant(GetPathNameSafe(ParentClass)),
FText::AsCultureInvariant(GetPathNameSafe(FirstNativeParent))
```

```text
├─ `AsCultureInvariant`：不随语言变化的文本（路径名不进本地化）
├─ `GetPathNameSafe(对象)`：安全取路径（空指针不崩）
└─ ★ 第 54 行的 LOCTEXT 里有两个占位：`{0}` 与 `{1}`
```

### ⑧ `UpdateAssetBundleData` + `AddAdditionalAssetBundleData`（`.cpp` 第 67~78 行）

```cpp
void ULyraExperienceDefinition::UpdateAssetBundleData()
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

```text
├─ 先调父类（父类先灌自己的 Bundle 数据）
├─ 遍历每个 GameFeature 动作，把它的额外 Bundle 数据也加进来
├─ `AssetBundleData` 是父类 UPrimaryDataAsset 的成员（本类直接访问）
└─ ★ 整个函数包在 `#if WITH_EDITORONLY_DATA` 里
```

### ⑨ 四个 `UPROPERTY` 字段（`.h` 第 37~51 行）★

```cpp
UPROPERTY(EditDefaultsOnly, Category = Gameplay)
TArray<FString> GameFeaturesToEnable;

UPROPERTY(EditDefaultsOnly, Category=Gameplay)
TObjectPtr<const ULyraPawnData> DefaultPawnData;

UPROPERTY(EditDefaultsOnly, Instanced, Category="Actions")
TArray<TObjectPtr<UGameFeatureAction>> Actions;

UPROPERTY(EditDefaultsOnly, Category=Gameplay)
TArray<TObjectPtr<ULyraExperienceActionSet>> ActionSets;
```

```text
四个字段的写法差异（★ 照抄，别统一风格）：

| 行 | 差异点 |
|---|---|
| 37 | `Category = Gameplay`（等号两边**有空格**） |
| 42 | `Category=Gameplay`（等号两边**无空格**） |
| 46 | `Category="Actions"`（引号 + Instanced） |
| 50 | `Category=Gameplay`（无空格） |

★ Instanced：数组里的 UObject 对象随本资产「内联」保存（不是共享引用）
★ TObjectPtr<const ULyraPawnData>：指向 const 对象的指针（只读）
★ 字段名与类型：
   ├─ GameFeaturesToEnable：TArray<FString>（插件名字符串数组）
   ├─ DefaultPawnData：TObjectPtr<const ULyraPawnData>
   ├─ Actions：TArray<TObjectPtr<UGameFeatureAction>>
   └─ ActionSets：TArray<TObjectPtr<ULyraExperienceActionSet>>
```

### ⑩ `.cpp` 第 6~8 行：include 也带 `#if WITH_EDITOR`

```cpp
#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif
```

```text
├─ DataValidation.h 只在编辑器构建里 include（因为里面只有编辑器用的类型）
├─ 非编辑器构建里 #if 块整段不编译
└─ ★ 与 `.h` 第 24 行的 `#if WITH_EDITOR` 呼应 —— 声明与实现在同一个开关下
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 新建目录 | `Source\LyraGame\GameModes\` |
| `.h` 行数 | 代码 52 行 / 含注释 78 行 |
| `.cpp` 行数 | 代码 82 行 / 含注释 120 行 |
| `.h` 第 15 行 | `UCLASS(BlueprintType, Const)` |
| `.h` 第 16 行 | `class ULyraExperienceDefinition : public UPrimaryDataAsset` |
| `.h` 第 24 / 30 行 | `#if WITH_EDITOR` / `#if WITH_EDITORONLY_DATA` |
| `.h` 第 35 / 52 行 | `public:` 出现**两次** |
| `.h` 第 37 行 | `Category = Gameplay` 有空格；42 / 50 行无空格 |
| `.h` 第 46 行 | `Category="Actions"` + `Instanced` |
| `.h` 第 43 行 | `TObjectPtr<const ULyraPawnData> DefaultPawnData;` |
| `.h` 第 41 行 | `//@TODO: Make soft?` 保留英文 |
| `.h` 第 40 行 | `/** The default pawn class to spawn for players */` → 已译中文 |
| `.cpp` 第 12 / 81 行 | `#define LOCTEXT_NAMESPACE "LyraSystem"` / `#undef LOCTEXT_NAMESPACE` |
| `.cpp` 第 54 行 | `ExperienceInheritenceIsUnsupported` —— **源项目拼写错误，照抄** |
| `.cpp` 第 6~8 行 | `#if WITH_EDITOR` 包着 `#include "Misc/DataValidation.h"` |
| `.cpp` 第 18 / 64 / 66 / 79 行 | `#if WITH_EDITOR` / `#endif` / `#if WITH_EDITORONLY_DATA` / `#endif // WITH_EDITORONLY_DATA` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceDefinition.h:1-52`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceDefinition.cpp:1-82`
- `UPrimaryDataAsset`：`Engine/DataAsset.h`
- `UGameFeatureAction`：`GameFeatureAction.h`
- `EDataValidationResult` / `FDataValidationContext`：`Misc/DataValidation.h`