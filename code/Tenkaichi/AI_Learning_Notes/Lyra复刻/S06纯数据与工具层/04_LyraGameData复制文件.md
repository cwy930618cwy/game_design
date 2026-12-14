# 04 — `LyraGameData.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraGameData.h`（**42 行**）+ `.cpp`（**15 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraGameData.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**。
> ⚠️ **`.cpp` 第 12 行有源项目 bug（类名写两遍），必须照抄。**
> ⚠️ **`.cpp` 第 4 行 include 的 `LyraAssetManager.h` 现在还不存在，照写，下一轮才建。**

---

## 一、`LyraGameData.h`（42 行）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入数据资产基类；UPrimaryDataAsset 在这里
#include "Engine/DataAsset.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraGameData.generated.h"

// 前置声明 GE 类；三个 TSoftClassPtr 模板参数要用
class UGameplayEffect;
// 前置声明 UObject；UPrimaryDataAsset 间接用到，这里不需要完整定义
class UObject;

// ULyraGameData
// 不可变的全局游戏数据资产
// ★ 源项目原文：Non-mutable data asset that contains global game data.
/**
 * ULyraGameData
 *
 *	Non-mutable data asset that contains global game data.
 */
// 声明 UCLASS；三个参数含义见下方「本段新元素」
UCLASS(BlueprintType, Const, Meta = (DisplayName = "Lyra Game Data", ShortTooltip = "Data asset containing global game data."))
// 全局游戏数据资产类；继承 UPrimaryDataAsset
class ULyraGameData : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:

	// 构造函数；实现在 .cpp（空实现）
	ULyraGameData();

	// 返回已加载的游戏数据；实现在 .cpp，转发给 ULyraAssetManager
	static const ULyraGameData& Get();

public:

	// 施加伤害用的 GE；用 SetByCaller 传递伤害数值
	UPROPERTY(EditDefaultsOnly, Category = "Default Gameplay Effects", meta = (DisplayName = "Damage Gameplay Effect (SetByCaller)"))
	TSoftClassPtr<UGameplayEffect> DamageGameplayEffect_SetByCaller;

	// 施加治疗用的 GE；用 SetByCaller 传递治疗数值
	UPROPERTY(EditDefaultsOnly, Category = "Default Gameplay Effects", meta = (DisplayName = "Heal Gameplay Effect (SetByCaller)"))
	TSoftClassPtr<UGameplayEffect> HealGameplayEffect_SetByCaller;

	// 增删动态标签用的 GE
	UPROPERTY(EditDefaultsOnly, Category = "Default Gameplay Effects")
	TSoftClassPtr<UGameplayEffect> DynamicTagGameplayEffect;
};
```

---

## 二、`LyraGameData.cpp`（15 行）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraGameData.h"
// 引入资产管理器；ULyraAssetManager 在这里（★ 本文件暂时编译不过，下一轮才建）
#include "LyraAssetManager.h"

// UE5 新特性：内联 UHT 生成的反射代码
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraGameData)

// 构造函数；空实现
ULyraGameData::ULyraGameData()
{
}

// 返回全局游戏数据；★ 源项目这里把类名写了两遍，必须照抄
const ULyraGameData& ULyraGameData::ULyraGameData::Get()
{
	return ULyraAssetManager::Get().GetGameData();
}
```

---

## 本段新元素

### ① `UPrimaryDataAsset`（第 18 行）

```text
继承链：UPrimaryDataAsset → UDataAsset → UObject

├─ UDataAsset（DataAsset.h:20）
│   最基础的数据资产，能被编辑器当资产创建
└─ UPrimaryDataAsset（DataAsset.h:46）
    多了 GetPrimaryAssetId() —— 能被「资产管理器」按 ID 索引

为什么用 UPrimaryDataAsset 而不是 UDataAsset：
因为 ULyraAssetManager（05 号文件）要用 PrimaryAssetId 从 AssetManager 里查它
```

### ② `UCLASS(BlueprintType, Const, Meta = (...))`（第 17 行）

```text
四个部分逐个拆：
├─ BlueprintType
│   允许在蓝图里当变量类型（蓝图能看到 ULyraGameData 类型）
├─ Const
│   ★ 不是 C++ 的 const，是 UCLASS 说明符
│   → 本类所有 UPROPERTY 在运行时只读，蓝图与 C++ 都不能改
│   → 配合注释「Non-mutable data asset」
├─ Meta = (DisplayName = "Lyra Game Data")
│   编辑器里显示的名字（类名是 ULyraGameData，显示时去掉 U 前缀不够好看，手动指定）
└─ Meta = (ShortTooltip = "Data asset containing global game data.")
    鼠标悬停时的提示文字
```

### ③ `TSoftClassPtr<UGameplayEffect>`（第 33 / 37 / 41 行）

```text
┌─ 是什么：类的「软引用」指针
├─ 与 TSubclassOf 的区别：
│   ├─ TSubclassOf<UGameplayEffect>    → 硬引用，加载资产时立刻加载类
│   └─ TSoftClassPtr<UGameplayEffect>  → 软引用，只存路径，用时才加载
├─ 为什么这里用软引用：
│   全局数据资产每个系统都读，硬引用会连锁加载几十个 GE 类
├─ 怎么用：
│   UClass* Cls = DamageGameplayEffect_SetByCaller.LoadSynchronous();
│   或异步 LoadAsync(...)
└─ 定义在 SoftObjectPtr.h 第 762 行
```

### ④ `UPROPERTY(EditDefaultsOnly, Category = "...", meta = (DisplayName = "..."))`（第 32 / 36 / 40 行）

```text
四个说明符：
├─ EditDefaultsOnly
│   只能在「类默认值」里改，实例上改不了
│   → 数据资产只有一个实例，所以等价于「在资产详情面板里可编辑」
├─ Category = "Default Gameplay Effects"
│   细节面板的分组标题（带引号，因为含空格）
├─ meta = (DisplayName = "Damage Gameplay Effect (SetByCaller)")
│   面板上显示的字段名；不写就显示变量名（一长串下划线不好看）
└─ 第 40 行没有 DisplayName
    因为 DynamicTagGameplayEffect 本身可读，不需要额外美化
```

### ⑤ `static const ULyraGameData& Get()`（第 27 行）

```text
三个限定逐个拆：
├─ static          不需要实例，ULyraGameData::Get() 直接调
├─ const&          返回常量引用 —— 调用方拿不到可写引用（配合第 17 行 Const）
└─ 返回类型 ULyraGameData
                   注意不是指针；实现里返回 ULyraAssetManager 持有的那一份

为什么用引用不用指针：
├─ 保证非空：AssetManager 一定会加载它，不存在「没配」的情况
└─ 用指针就要到处判空
```

### ⑥ `.cpp` 第 12 行的双类名 bug

```cpp
const ULyraGameData& ULyraGameData::ULyraGameData::Get()
                     └──────┬──────┘
                        多写一遍

正确写法：const ULyraGameData& ULyraGameData::Get()

为什么多写了还能编译通过：
├─ ULyraGameData::ULyraGameData 是「注入类名」（injected-class-name）
│   → 在类作用域内，类名本身就可以当类型名用
├─ 所以 ULyraGameData::ULyraGameData 等价于 ULyraGameData::
└─ 编译器把它当成「类内的 Get 定义」，最终指向同一个函数

★ 这是 Epic 的笔误，铁律要求原样保留，不许修正
```

### ⑦ `.h` 第 22 / 29 行两个 `public:`

```cpp
public:              ← 第一组：函数
	ULyraGameData();
	static const ULyraGameData& Get();

public:              ← 第二组：数据
	UPROPERTY(...) ...
```

```text
逻辑上只需要一个 public:（默认就是 public 之外的都显式写）。
但 Lyra 用「两个 public:」把接口与数据分组，可读性更强。
★ 原样保留，两个都要写
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 42 行 |
| `.cpp` 行数 | 15 行 |
| `.h` 第 7 行 | `.generated.h` 是最后一个 include |
| `.h` 第 17 行 | 有 `Const` 与两个 `Meta` |
| `.h` 第 22 与 29 行 | **两个** `public:` |
| `.h` 第 33/37/41 行 | 都是 `TSoftClassPtr`（不是 `TSubclassOf`） |
| `.cpp` 第 12 行 | `ULyraGameData::ULyraGameData::Get()`（**类名两遍，照抄**） |
| `.cpp` 第 4 行 | include 了还不存在的 `LyraAssetManager.h`（照写） |