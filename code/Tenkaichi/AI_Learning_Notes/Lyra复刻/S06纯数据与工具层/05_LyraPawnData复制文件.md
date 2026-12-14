# 05 — `LyraPawnData.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Character\LyraPawnData.h`（**52 行**）+ `.cpp`（**14 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Character\LyraPawnData.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**。
> ⚠️ **本文件需要先新建 `Character` 目录**（`Source\LyraGame\Character\`）。
> ⚠️ **`.h` 第 23 行有 `LYRAGAME_API` 模块导出宏，前 4 个文件都没有，不能漏。**

---

## 一、`LyraPawnData.h`（52 行代码 / 68 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入数据资产基类；UPrimaryDataAsset 在这里
#include "Engine/DataAsset.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraPawnData.generated.h"

// 前置声明引擎的 Pawn 基类；第 35 行 TSubclassOf<APawn> 的模板参数
class APawn;
// 前置声明能力集；第 39 行 TArray<TObjectPtr<ULyraAbilitySet>> 的模板参数
class ULyraAbilitySet;
// 前置声明能力标签关系映射；第 43 行 TObjectPtr 的目标类型
class ULyraAbilityTagRelationshipMapping;
// 前置声明相机模式；第 51 行 TSubclassOf<ULyraCameraMode> 的模板参数
class ULyraCameraMode;
// 前置声明输入配置；第 47 行 TObjectPtr 的目标类型
class ULyraInputConfig;
// 前置声明 UObject；源项目原文如此，本文件不需要它的完整定义
class UObject;


// ULyraPawnData
// 不可变的 Pawn 配数据资产
// ★ 源项目原文：Non-mutable data asset that contains properties used to define a pawn.
/**
 * ULyraPawnData
 *
 *	Non-mutable data asset that contains properties used to define a pawn.
 */
// 声明 UCLASS；★ BlueprintType 让蓝图能当变量类型、Const 让属性只读、Meta 指定编辑器显示名与提示
UCLASS(BlueprintType, Const, Meta = (DisplayName = "Lyra Pawn Data", ShortTooltip = "Data asset used to define a Pawn."))
// ★ LYRAGAME_API 是模块导出宏，让别的模块能链接本类；前 4 个文件都没有它
class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:

	// 构造函数；★ 带 ObjectInitializer，必须原样交给 Super
	ULyraPawnData(const FObjectInitializer& ObjectInitializer);

public:

	// 本 Pawn 要生成的类；正常应派生自 ALyraPawn 或 ALyraCharacter
	// 只能在类默认值改，蓝图只读，归到 Lyra|Pawn 分组
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Pawn")
	TSubclassOf<APawn> PawnClass;

	// 授予本 Pawn 能力系统的一组能力集；数组里每个元素都是一个能力集合资产
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Abilities")
	TArray<TObjectPtr<ULyraAbilitySet>> AbilitySets;

	// 本 Pawn 的能力标签关系映射；决定哪个标签会阻塞哪个能力
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Abilities")
	TObjectPtr<ULyraAbilityTagRelationshipMapping> TagRelationshipMapping;

	// 玩家控制的 Pawn 用它创建输入映射、绑定输入动作
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Input")
	TObjectPtr<ULyraInputConfig> InputConfig;

	// 玩家控制的 Pawn 的默认相机模式
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Camera")
	TSubclassOf<ULyraCameraMode> DefaultCameraMode;
};
```

---

## 二、`LyraPawnData.cpp`（14 行代码 / 20 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraPawnData.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraPawnData)

// 构造函数实现；把 ObjectInitializer 原样交给父类
ULyraPawnData::ULyraPawnData(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：调用父类构造函数并传入 ObjectInitializer
	: Super(ObjectInitializer)
{
	// 默认 Pawn 类置空
	PawnClass = nullptr;
	// 默认输入配置置空
	InputConfig = nullptr;
	// 默认相机模式置空
	DefaultCameraMode = nullptr;
}
```

---

## 本段新元素

### ① `LYRAGAME_API`（第 23 行）

```text
┌─ 是什么：模块导出宏，全名定义在 LyraGame 模块的 API 导出头里
├─ 作用：把 ULyraPawnData 的符号导出到 DLL 外
│        → LyraEditor 模块、其他插件才能链接这个类
├─ 与 UCLASS 的关系：无关！UCLASS 管反射，LYRAGAME_API 管链接
├─ 判断要不要写：
│   ├─ 会被「模块之外」引用的 UCLASS → 写
│   └─ 只在模块内部用 → 不写（前 4 个文件就是这种情况）
└─ 为什么本类要写：
    因为 LyraEditor（S22）与 ShooterCore（S23）都要读 ULyraPawnData
```

### ② `TSubclassOf<APawn>`（第 35 行）

```text
┌─ 是什么：类的硬引用模板，内部存 UClass*
├─ 与 TObjectPtr<APawn> 的区别：
│   ├─ TObjectPtr<APawn>   → 存「一个 APawn 实例」（对象）
│   └─ TSubclassOf<APawn>  → 存「APawn 的哪个子类」（类型）
├─ 这里为什么用 TSubclassOf：
│   要的是「生成什么」，不是「已经有的那个」，所以存类
└─ 怎么用：UWorld::SpawnActor<APawn>(PawnData->PawnClass, ...)
```

### ③ `TArray<TObjectPtr<ULyraAbilitySet>>`（第 39 行）

```text
┌─ 是什么：对象指针数组
├─ 为什么套 TObjectPtr 而不是裸指针：
│   ├─ GC 能追踪 TArray 里的每个元素
│   └─ 编辑器能显示引用关系图（裸指针做不到）
├─ 为什么是数组不是单个：
│   一个 Pawn 可以有多个能力集（基础能力 + 武器能力 + 天赋能力）
│   → 分开建资产，组合时塞进同一个数组
└─ 怎么用：for (ULyraAbilitySet* Set : PawnData->AbilitySets) { Set->GiveToAbilitySystem(...); }
```

### ④ `UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Xxx")`（第 34/38/42/46/50 行）

```text
三个说明符逐个拆：
├─ EditDefaultsOnly
│   只能在类默认值（资产本身）里改，实例上改不了
├─ BlueprintReadOnly
│   蓝图能读不能写 —— 配合第 22 行 UCLASS 的 Const，双保险
└─ Category = "Lyra|Pawn" / "Lyra|Abilities" / "Lyra|Input" / "Lyra|Camera"
    竖线 | 是 UE 的分组嵌套语法：
    ├─ 生成顶层组 Lyra
    └─ 下面再分 Pawn / Abilities / Input / Camera 四个子组
```

### ⑤ 构造函数带 `ObjectInitializer`（第 29 / 7 行）

```text
与第 04 号文件（ULyraGameData）的差别：
├─ ULyraGameData()              ← 无参
└─ ULyraPawnData(const FObjectInitializer& ObjectInitializer)   ← 带参

为什么这里要带：
因为 .cpp 里写了 : Super(ObjectInitializer)
→ 需要把初始化器沿继承链上传，上层属性初始化才不丢

注意：声明处**没有**默认实参 = FObjectInitializer::Get()
（第 02 号文件 PhysicalMaterialWithTags 有，这里没有，原样照抄）
```

### ⑥ `.cpp` 只置空 3 个成员（第 10~12 行）

```text
构造函数里只有三行赋值：
	PawnClass = nullptr;
	InputConfig = nullptr;
	DefaultCameraMode = nullptr;

为什么没有 AbilitySets 和 TagRelationshipMapping：
├─ AbilitySets       是 TArray      → 默认构造即空数组
├─ TagRelationshipMapping 是 TObjectPtr → 默认构造即空指针
└─ 另外三个虽然也默认为空，但 Lyra 习惯显式写出来（让人一眼看到初始状态）

★ 原样照抄，不要「补全」成 5 行
```

### ⑦ 6 个前置声明排在一起（第 9~14 行）

```text
class APawn;
class ULyraAbilitySet;
class ULyraAbilityTagRelationshipMapping;
class ULyraCameraMode;
class ULyraInputConfig;
class UObject;
```

```text
为什么能全用前置声明：
├─ 第 35/51 行 TSubclassOf<T>       → 只需要 T 的类型名
├─ 第 39/43/47 行 TObjectPtr<T>     → 只需要 T 的类型名
└─ 5 个模板参数全都只当「类型名」用，不需要 sizeof、不需要成员

如果写成按值成员 TAbilitySets AbilitySets; → 就必须 #include 完整定义
为什么全放在 UCLASS 之前：
└─ 因为 UCLASS 下面的成员声明立刻要用它们
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 52 行 / 含注释 68 行 |
| `.cpp` 行数 | 代码 14 行 / 含注释 20 行 |
| `.h` 第 23 行 | `class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset`（**带 API 宏**） |
| `.h` 第 22 行 | `UCLASS` 里有 `BlueprintType, Const, Meta` 三样 |
| `.h` 第 31 行 | 有**第二个** `public:`（源项目原文） |
| `.h` 第 9~14 行 | **6 个**前置声明，顺序 APawn → AbilitySet → TagMapping → CameraMode → InputConfig → UObject |
| `.h` 第 35 行 | `TSubclassOf<APawn>`（不是 `TObjectPtr`） |
| `.h` 第 39 行 | `TArray<TObjectPtr<ULyraAbilitySet>>`（套了两层） |
| `.h` 第 51 行 | `TSubclassOf<ULyraCameraMode>`（不是 `TObjectPtr`） |
| `.cpp` 第 8 行 | `: Super(ObjectInitializer);` |
| `.cpp` 第 10~12 行 | **3 个** `= nullptr`（不是 5 个） |
| 目录 | 新建了 `Source\LyraGame\Character\` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Character\LyraPawnData.h:1-52`
- `E:\ue5\LyraStarterGame\Source\LyraGame\Character\LyraPawnData.cpp:1-14`
- `LYRAGAME_API` 定义：`E:\ue5\LyraStarterGame\Source\LyraGame\LyraGame.Build.cs`（模块名 `LyraGame` → 宏自动生成）
- `TSubclassOf` / `TObjectPtr`：`CoreUObject\Public\UObject\ObjectPtr.h`、`Templates\SubclassOf.h`