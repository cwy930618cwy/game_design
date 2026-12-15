# 15 — `LyraAbilitySourceInterface.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.h`（**36 行**）+ `.cpp`（**10 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（英文块注释已译成中文，`/**` `*/` 保留）。
> ⚠️ **一个接口要写两个类**：`U` 开头（空壳）+ `I` 开头（本体）。
> ⚠️ **两个宏不能写反**：`GENERATED_UINTERFACE_BODY()` / `GENERATED_IINTERFACE_BODY()`，**都不能用 `GENERATED_BODY()`**。

---

## 一、`LyraAbilitySourceInterface.h`（36 行代码 / 58 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止重复定义
#pragma once

// 引入接口基础设施；UInterface 与两个 GENERATED_*INTERFACE_BODY 宏都在这里
#include "UObject/Interface.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraAbilitySourceInterface.generated.h"

// 前置声明 UObject；源项目原文保留（Interface.h 其实已经带进来了）
class UObject;
// 前置声明物理材质；第 35 行形参 const UPhysicalMaterial* 只用指针，前置声明够
class UPhysicalMaterial;
// 前置声明标签容器；第 33/35 行形参 const FGameplayTagContainer* 只用指针
// ★ 注意用的是 struct 关键字 —— FGameplayTagContainer 是 USTRUCT 不是 UCLASS
struct FGameplayTagContainer;

/**
 * 任何「作为技能计算来源」的东西都要实现的基接口
 */
// 声明这是一个 UINTERFACE；空括号表示不额外加说明符
UINTERFACE()
// ★ U 开头的壳类：唯一作用是给 UHT 一个地方生成反射数据，本身不承载虚函数
// ★ 必须继承 UInterface
class ULyraAbilitySourceInterface : public UInterface
{
	// ★ U 类专用宏；写成 GENERATED_BODY() 或 GENERATED_IINTERFACE_BODY() 都编译报错
	GENERATED_UINTERFACE_BODY()
};

// ★ I 开头的本体类：不继承任何东西，纯虚函数都在这里
// ★ 类名与上面的 U 类只差第一个字母，其余必须完全一致，否则 UHT 报错
class ILyraAbilitySourceInterface
{
	// ★ I 类专用宏；与上面的 UINTERFACE_BODY 职责不同，不能互换
	GENERATED_IINTERFACE_BODY()

	/**
	 * 计算「距离衰减」的乘数
	 * 
	 * @param Distance		来源到目标的距离，用于技能计算（枪械就是子弹飞过的距离等）
	 * @param SourceTags	来源方聚合标签
	 * @param TargetTags	目标身上当前的聚合标签
	 * 
	 * @return 因距离而施加到基础属性值上的乘数（1.0 = 不衰减）
	 */
	// 纯虚函数：本类不给实现，派生类必须实现
	// ★ = 0 表示纯虚 → ILyraAbilitySourceInterface 不能实例化
	// ★ 两个标签形参默认 nullptr：很多场景不关心标签，可以不传
	// ★ 末尾 const：不修改自身状态
	virtual float GetDistanceAttenuation(float Distance, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr) const = 0;

	// 计算「物理材质衰减」的乘数；打在不同材质上伤害不同（如防弹材料 0.4）
	// ★ 同样纯虚 = 0，同样默认 nullptr，同样 const
	virtual float GetPhysicalMaterialAttenuation(const UPhysicalMaterial* PhysicalMaterial, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr) const = 0;
};
```

---

## 二、`LyraAbilitySourceInterface.cpp`（10 行代码 / 16 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraAbilitySourceInterface.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraAbilitySourceInterface)

// ★ 构造的是 U 类（壳），不是 I 类 —— I 类是纯虚抽象类，没有构造函数
// ★ 形参是 UE 的对象构造标准写法，可传初始值 / 替换子对象
// 函数体为空；★ { 与 } 紧邻写在同一行（源项目原文）
ULyraAbilitySourceInterface::ULyraAbilitySourceInterface(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{}
```

---

## 本段新元素

### ① 一个接口两个类（`.h` 第 15~19 行 + 第 21~37 行）

```cpp
UINTERFACE()
class ULyraAbilitySourceInterface : public UInterface    // ★ 壳：给引擎
{
	GENERATED_UINTERFACE_BODY()
};

class ILyraAbilitySourceInterface                       // ★ 本体：给 C++
{
	GENERATED_IINTERFACE_BODY()
	virtual float GetDistanceAttenuation(...) const = 0;
	...
};
```

```text
★ 全工程第一次出现 UINTERFACE，本轮最核心知识点

为什么必须拆成两个：
├─ UE 反射系统只能处理 UObject 派生类里的反射信息
│   → UINTERFACE() 必须配一个继承 UInterface 的 U 类，UHT 才有落脚点
├─ 但接口要被「任意类」多继承，不能带 UObject 开销
│   → 需要一个普通 C++ 类（不继承任何东西）承载虚函数
└─ 结果：U 类 = 空壳（只有宏），I 类 = 本体（只有纯虚函数）

命名硬规则（UHT 强制，写错报错）：
├─ U 类名 = "U" + X
├─ I 类名 = "I" + X
└─ 两者 X 部分必须完全一致 → U LyraAbilitySourceInterface / I LyraAbilitySourceInterface

两个类各自用在哪：
├─ 判「是否实现接口」→ 用 U 类作模板参数
│   if (Obj->Implements<ULyraAbilitySourceInterface>())
├─ 调接口方法 → Cast 到 I 类
│   const ILyraAbilitySourceInterface* Src = Cast<ILyraAbilitySourceInterface>(Obj);
│   if (Src) { float M = Src->GetDistanceAttenuation(1500.f); }
└─ ★ 写成 Cast<ULyraAbilitySourceInterface>(Obj) 永远返回 nullptr（壳不是实体）
```

### ② `GENERATED_UINTERFACE_BODY()` vs `GENERATED_IINTERFACE_BODY()`（`.h` 第 18 / 23 行）

```text
两个宏长得很像，职责完全不同：

├─ GENERATED_UINTERFACE_BODY()（放进 U 类）
│   └─ 生成 StaticClass()、反射注册、UInterface 相关虚函数
└─ GENERATED_IINTERFACE_BODY()（放进 I 类）
    └─ 生成反查用的静态 UClass* 成员

铁规：
├─ 写反 → 直接编译报错
├─ 都不能替换成 GENERATED_BODY()
│   （前 14 个文件里 UCLASS / USTRUCT 用的都是 GENERATED_BODY，接口不行）
└─ 都必须是各自类体里的第一件事
```

### ③ `UINTERFACE()` 空括号（`.h` 第 15 行）

```text
├─ 空括号 = 不加任何说明符
├─ ★ 没有 BlueprintType、没有 Blueprintable、没有 Const
├─ 对比：
│   ├─ 05 号 UCLASS(BlueprintType, Const, Meta=(DisplayName="Lyra Pawn Data"))
│   ├─ 14 号 USTRUCT(BlueprintType)
│   └─ 15 号 UINTERFACE()          ← 光秃秃
└─ 为什么不需要 Blueprintable：接口靠 C++ 派生实现，不需要蓝图继承
```

### ④ 两个 `= 0` 纯虚函数（`.h` 第 34 / 36 行）

```cpp
virtual float GetDistanceAttenuation(...) const = 0;
virtual float GetPhysicalMaterialAttenuation(...) const = 0;
```

```text
├─ = 0 = 纯虚：本类不给实现，派生类**必须**实现
├─ 后果：ILyraAbilitySourceInterface 是抽象类，不能实例化
│   ILyraAbilitySourceInterface Obj;   ← 编译报错「无法实例化抽象类」
├─ ★ 与 13 号对比（很重要）：
│   ├─ 13 号 GameplayMessageProcessor::StartListening()  → 有空实现，派生类可重写可不重写
│   └─ 15 号 GetDistanceAttenuation() ... = 0;           → 纯虚，派生类必须重写
├─ 为什么这里强制：接口语义就是「你必须能回答这两个问题」
└─ 两个方法都带 const：承诺不修改自身
```

### ⑤ 默认参数 `= nullptr`（`.h` 第 34 / 36 行）

```cpp
virtual float GetDistanceAttenuation(float Distance,
    const FGameplayTagContainer* SourceTags = nullptr,
    const FGameplayTagContainer* TargetTags = nullptr) const = 0;
```

```text
├─ 两个标签形参是**指针** + 默认 nullptr
├─ 为什么用指针不用引用：
│   ├─ 引用必须绑到一个真实对象，无法表达「没有」
│   ├─ 指针可以 nullptr，表示「这次不算标签」
│   └─ 与 UGameplayEffect 传 AggregatedSourceTags 的习惯一致
├─ 调用方两种写法都合法：
│   Src->GetDistanceAttenuation(1500.f);
│   Src->GetDistanceAttenuation(1500.f, &SrcTags, &TgtTags);
└─ ★ 默认值只写在声明（.h）；.cpp 实现处**不许重复写** = nullptr（写了报错）
```

### ⑥ `struct FGameplayTagContainer;` 用 struct 关键字（`.h` 第 12 行）

```text
├─ class UObject;                 ← UCLASS 用 class
├─ class UPhysicalMaterial;       ← UCLASS 用 class
└─ struct FGameplayTagContainer;  ← USTRUCT 用 struct（★ UFUNCTION/USTRUCT 类型）

★ C++ 里 class / struct 前置声明技术上可混用（编译器不报错），
  但 UE 约定：UCLASS 用 class，USTRUCT 用 struct，照抄不改

对比 14 号：那个一个前置声明都没有（靠 CoreMinimal 间接包含）
```

### ⑦ `.cpp` 构造的是 **U 类**（`.cpp` 第 7~9 行）

```cpp
ULyraAbilitySourceInterface::ULyraAbilitySourceInterface(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{}
```

```text
├─ ★ 是 ULyraAbilitySourceInterface（U 开头），不是 ILyraAbilitySourceInterface
│   I 类是纯虚抽象类，没有构造函数，也无法 new
├─ 形参 const FObjectInitializer&：
│   ├─ UE 对象构造的标准写法
│   ├─ 可传初始值、替换子对象（CreateDefaultSubobject 时用）
│   └─ 对比 04 号 ULyraGameData 用的是无参 ULyraGameData(); —— 两种都合法
├─ : Super(ObjectInitializer) 转发给父类 UInterface
├─ ★ 初始化列表的冒号前要有 **Tab 缩进**（源项目原文）
└─ 函数体是空的 {}（第 8~9 行，`{` 与 `}` 紧邻）
```

### ⑧ `FObjectInitializer` 从哪来（`.cpp` 第 7 行）

```text
├─ 声明在 UObject/UObjectGlobals.h
├─ 不需要单独 include：UObject/Interface.h → UObject.h 链上已经带进来了
├─ 它的作用：
│   ├─ 保存「构造时要用的初始值」
│   ├─ 支持 ObjectInitializer.SetDefaultSubobjectClass<T>() 换子类
│   └─ 支持 CreateDefaultSubobject 时把子对象挂到正确的外层
└─ ★ 本文件不用它做任何事，只是转发给 Super，源项目原文如此
```

### ⑨ 块注释里的 `@param` / `@return`（`.h` 第 25~32 行）

```cpp
/**
 * 计算「距离衰减」的乘数
 * 
 * @param Distance		来源到目标的距离，用于技能计算（枪械就是子弹飞过的距离等）
 * @param SourceTags	来源方聚合标签
 * @param TargetTags	目标身上当前的聚合标签
 * 
 * @return 因距离而施加到基础属性值上的乘数（1.0 = 不衰减）
 */
```

```text
├─ 这是 Doxygen 风格的文档注释，UE 引擎源码通篇使用
├─ @param 后面用 **Tab** 对齐（源项目原文，不是空格）
├─ 已被译成中文，但 @param / @return 标签本身保留英文
│   （它们是 Doxygen 语法关键字，不是「注释内容」，改了 IDE 就不识别）
└─ ★ 这类语法关键字属于「允许保留英文」的范畴，与 TEXT() 同理
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\AbilitySystem\`（已存在，14 轮建的上层） |
| `.h` 行数 | 代码 36 行 / 含注释 62 行 |
| `.cpp` 行数 | 代码 10 行 / 含注释 17 行 |
| `.h` 第 9~11 行 | 三个前置声明：`class UObject;` / `class UPhysicalMaterial;` / **`struct`** `FGameplayTagContainer;` |
| `.h` 第 15 行 | `UINTERFACE()` —— **空括号，零说明符** |
| `.h` 第 16 行 | `class ULyraAbilitySourceInterface : public UInterface` —— **继承 UInterface** |
| `.h` 第 18 行 | `GENERATED_UINTERFACE_BODY()` —— **U 类专用宏** |
| `.h` 第 21 行 | `class ILyraAbilitySourceInterface` —— **不继承任何东西** |
| `.h` 第 23 行 | `GENERATED_IINTERFACE_BODY()` —— **I 类专用宏** |
| 两个类名 | 只差首字母 `U` / `I`，其余完全一致 |
| `.h` 第 34 / 36 行 | 两个方法都以 `const = 0;` 结尾 —— **纯虚** |
| 默认参数 | `= nullptr` 只出现在 `.h`，`.cpp` **不重复** |
| `.cpp` 第 7 行 | `ULyraAbilitySourceInterface::ULyraAbilitySourceInterface` —— **构造 U 类** |
| `.cpp` 第 8 行 | `: Super(ObjectInitializer)` —— **Tab 缩进** |
| `.cpp` 第 9 行 | `{}` —— `{` 与 `}` **紧邻，无空行** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.h:1-36`（全 36 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.cpp:1-10`（全 10 行实查）
- `UInterface` / `GENERATED_UINTERFACE_BODY` / `GENERATED_IINTERFACE_BODY`：`UObject\Interface.h`
- `FObjectInitializer`：`UObject\UObjectGlobals.h`（经 Interface.h 间接包含）