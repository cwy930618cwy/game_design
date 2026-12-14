# 是不是所有 .cpp 都要写 UE_INLINE_GENERATED_CPP_BY_NAME

> 疑问来源：看到 `PhysicalMaterialWithTags.cpp:6-8` 写了这行，问"所有参数写 UPROPERTY，cpp 都会生成 .gen.cpp 吗？都要这么写吗？其他文件咋写的？"
>
> **结论先行**：
> - **不是所有参数都该写 UPROPERTY**——只有需要被引擎看见的（编辑器/蓝图/存档/GC）才写。
> - **不是所有 .cpp 都要写这行**——只有**头文件里有 `UCLASS`/`USTRUCT`/`UINTERFACE`** 的类，对应的 `.cpp` 才写。
> - 判定标准不是"有没有 UPROPERTY"，而是"**这个头文件有没有被 UHT 处理**"（有没有反射宏）。

---

## 一、先纠正一个前提：不是所有参数都写 UPROPERTY

`UPROPERTY` 是给**引擎**看的标记，不是给 C++ 编译器看的。

| 参数类型 | 要不要 UPROPERTY |
|---|---|
| 需要编辑器里调、蓝图读、存档、GC 追踪的成员 | ✅ 写 |
| 纯 C++ 内部用的临时变量、缓存、私有状态 | ❌ 不写 |
| 函数内的局部变量 | ❌ 不能写（UPROPERTY 只能修饰成员） |
| 静态常量、纯工具数据 | ❌ 不写 |

**反例**（你文件第 38-41 行）：`Tags` 写 UPROPERTY 是因为注释说的用途——"游戏代码用它判断这是什么材质、可在编辑器编辑、蓝图只读"。如果只是 `CalcDamage()` 里一个临时 `float Temp`，绝不写 UPROPERTY。

---

## 二、UHT 按什么生成 .gen.cpp：看头文件有没有反射宏

### 2.1 判定标准

UHT 扫描头文件，只要看到这些标记，就为该文件生成 `.gen.cpp`：

| 触发 UHT 的宏 | 例子 |
|---|---|
| `UCLASS()` | `PhysicalMaterialWithTags.h:17` |
| `USTRUCT()` | 各种结构体 |
| `UINTERFACE()` | 接口类 |
| `UENUM()` | 蓝图枚举 |

**只要头文件有其中任意一个，UHT 就生成 `<头文件名>.gen.cpp`。**

⚠️ **不是"有 UPROPERTY 就生成"**。`UPROPERTY` 必须待在 `UCLASS` / `USTRUCT` 里面才有意义；一个纯 C++ 头文件里单独写 UPROPERTY 是无效的。

### 2.2 你的例子：有 UCLASS → 生成 → 要写这行

`PhysicalMaterialWithTags.h:17`：

```cpp
// 声明这是一个 UCLASS；让 UHT 为它生成反射代码
UCLASS()
class UPhysicalMaterialWithTags : public UPhysicalMaterial
```

→ UHT 生成 `PhysicalMaterialWithTags.gen.cpp`
→ 所以 `PhysicalMaterialWithTags.cpp:8` 写：

```cpp
#include UE_INLINE_GENERATED_CPP_BY_NAME(PhysicalMaterialWithTags)
```

---

## 三、其他文件怎么写的（真实对照）

我在 Lyra 源码里查了 `UE_INLINE_GENERATED_CPP_BY_NAME`，**198 个 .cpp 写了这行**。同时找到明确的反例（不写的）：

### 3.1 写的例子（头文件有 UCLASS）

| 文件 | 行号 | 头文件里的反射宏 |
|---|---|---|
| `Weapons\LyraWeaponStateComponent.cpp` | 15 | `UCLASS`（组件类） |
| `Weapons\LyraWeaponInstance.cpp` | 13 | `UCLASS`（武器实例） |
| `GameFeatures\GameFeatureAction_AddAbilities.cpp` | 15 | `UCLASS`（GameFeatureAction 子类） |
| `UI\LyraTaggedWidget.cpp` | 5 | `UCLASS`（UI 组件） |
| `Feedback\ContextEffects\LyraContextEffectsSubsystem.cpp` | 12 | `UCLASS`（子系统） |

**规律**：这些 `.cpp` 的名字 = 一个 UCLASS 类的名字，头文件里有 `UCLASS()` + `GENERATED_BODY()`。

### 3.2 不写的例子（头文件没有 UCLASS）

**例 1：`LyraLogChannels.cpp`（全文 41 行，没有这行 include）**

```cpp
// 版权声明
#include "LyraLogChannels.h"
#include "GameFramework/Actor.h"

DEFINE_LOG_CATEGORY(LogLyra);              // 定义日志频道
DEFINE_LOG_CATEGORY(LogLyraExperience);
...

FString GetClientServerContextString(UObject* ContextObject)
{
	// 纯工具函数，判断 Server/Client
}
```

头文件 `LyraLogChannels.h:1-15`：

```cpp
#pragma once
#include "Logging/LogMacros.h"
class UObject;
LYRAGAME_API DECLARE_LOG_CATEGORY_EXTERN(LogLyra, Log, All);
LYRAGAME_API FString GetClientServerContextString(UObject* ContextObject = nullptr);
```

**没有 `UCLASS`、没有 `USTRUCT`、没有 `GENERATED_BODY()`** → UHT 不处理 → 不生成 `.gen.cpp` → **不用写这行**。

**例 2：`LyraGameplayTags.cpp`（你前几轮问过的，也没有这行）**

```cpp
#include "LyraGameplayTags.h"
#include "Engine/EngineTypes.h"
#include "GameplayTagsManager.h"
#include "LyraLogChannels.h"

namespace LyraGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(...);   // 原生标签定义
	...
}
```

头文件 `LyraGameplayTags.h` 里是 `namespace` + `UE_DECLARE_GAMEPLAY_TAG_EXTERN`，**没有 UCLASS** → 不生成 `.gen.cpp` → 不写这行。

### 3.3 判定表（背这个就够）

| 头文件里有什么 | UHT 生成 .gen.cpp？ | 对应 .cpp 写这行？ |
|---|---|---|
| `UCLASS()` + `GENERATED_BODY()` | ✅ 生成 | ✅ **必须写** |
| `USTRUCT()` + `GENERATED_BODY()` | ✅ 生成 | ✅ 写 |
| `UINTERFACE()` / `UENUM()` | ✅ 生成 | ✅ 写 |
| 只有 `namespace` + 普通函数/变量声明 | ❌ 不生成 | ❌ 不写 |
| 只有 `DECLARE_LOG_CATEGORY_EXTERN` | ❌ 不生成 | ❌ 不写 |
| 只有 `UE_DECLARE_GAMEPLAY_TAG_EXTERN` | ❌ 不生成 | ❌ 不写 |
| 纯 C++ 类，无 U 开头宏 | ❌ 不生成 | ❌ 不写 |

---

## 四、一个更简单的判断方法

打开你的 `.h` 文件，搜 `GENERATED_BODY()`：

| 搜到 | 操作 |
|---|---|
| ✅ 有 `GENERATED_BODY()` | `.cpp` 里写 `#include UE_INLINE_GENERATED_CPP_BY_NAME(你的文件名)` |
| ❌ 没有 | 不用写 |

因为 `GENERATED_BODY()` 只能出现在被 UHT 处理的类里（`UCLASS`/`USTRUCT`），它和 `.gen.cpp` 一一对应。

---

## 五、为什么 Lyra 里 198 个文件都写、只有少数不写

因为 Lyra 绝大部分类都是 UObject 派生类（`UCLASS`）：Actor、Component、Subsystem、Widget、GameFeatureAction、Ability……这些必须被引擎反射系统管理，所以都要 `.gen.cpp`。

不写的少数是**纯 C++ 工具文件**：

- `LyraLogChannels.cpp` —— 日志频道定义
- `LyraGameplayTags.cpp` —— 原生标签定义
- 各种纯算法/辅助函数文件

---

## 六、Lvra 模块开始写新文件时怎么做

| 场景 | 步骤 |
|---|---|
| 新建一个 UCLASS 类 | ① `.h` 里写 `UCLASS()` + `GENERATED_BODY()` + `.generated.h`<br>② `.cpp` 里写 `#include UE_INLINE_GENERATED_CPP_BY_NAME(类名)` |
| 新建一个纯工具类 | `.h` 里不要写 U 宏；`.cpp` 里不要写这行 include |
| 给已有 UCLASS 加成员 | 需要反射能力的成员写 `UPROPERTY(...)`；纯内部用的不用写；**不需要改动那行 include**（它照常把 `.gen.cpp` 接进来，UHT 会重新生成） |

⚠️ **加 UPROPERTY 不会让 include 变多，改的是 UHT 生成的内容**——UHT 下次编译重新生成 `.gen.cpp`，那行 include 指向的还是同一个文件名。

---

## 七、几个要记住的点

1. **不是所有参数都写 UPROPERTY**：只给需要引擎看见的成员写。
2. **判定写不写 include 的标准是"头文件有没有 UCLASS/USTRUCT/UINTERFACE/UENUM"**，不是"有没有 UPROPERTY"。
3. **最简单判断**：`.h` 里有 `GENERATED_BODY()` → `.cpp` 写这行；没有 → 不写。
4. **Lyra 198 个 .cpp 写了**，因为它们几乎都是 UObject 类；`LyraLogChannels.cpp`、`LyraGameplayTags.cpp` 没写，因为是纯工具文件。
5. **加 UPROPERTY 不用改 include**：文件名不变，UHT 重新生成内容而已。
6. **纯 C++ 类不写 U 宏**：不需要反射就不写，省掉 .gen.cpp 这一套。

---

## 依据清单

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Weapons\LyraWeaponStateComponent.cpp:15` 等 198 处 —— 写了的例子
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\LyraLogChannels.cpp:1-41`、`.h:1-15` —— 不写的例子（无 UCLASS）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp:1-12`、`.h:1-12` —— 不写的例子（namespace + 标签）

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\自用练习用\LyraGame\Physics\PhysicalMaterialWithTags.h:17,20,27,38-41`（UCLASS + GENERATED_BODY + UPROPERTY）
- 同目录 `PhysicalMaterialWithTags.cpp:8`（写了 include）

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\CoreUObject\Public\UObject\ObjectMacros.h:708-715` —— UPROPERTY/UCLASS 宏为空（给 UHT 看的）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Programs\UnrealBuildTool\Configuration\UEBuildModuleCPP.cs:495-533` —— UHT 生成文件处理逻辑
