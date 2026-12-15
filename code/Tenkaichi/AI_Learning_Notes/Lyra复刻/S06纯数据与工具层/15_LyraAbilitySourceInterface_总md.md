# 15 — `AbilitySystem\LyraAbilitySourceInterface.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.h`（**36 行**）+ `.cpp`（**10 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraAbilitySourceInterface.h` + `.cpp`
> **⚠️ S06 第 15 个文件 —— 全工程第一个 `UINTERFACE` 纯接口**，教「一个接口为什么要写两个类」。
> ✅ **本轮可独立编译**：只依赖 `UObject/Interface.h`。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**「伤害来源」的资质证书**——任何想当「技能计算来源」的东西（枪、火箭筒、陷阱），必须能回答两个问题：

```text
问题 1：距离越远，伤害衰减多少？        → GetDistanceAttenuation
问题 2：打在什么材质上，伤害衰减多少？   → GetPhysicalMaterialAttenuation

为什么需要「接口」而不是「基类」：
├─ 武器 LyraWeaponInstance 已经是 ULyraEquipmentInstance 的子类
│   陷阱 ALyraTrapActor 已经是 AActor 的子类
├─ C++ 单继承：它们没法再继承一个 ULyraAbilitySourceBase
└─ 接口（纯虚类）可以「多继承」，谁都能贴这张证书
```

**关键设计**：两个方法都返回 `float`（乘数），**1.0 = 不衰减**：

```text
最终伤害 = 基础伤害 × GetDistanceAttenuation(距离) × GetPhysicalMaterialAttenuation(材质)

├─ 距离 0 米  → 1.0
├─ 距离 20 米 → 0.6
└─ 打在防弹材料上 → 0.4
```

---

## 二、八个设计要点

### ① 一个接口要写**两个类**（第 14~18 行 + 第 20~36 行）

```cpp
UINTERFACE()
class ULyraAbilitySourceInterface : public UInterface      // ★ U 开头：给引擎看的壳
{
	GENERATED_UINTERFACE_BODY()
};

class ILyraAbilitySourceInterface                          // ★ I 开头：给 C++ 用的本体
{
	GENERATED_IINTERFACE_BODY()
	...
};
```

```text
★ 这是本轮最核心的知识点，全工程第一次出现

为什么必须两个类（UE 反射的硬性要求）：
├─ UE 的反射系统只能处理 UObject 派生类的「信息」
│   UINTERFACE() 必须配一个继承 UInterface 的 U 类，UHT 才有地方生成反射数据
├─ 但「接口的行为」要能被普通类多继承，不能带 UObject 的开销
│   → 需要一个**普通 C++ 类**（不继承任何东西）承载虚函数
└─ 于是拆成：
    ├─ ULyraAbilitySourceInterface : public UInterface   ← 空壳，只放 GENERATED_UINTERFACE_BODY()
    └─ ILyraAbilitySourceInterface                        ← 本体，放纯虚函数

命名规则（UHT 强制）：
├─ U 类名 = U + 去掉 U 的 I 类名：U LyraAbilitySourceInterface / I LyraAbilitySourceInterface
├─ 只差第一个字母（U ↔ I），其余必须完全一致，否则 UHT 报错
└─ 两个都叫 LyraAbilitySourceInterface，只是前缀不同

谁用哪个：
├─ 判断「这个对象是不是实现了接口」→ 用 U 类
│   if (Obj->Implements<ULyraAbilitySourceInterface>())
├─ 调接口方法 → 用 I 类 + Cast
│   const ILyraAbilitySourceInterface* Source = Cast<ILyraAbilitySourceInterface>(Obj);
└─ ★ 业务代码里你只会看到 I 类，U 类是给引擎的
```

### ② `GENERATED_UINTERFACE_BODY()` vs `GENERATED_IINTERFACE_BODY()`

```cpp
GENERATED_UINTERFACE_BODY()   // 在 U 类里
GENERATED_IINTERFACE_BODY()   // 在 I 类里
```

```text
├─ 两个宏长得像，但职责完全不同：
│   ├─ UINTERFACE_BODY  → 生成 StaticClass()、反射注册、UInterface 相关的虚函数
│   └─ IINTERFACE_BODY  → 生成 UInterface 的反查函数（UClass* UClass 静态成员）
├─ ★ 写反了直接编译报错，不是「换个名字也能编过」
├─ ★ 两个宏都必须是各自类体里的第一件事
└─ 对比前面 14 个文件：
    ├─ UCLASS 用 GENERATED_BODY()
    ├─ USTRUCT 用 GENERATED_BODY()
    └─ UINTERFACE 用这两个专用宏（不能用 GENERATED_BODY）
```

### ③ `UINTERFACE()` 空括号（第 14 行）

```cpp
UINTERFACE()
```

```text
├─ 空括号 = 不加任何说明符
├─ ★ 注意没有 BlueprintType / Blueprintable / Const
├─ 为什么不需要 Blueprintable：接口本来就靠派生实现，不需要「蓝图继承接口」
│   （虽然 UE 里确实有 Blueprintable 的接口，但 Lyra 这里没加）
└─ 对比 05 号 UCLASS(BlueprintType, Const, ...)、14 号 USTRUCT(BlueprintType)
```

### ④ 两个 `= 0` 纯虚函数（第 33 / 35 行）

```cpp
virtual float GetDistanceAttenuation(...) const = 0;
virtual float GetPhysicalMaterialAttenuation(...) const = 0;
```

```text
├─ = 0 表示「纯虚」：本类不给实现，派生类必须实现
├─ 后果：ILyraAbilitySourceInterface 不能 `new`（抽象类）
│   ILyraAbilitySourceInterface Obj;  ← 编译报错「无法实例化抽象类」
├─ ★ 这与 13 号 GameplayMessageProcessor 的 StartListening **不同**：
│   ├─ 13 号：virtual void StartListening();   ← 有空实现，派生类可重写可不重写
│   └─ 15 号：... = 0;                          ← 纯虚，派生类**必须**实现
├─ 为什么这里要强制：接口的语义就是「你必须能回答这两个问题」
└─ 两个方法都带 const（不修改自身状态）
```

### ⑤ 默认参数 `= nullptr`（第 33 / 35 行）

```cpp
virtual float GetDistanceAttenuation(float Distance,
    const FGameplayTagContainer* SourceTags = nullptr,
    const FGameplayTagContainer* TargetTags = nullptr) const = 0;
```

```text
├─ 两个标签形参都是指针 + 默认 nullptr
├─ 好处：调用方可以不传（很多场景不关心标签）
│   Source->GetDistanceAttenuation(1500.f);                    ← 合法
│   Source->GetDistanceAttenuation(1500.f, &SrcTags, &TgtTags); ← 也合法
├─ 为什么用指针而不是引用：
│   ├─ 引用不能「没有」，必须给个对象
│   ├─ 指针可以 nullptr，表示「这次不算标签」
│   └─ 与 UGameplayEffect 的 AggregatedSourceTags 传参习惯一致
└─ ★ 默认值只写在声明里，.cpp 实现处**不许重复写**
```

### ⑥ 三个前置声明（第 9~11 行）

```cpp
class UObject;
class UPhysicalMaterial;
struct FGameplayTagContainer;
```

```text
├─ 第 35 行用到 const UPhysicalMaterial* → 只需前置声明（指针）
├─ 第 33/35 行用到 const FGameplayTagContainer* → 只需前置声明（指针）
├─ ★ 注意 FGameplayTagContainer 用的是 struct 关键字（它是 USTRUCT）
├─ class UObject; 是冗余的（Interface.h 已经带进来 UObject），源项目原文保留
└─ 对比 14 号：那个一个前置声明都没有（靠间接包含），本文件规规矩矩写了三个
```

### ⑦ `.cpp` 只有一个构造函数（第 7~9 行）

```cpp
ULyraAbilitySourceInterface::ULyraAbilitySourceInterface(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{}
```

```text
├─ ★ 注意构造的是 **U 类**（ULyraAbilitySourceInterface），不是 I 类
│   I 类没有构造函数，它是纯虚抽象类
├─ 形参为什么是 FObjectInitializer：
│   ├─ UE 的对象构造标准写法，所有 UObject 派生类都支持
│   ├─ 提供 ObjectInitializer 可以传初始值、替换子对象
│   └─ 对比 04 号 ULyraGameData 是 ULyraGameData(); 无参 —— 两种都可以
├─ : Super(ObjectInitializer) 转发给 UInterface 的构造函数
└─ ★ 函数体是空的 {}
```

### ⑧ `Implements<>` 与 `Cast<>` 的区别（怎么用接口）

```cpp
// 判断：这个对象实现了接口吗（用 U 类）
if (Obj->Implements<ULyraAbilitySourceInterface>())

// 取接口指针：调方法（用 I 类）
const ILyraAbilitySourceInterface* Source = Cast<ILyraAbilitySourceInterface>(Obj);
if (Source)
{
    float Multiplier = Source->GetDistanceAttenuation(1500.f);
}
```

```text
├─ Implements<U...> 只回答「是/否」，不给你能调方法的指针
├─ Cast<I...> 返回接口指针，可以调纯虚函数
├─ ★ 常见错误：写成 Cast<ULyraAbilitySourceInterface>(Obj) → 返回 nullptr
│   因为 U 类是空壳，不是实体
└─ 本文件本身不调用，S10 的伤害计算（ULyraDamageExecution）会用
```

---

## 三、内部结构全景

```text
LyraAbilitySourceInterface.h（36 行代码 / 58 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "UObject/Interface.h"（6）★ UINTERFACE 宏在这里
├─ #include "LyraAbilitySourceInterface.generated.h"（8）★ 必须最后
├─ class UObject;（10）
├─ class UPhysicalMaterial;（11）
├─ struct FGameplayTagContainer;（12）★ 注意是 struct
├─ 块注释：Base interface for anything...（14）★ 已译中
├─ UINTERFACE()（15）
├─ class ULyraAbilitySourceInterface : public UInterface（16）
│  └─ GENERATED_UINTERFACE_BODY()（18）
├─ class ILyraAbilitySourceInterface（21）★ 不继承任何东西
│  ├─ GENERATED_IINTERFACE_BODY()（23）
│  ├─ 块注释（25~32，含 @param / @return）
│  ├─ GetDistanceAttenuation = 0（34）
│  └─ GetPhysicalMaterialAttenuation = 0（36）
└─ };（37）

LyraAbilitySourceInterface.cpp（10 行代码 / 14 行含注释）
├─ 版权注释（1）
├─ #include 自己（3）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（5）
└─ 构造函数（7~9）：ULyraAbilitySourceInterface(const FObjectInitializer&) : Super(...) {}
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `UInterface` | U 类的基类 | `UObject/Interface.h` | ✅ |
| `GENERATED_UINTERFACE_BODY` / `GENERATED_IINTERFACE_BODY` | 反射宏 | 同上 | ✅ |
| `FGameplayTagContainer` | 形参类型（指针） | 前置声明够 | ✅ |
| `UPhysicalMaterial` | 形参类型（指针） | 前置声明够 | ✅ |
| `FObjectInitializer` | 构造函数形参 | 引擎（Interface.h 间接带） | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**（没有任何地方需要 `TAG_` 标签定义）。
> ★ 这是 S06 里少见的「纯接口 + 零外部实现依赖」文件。

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp`：总 md + 复制文件 md + 2 个 json。
2. ⚠️ **一个接口两个类**是核心：`ULyraAbilitySourceInterface : public UInterface`（空壳）+ `ILyraAbilitySourceInterface`（本体）。前缀只差 U/I。
3. ⚠️ **两个宏不能写反**：U 类用 `GENERATED_UINTERFACE_BODY()`，I 类用 `GENERATED_IINTERFACE_BODY()`。**都不能用 `GENERATED_BODY()`**。
4. ⚠️ **`UINTERFACE()` 空括号**，不加任何说明符。
5. ⚠️ **两个 `= 0` 纯虚** —— I 类不能实例化。
6. ⚠️ **`struct FGameplayTagContainer;`** —— 是 `struct` 不是 `class`。
7. ⚠️ **默认参数 `= nullptr` 只写在 `.h`**，`.cpp` 实现处不重复。
8. ⚠️ **`.cpp` 构造的是 U 类**，形参 `const FObjectInitializer&`，`: Super(ObjectInitializer)`。
9. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 16 `AbilitySystem\LyraGameplayEffectContext.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：一张没人贴的资质证书
往后：
├─ S10 GAS：ULyraWeaponInstance 实现它（枪的远距离衰减曲线）
├─ S14 玩法：ALyraTrapActor 实现它（陷阱的近距离高伤害）
└─ 伤害计算链：
    武器/陷阱 ──实现──> ILyraAbilitySourceInterface
                              ↓
                  ULyraDamageExecution 读它算衰减
                              ↓
                        最终伤害数值
```

---

**下一步**：第 16 轮 `Source\LyraGame\AbilitySystem\LyraGameplayEffectContext.h`（约 100 行，`FGameplayEffectContext` 的完整子类，教 `GetScriptStruct` / `Duplicate` / `NetSerialize` 三个必重写函数）。