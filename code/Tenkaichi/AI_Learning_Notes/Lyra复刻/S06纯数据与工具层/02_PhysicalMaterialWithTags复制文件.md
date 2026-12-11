# 02 — `PhysicalMaterialWithTags.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Physics\PhysicalMaterialWithTags.h`（**28 行**）+ `.cpp`（**11 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Physics\PhysicalMaterialWithTags.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（英文块注释改中文，被注释掉的代码要抄）。

---

## 一、`PhysicalMaterialWithTags.h`（28 行）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入标签容器；FGameplayTagContainer 在这里
#include "GameplayTagContainer.h"
// 引入物理材质基类；UPhysicalMaterial 在这里
#include "PhysicalMaterials/PhysicalMaterial.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，且名字必须与文件名一致
#include "PhysicalMaterialWithTags.generated.h"

// 前置声明 UObject；第 23 行的 FObjectInitializer 间接用到，这里无需完整定义
class UObject;

// ★ 源项目残留：这段块注释写的是 ULyraWeaponInstance（武器实例），不是本类
// 原文：A piece of equipment representing a weapon spawned and applied to a pawn
// 译文：一件装备，表示一把已被生成并应用到 Pawn 上的武器
// 铁律：源项目细节原样保留，不修正这个注释错误
/**
 * ULyraWeaponInstance
 *
 * A piece of equipment representing a weapon spawned and applied to a pawn
 */
// 声明这是一个 UCLASS；让 UHT 为它生成反射代码
UCLASS()
// 定义带标签的物理材质类；继承 UPhysicalMaterial
class UPhysicalMaterialWithTags : public UPhysicalMaterial
{
	// UHT 生成的样板代码；每个 UCLASS 必须写，负责构造函数、反射注册等
	GENERATED_BODY()

public:
	// 构造函数；默认参数让 new 时能自动拿到 FObjectInitializer
	UPhysicalMaterialWithTags(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 本物理材质的标签容器；游戏代码用它判断「这是什么材质」
	// 可在编辑器任意处编辑，蓝图只读
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=PhysicalProperties)
	FGameplayTagContainer Tags;
};
```

---

## 二、`PhysicalMaterialWithTags.cpp`（11 行）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "PhysicalMaterialWithTags.h"

// UE5 新特性：把 UHT 为本文件生成的反射代码内联进来
// 参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(PhysicalMaterialWithTags)

// 构造函数实现；把 ObjectInitializer 原样交给父类 UPhysicalMaterial
// 函数体为空：本类没有任何需要在构造时初始化的东西
UPhysicalMaterialWithTags::UPhysicalMaterialWithTags(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}
```

---

## 本段新元素

### ① `UCLASS()`（第 17 行）

```text
┌─ 是什么：UHT（Unreal Header Tool）识别的标记宏
├─ 作用：告诉 UHT「这个类要参与反射」，于是生成：
│   ├─ StaticClass() 静态函数
│   ├─ 属性链表（用于序列化、编辑器面板、蓝图访问）
│   └─ 构造函数包装（支持 FObjectInitializer）
├─ 括号空着 = 用默认设置
└─ 常见参数：Blueprintable / BlueprintType / Abstract / MinimalAPI / NotBlueprintable
```

### ② `GENERATED_BODY()`（第 20 行）

```text
┌─ 是什么：UHT 生成代码的「插槽」，宏在编译时被替换成一大段代码
├─ 必须写在 class body 的最开头、访问修饰符之前
├─ 它生成的内容包括：
│   ├─ 默认构造函数的声明/定义
│   ├─ 静态类信息
│   └─ 属性注册
└─ 常见变体：GENERATED_UCLASS_BODY()（旧式，自己声明构造函数）
```

### ③ `UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=PhysicalProperties)`（第 26 行）

```text
三个说明符逐个拆：
├─ EditAnywhere            → 编辑器里任何地方都能改（细节面板、蓝图默认值）
├─ BlueprintReadOnly       → 蓝图里能读不能写
└─ Category=PhysicalProperties → 细节面板里的分组标题（显示为 Physical Properties）

★ Category 的值有空格：源码写 PhysicalProperties（无空格），编辑器自动转成 "Physical Properties"
```

### ④ `#include "PhysicalMaterialWithTags.generated.h"`（第 8 行）

```text
┌─ 这个文件现在不存在，编译时才由 UHT 生成
├─ 生成位置：Intermediate\Build\<Platform>\<Config>\<Module>\UHT\
├─ 三条铁律：
│   ├─ 必须是本 .h 的最后一个 include（UHT 会 static_assert 检查）
│   ├─ 名字必须是「本文件名 + .generated.h」
│   └─ 不能手动创建同名文件
└─ 漏掉它 → 报错「GENERATED_BODY 必须配合 generated.h」
```

### ⑤ `UE_INLINE_GENERATED_CPP_BY_NAME(PhysicalMaterialWithTags)`（.cpp 第 5 行）

```text
UE5 新写法，替代旧版在 .cpp 里 include "XXX.gen.cpp"：
├─ 作用：把 UHT 生成的反射实现内联进本编译单元
├─ 好处：少一个 .cpp、增量编译更准、链接更快
├─ 参数：头文件名（不含 .h），必须完全一致
└─ 老项目里可能见到 #include "XXX.gen.cpp" — 那是 UE4 写法
```

### ⑥ `const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()`（第 23 行）

```text
┌─ FObjectInitializer 是什么：UObject 构造时的「装配说明书」
│   里面包含：Outer、Name、模板对象（Archetype）、属性覆盖值等
├─ 为什么要有默认值 Get()：
│   ├─ 正常反射创建 → 引擎传入现成的 initializer
│   └─ 代码里直接 new 时 → 自动用 Get() 拿一个临时版本
├─ 为什么用 const& ：避免拷贝，且构造函数不应该改它
└─ 与 .cpp 的配对：.cpp 里绝对不能重复写默认值（否则报「重定义默认参数」）
```

### ⑦ `: Super(ObjectInitializer)`（.cpp 第 8 行）

```text
┌─ Super 是什么：UE 的宏，等价于「基类名」，这里是 UPhysicalMaterial
├─ 作用：调用父类构造函数，把 initializer 传上去
└─ 为什么必须传：UObject 体系里，initializer 要在继承链上逐层传递，
                 否则上层的属性初始化会丢失
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 28 行 |
| `.cpp` 行数 | 11 行 |
| 第 8 行 `.generated.h` | 是**最后一个** include |
| 第 12~16 行块注释 | 写的是 `ULyraWeaponInstance`（源项目残留，不修正） |
| 第 23 行 | 有 `= FObjectInitializer::Get()` |
| `.cpp` 第 7 行 | **没有** `= FObjectInitializer::Get()` |
| `.cpp` 第 8 行 | `Super(ObjectInitializer)` 传了参数 |