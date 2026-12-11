# 02 — `Physics\PhysicalMaterialWithTags.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Physics\PhysicalMaterialWithTags.h`（**28 行**）与 `.cpp`（**11 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Physics\PhysicalMaterialWithTags.h` + `.cpp`
> **⚠️ S06 第 2 个文件**，本阶段第一个 UCLASS。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是给物理材质**贴标签**的扩展——原生 `UPhysicalMaterial` 只有摩擦、弹性这些物理参数，Lyra 加了一个「标签容器」，让**游戏逻辑**也能读物理材质。

```text
原生 UPhysicalMaterial
├─ Friction        摩擦系数
├─ Restitution     弹性
└─ SurfaceType     表面类型（枚举，不能扩展）

UPhysicalMaterialWithTags（Lyra 的扩展）
├─ Friction            继承
├─ Restitution         继承
├─ SurfaceType         继承
└─ Tags : FGameplayTagContainer   ★ 新增：任意多个标签
```

**为什么需要它**：

```text
场景：子弹打在「金属板」上要火花，打在「肉体」上要血雾。
├─ 原生做法：写死 SurfaceType 枚举 + switch case → 加新材质就要改代码
└─ Lyra 做法：给材质配标签 Physical.Material.Metal / Physical.Material.Flesh
             GameplayCue 用标签匹配 → 加新材质只改配置，不改代码
```

这就是「数据驱动」的具体落点。

---

## 二、内部结构全景

```text
PhysicalMaterialWithTags.h（28 行）
├─ 版权注释（1）
├─ #pragma once（3）
├─ #include "GameplayTagContainer.h"（5）
├─ #include "PhysicalMaterials/PhysicalMaterial.h"（6）
├─ #include "PhysicalMaterialWithTags.generated.h"（8）★ UHT 生成
├─ class UObject;（10）前置声明
├─ 块注释（12-16）★ 注意：注释写的是 ULyraWeaponInstance，疑似复制残留
├─ UCLASS()（17）
└─ class UPhysicalMaterialWithTags : public UPhysicalMaterial（18-28）
   ├─ GENERATED_BODY()（20）
   ├─ 构造函数声明（23）
   └─ UPROPERTY FGameplayTagContainer Tags（26-27）

PhysicalMaterialWithTags.cpp（11 行）
├─ 版权注释（1）
├─ #include "PhysicalMaterialWithTags.h"（3）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（5）
└─ 构造函数实现（7-10）空实现
```

---

## 三、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `FGameplayTagContainer` | 标签容器 | `Engine\Source\Runtime\GameplayTags\Classes\GameplayTagContainer.h:259` |
| `UPhysicalMaterial` | 物理材质基类 | `Engine\Source\Runtime\PhysicsCore\Public\PhysicalMaterials\PhysicalMaterial.h:103` |
| `FObjectInitializer` | UObject 构造参数结构 | `Engine\Source\Runtime\CoreUObject\Public\UObject\UObjectGlobals.h:1256`（`Get()` 在 1510） |
| `UCLASS()` / `GENERATED_BODY()` / `UPROPERTY()` | UHT 反射宏 | `ObjectMacros.h` |
| `UE_INLINE_GENERATED_CPP_BY_NAME` | 内联生成代码 | UE5 新特性，替代旧的 `.gen.cpp` 引用 |

**★ 三个 include 的顺序有讲究**：

```text
#include "GameplayTagContainer.h"          ← 自己的普通依赖，放前面
#include "PhysicalMaterials/PhysicalMaterial.h"  ← 基类，也要在前
#include "PhysicalMaterialWithTags.generated.h"  ← ★ 必须是最后一个 include

原因：.generated.h 里会用前面所有类型，且 UE 有 static_assert 检查它必须是最后一个
```

---

## 四、两处必须原样照抄的「怪东西」

### ① 块注释写的是别的类名（第 12~16 行）

```cpp
/**
 * ULyraWeaponInstance          ← 这是武器实例的类名
 *
 * A piece of equipment representing a weapon spawned and applied to a pawn
 */
UCLASS()
class UPhysicalMaterialWithTags : public UPhysicalMaterial   ← 这才是真正的类
```

```text
这是 Lyra 源码里的复制粘贴残留（doxygen 注释从别处抄来没改）。
★ 铁律：源项目细节原样保留，不许「顺手修正」
→ 译文也照原样写「ULyraWeaponInstance」，并加一句说明这是源项目残留
```

### ② 构造函数默认参数写在声明处（第 23 行）

```cpp
UPhysicalMaterialWithTags(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
                                                                   └────── 默认值只在这里写 ──────┘

.cpp 第 7 行：
UPhysicalMaterialWithTags::UPhysicalMaterialWithTags(const FObjectInitializer& ObjectInitializer)
                                                                   └─ 不能再写 = FObjectInitializer::Get() ─┘

★ 这是 UE 的标准写法：让 UObject 能被 new 时自动拿到 initializer
```

---

## 五、`UE_INLINE_GENERATED_CPP_BY_NAME` 是什么

```text
UE5 之前：
#include "PhysicalMaterialWithTags.generated.h"   ← 头文件里
+ 在 .cpp 里 UHT 会生成 .gen.cpp，需要额外编译单元

UE5 之后（本文件用的）：
.cpp 里写
#include UE_INLINE_GENERATED_CPP_BY_NAME(PhysicalMaterialWithTags)

作用：把 UHT 生成的反射代码「内联」进本编译单元，
      减少一个 .cpp 文件，编译更快、增量编译更准

★ 参数必须与头文件名完全一致（不含 .h）
```

---

## 六、怎么教（推进节奏）

1. 本轮教**两个文件**（.h + .cpp 成对）：**总 md + 复制文件 md + 参数列表 json**。
2. 先在 `Physics\` 目录下建 `PhysicalMaterialWithTags.h`，再建 `.cpp`。
3. 本段新元素（`UCLASS` / `GENERATED_BODY` / `UPROPERTY` / `UE_INLINE_GENERATED_CPP_BY_NAME` / `.generated.h`）已就地列在复制文件 md 里。
4. ⚠️ `.generated.h` 这个文件**你现在写不出来**——它由 UHT 在编译时生成，`#include` 行先照着写，编译后才会真实存在。
5. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 03。

---

## 七、为什么这个文件是「纯数据」

```text
它没有任何逻辑：
├─ 构造函数体是空的
├─ 只有一个字段 Tags
└─ 不调用任何引擎函数

作用纯粹是「让资产能存标签」：
├─ 在编辑器里创建一个 PhysicalMaterialWithTags 资产
├─ 给它配上 Physical.Material.Metal 之类的标签
└─ 武器命中时读这个标签，交给 GameplayCue 决定播什么效果

这正是「先纯数据后逻辑」排序原则的体现（路线总纲第二节第 2 条）。
```

---

**下一步**：第 3 个文件 `Source\LyraGame\System\GameplayTagStack.h` + `.cpp`（标签计数器，S07 组件初始化系统的基础）。