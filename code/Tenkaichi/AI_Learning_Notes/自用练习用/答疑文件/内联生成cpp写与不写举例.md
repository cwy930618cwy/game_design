# UE_INLINE_GENERATED_CPP_BY_NAME：写与不写的区别（举例）

> 上一份讲了宏原理，你说"还是看不懂"。这份**只举一个具体例子**：同一个类，**写这行**和**不写这行**，代码分别什么样、结果分别是什么。
>
> 例子用你工程里**真实存在**的生成文件：
> `Plugins\ModularGameplayActors\Intermediate\...\UHT\ModularPawn.gen.cpp`（100 行，UHT 生成的真实代码）

---

## 一、先看清问题：你写的类"缺了一半"

看你的头文件（`PhysicalMaterialWithTags.h:27-41`）：

```cpp
// 声明这是一个 UCLASS；让 UHT 为它生成反射代码
UCLASS()
class UPhysicalMaterialWithTags : public UPhysicalMaterial
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=PhysicalProperties)
	FGameplayTagContainer Tags;
};
```

`GENERATED_BODY()` 展开后（`ObjectMacros.h:1766-1781`）里有这么一句：

```cpp
// 私有的静态函数：声明了，但没实现
TRequiredAPI static UClass* GetPrivateStaticClass();

// 公用的 StaticClass() 直接调它
inline static UClass* StaticClass()
{
	return GetPrivateStaticClass();   // ← 这里要用到上面的实现
}
```

**问题来了**：`GetPrivateStaticClass()` 只有声明，**没有函数体**。谁来实现它？—— UHT 生成的 `.gen.cpp`。

---

## 二、不写这行：函数体没人实现 → 链接报错

### 不写时的 `.cpp` 长这样

```cpp
// 只有你自己的构造函数实现
#include "PhysicalMaterialWithTags.h"

UPhysicalMaterialWithTags::UPhysicalMaterialWithTags(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}
```

### 编译时发生什么

**编译（Compile）能过**：编译器看到 `GetPrivateStaticClass()` 的声明，认为"这函数在别的 .cpp 里"，不报错。

**链接（Link）会炸**：链接器找遍所有目标文件都没找到 `GetPrivateStaticClass()` 的实现，报：

```
error LNK2019: unresolved external symbol
  "private: static class UClass * __cdecl UPhysicalMaterialWithTags::GetPrivateStaticClass(void)"
referenced in function "public: static class UClass * __cdecl UPhysicalMaterialWithTags::StaticClass(void)"
```

**翻译**：`StaticClass()` 里调了 `GetPrivateStaticClass()`，但找不到它的实现。

### 用真实生成文件看"缺的是什么"

打开你工程里真实存在的 `ModularPawn.gen.cpp:23-27`，就能看到 UHT 替你写的实现：

```cpp
// UHT 生成的：GetPrivateStaticClass 的实现就靠这个宏展开
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(AModularPawn);
UClass* Z_Construct_UClass_AModularPawn_NoRegister()
{
	return AModularPawn::StaticClass();
}
```

`IMPLEMENT_CLASS_NO_AUTO_REGISTRATION` 宏（`ObjectMacros.h:2068-2095`）展开后就是：

```cpp
FClassRegistrationInfo Z_Registration_Info_UClass_AModularPawn;
UClass* AModularPawn::GetPrivateStaticClass()    // ★ 这就是缺的函数体！
{
	...
}
```

**不写那行 include = 这段代码没进编译器 = `GetPrivateStaticClass()` 永远没有实现 = LNK2019。**

### 除了链接错，还会怎样

就算用别的办法绕过链接错误，不写这行还意味着：

| 缺的功能 | 真实代码位置（`ModularPawn.gen.cpp`） | 后果 |
|---|---|---|
| 类的反射信息 | `:56-70` 的 `ClassParams`（元数据、类名、父类） | 编辑器看不到这个类 |
| `Z_Construct_UClass_XXX()` | `:71-78` | 无法构造 `UClass` |
| 属性反射 | `FClassParams` 里的属性数组 | `UPROPERTY` 不生效 |
| 类注册 | `:88-99` 的 `FRegisterCompiledInInfo` | 引擎启动时不知道有这个类 |
| 构造/析构 | `:83-85` | 某些类会缺构造实现 |

---

## 三、写这行：把生成的实现"接进来"

### 写之后的 `.cpp`（你的真实文件 `:1-15`）

```cpp
#include "PhysicalMaterialWithTags.h"

// 展开成 #include "PhysicalMaterialWithTags.gen.cpp"
// 把 UHT 生成的反射实现代码接进当前 .cpp
#include UE_INLINE_GENERATED_CPP_BY_NAME(PhysicalMaterialWithTags)

UPhysicalMaterialWithTags::UPhysicalMaterialWithTags(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}
```

### 编译时发生什么

预处理器把这行替换成一个真正的 include，于是编译器实际看到的 `.cpp` 相当于：

```cpp
#include "PhysicalMaterialWithTags.h"           // ① 你的声明（含 GENERATED_BODY 的声明）

// ② ↓ 下面这段是 UHT 生成的，被 include 进来（真实写法参照 ModularPawn.gen.cpp）
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UPhysicalMaterialWithTags);   // GetPrivateStaticClass 的实现
UClass* Z_Construct_UClass_UPhysicalMaterialWithTags_NoRegister()
{
	return UPhysicalMaterialWithTags::StaticClass();
}
UClass* Z_Construct_UClass_UPhysicalMaterialWithTags() { ... }     // 构造 UClass
static FRegisterCompiledInInfo Z_CompiledInDefer...(...);          // 注册到引擎
// ③ ↑ 生成代码结束

UPhysicalMaterialWithTags::UPhysicalMaterialWithTags(...) : Super(...) {}  // ④ 你自己的实现
```

**现在** `GetPrivateStaticClass()` 有实现了 → 链接通过 → 引擎启动时注册这个类 → 编辑器里能看到 `UPhysicalMaterialWithTags`、能看到 `Tags` 属性。

---

## 四、写 vs 不写 对照表

| 对比项 | 不写这行 | 写这行 |
|---|---|---|
| `.cpp` 内容 | 只有你自己的函数实现 | 多一行 include |
| 预处理后的代码 | 只有你的声明和实现 | **多出 UHT 生成的 100 行反射实现** |
| `GetPrivateStaticClass()` | 只有声明，无实现 | 有实现（`ImpLEMENT_CLASS_NO_AUTO_REGISTRATION` 展开） |
| 编译 | ✅ 过 | ✅ 过 |
| 链接 | ❌ **LNK2019 unresolved external** | ✅ 过 |
| `UClass::StaticClass()` | 链接失败 | 可用 |
| 编辑器里能看到类 | 不能 | 能 |
| `UPROPERTY Tags` | 不生效 | 生效，可在编辑器编辑 |
| 蓝图里能用 | 不能 | 能 |

---

## 五、用一个比喻

把你的类想成**一台机器**：

| 部分 | 谁写的 |
|---|---|
| 设计图纸（`.h` 里的 `UCLASS` / `UPROPERTY` / `GENERATED_BODY`） | **你** |
| 机器的核心零件（反射实现 `GetPrivateStaticClass` 等） | **UHT 自动生成** |
| 把零件装进机器的动作 | **`#include UE_INLINE_GENERATED_CPP_BY_NAME(...)` 这一行** |

- **不写这行** = 图纸画好了、零件也造好了（在 `.gen.cpp` 里），但**没装进去** → 机器缺核心零件，跑不起来（链接错）。
- **写这行** = 把零件装进去 → 机器完整，能跑。

---

## 六、真实证据清单（你可以自己打开看）

| 文件 | 看什么 |
|---|---|
| `Plugins\ModularGameplayActors\Intermediate\Build\Win64\UnrealEditor\Inc\ModularGameplayActors\UHT\ModularPawn.gen.cpp:19-99` | UHT 真实生成的代码：类实现、反射注册、构造析构 |
| `Engine\Source\Runtime\CoreUObject\Public\UObject\ObjectMacros.h:1766-1781` | `GENERATED_BODY` 里 `GetPrivateStaticClass()` 的声明 + `StaticClass()` 调它 |
| `ObjectMacros.h:2068-2095` | `IMPLEMENT_CLASS_NO_AUTO_REGISTRATION` —— 生成 `GetPrivateStaticClass()` 实现的宏 |
| `ObjectMacros.h:719-721` | `UE_INLINE_GENERATED_CPP_BY_NAME` 的定义 |
| 你的 `PhysicalMaterialWithTags.h:27-41` | `UCLASS` / `GENERATED_BODY` / `UPROPERTY` 声明 |
| 你的 `PhysicalMaterialWithTags.cpp:8` | 写这行的位置 |

---

## 七、几个要记住的点

1. **不写**：`GetPrivateStaticClass()` 只有声明没有实现 → **链接报 LNK2019**。
2. **写了**：UHT 生成的 `.gen.cpp` 被 include 进来，提供所有反射实现 → 链接通过、类能用。
3. **编译能过、链接才炸**：因为编译器只看声明，链接器才找实现。
4. **UHT 生成的东西**：`GetPrivateStaticClass()` 实现、类元数据、属性反射、注册代码（`ModularPawn.gen.cpp:19-99` 是真实样本）。
5. **一行 include = 把所有生成代码接进编译**：这就是 `UE_INLINE_GENERATED_CPP_BY_NAME` 的全部作用。
