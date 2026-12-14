# 05 — `Character\LyraPawnData.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Character\LyraPawnData.h`（**52 行**）+ `.cpp`（**14 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Character\LyraPawnData.h` + `.cpp`
> **⚠️ S06 第 5 个文件**，第一个「Pawn 配置数据资产」。
> **⚠️ 本轮 `.h` 第 23 行有 `LYRAGAME_API` 模块导出宏，前面 4 个文件都没有，别漏。**

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是 **Pawn 的出厂规格表**——「这个 Pawn 用哪个类、给哪些能力、用哪套输入、用哪个相机」四件事全写在一张表里，换角色只要换一张表。

```text
如果没有它：
├─ 想换英雄 → 得改 C++ 里的 TSubclassOf 成员，重新编译
├─ 想给新 Pawn 加能力 → 又得改代码
└─ 美术/策划完全插不上手

有了它：
├─ 建一个 DA_PawnData_BP_Hero 资产，在编辑器里勾四个字段
└─ ALyraPawn 读这张表，自动拿到类 / 能力集 / 输入 / 相机
```

**四个字段各管一件事**：

| 字段 | 类型 | 交给谁用 |
|---|---|---|
| `PawnClass` | `TSubclassOf<APawn>` | Pawn 生成器（S11）决定 Spawn 什么 |
| `AbilitySets` | `TArray<TObjectPtr<ULyraAbilitySet>>` | ASC（S10）授予能力 |
| `TagRelationshipMapping` | `TObjectPtr<ULyraAbilityTagRelationshipMapping>` | GAS 标签阻塞关系（S10） |
| `InputConfig` | `TObjectPtr<ULyraInputConfig>` | InputComponent（S13）绑定输入 |
| `DefaultCameraMode` | `TSubclassOf<ULyraCameraMode>` | 相机组件（S14）切模式 |

---

## 二、三个设计要点

### ① `LYRAGAME_API`（第 23 行，本文件独有）

```cpp
class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset
```

```text
这是模块导出宏，定义在 LyraGame 模块的 API 宏里：
├─ 作用：把本类的符号导出到 DLL 外，别的模块（LyraEditor / 其他插件）能链接它
├─ 判断要不要写：会被模块外引用的 UCLASS 才写
└─ 前 4 个文件（LyraCollisionChannels / PhysicalMaterialWithTags /
   GameplayTagStack / LyraGameData）都没有它 —— 因为它们只在模块内用
```

### ② `TSubclassOf` 与 `TObjectPtr` 混用（第 35 / 39 / 43 / 47 / 51 行）

```text
TSubclassOf<APawn> PawnClass
└─ 存「类」，不是「对象」→ 用来 Spawn

TArray<TObjectPtr<ULyraAbilitySet>> AbilitySets
TObjectPtr<ULyraInputConfig> InputConfig
└─ 存「对象指针」→ UE5 用 TObjectPtr 替代裸 ULyraAbilitySet*
   好处：GC 能追踪、编辑器能显示引用关系

TSubclassOf<ULyraCameraMode> DefaultCameraMode
└─ 又是「类」→ 因为相机模式是运行时 new 出来的
```

### ③ `.cpp` 只置空 3 个成员，不是 5 个（第 10~12 行）

```text
构造函数里只写了：
	PawnClass = nullptr;
	InputConfig = nullptr;
	DefaultCameraMode = nullptr;

为什么没有 AbilitySets 和 TagRelationshipMapping：
├─ AbilitySets 是 TArray → 默认构造就是空数组，不用置空
├─ TagRelationshipMapping 是 TObjectPtr → 默认构造就是空指针
└─ 另外三个：TSubclassOf / TObjectPtr 虽然也默认为空，但 Lyra 习惯显式写出来

★ 原样照抄，不要「补全」成 5 行
```

---

## 三、内部结构全景

```text
LyraPawnData.h（52 行 / 带注释后 68 行）
├─ 版权注释（1）
├─ #pragma once（3）
├─ #include "Engine/DataAsset.h"（5）
├─ #include "LyraPawnData.generated.h"（7）★ 必须最后
├─ 前置声明 6 个（9~14）APawn / ULyraAbilitySet / ULyraAbilityTagRelationshipMapping
│                          / ULyraCameraMode / ULyraInputConfig / UObject
├─ 块注释（17~21）
├─ UCLASS(BlueprintType, Const, Meta=...)（22）
├─ class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset（23）★ 带 API 宏
│  ├─ GENERATED_BODY()（25）
│  ├─ 构造函数声明（29）★ 带 ObjectInitializer
│  ├─ PawnClass（33~35）
│  ├─ AbilitySets（37~39）
│  ├─ TagRelationshipMapping（41~43）
│  ├─ InputConfig（45~47）
│  └─ DefaultCameraMode（49~51）
└─ };（52）

LyraPawnData.cpp（14 行 / 带注释后 20 行）
├─ 版权注释（1）
├─ #include "LyraPawnData.h"（3）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（5）
├─ 构造函数（7~13）
│  ├─ : Super(ObjectInitializer)（8）
│  └─ 三个 = nullptr（10~12）
└─ 空行（14）
```

---

## 四、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `UPrimaryDataAsset` | 带主资产 ID 的数据资产基类 | `Engine\Classes\Engine\DataAsset.h:46` |
| `APawn` | 仅前置声明，`TSubclassOf` 模板参数 | `GameFramework\Pawn.h` |
| `ULyraAbilitySet` | 仅前置声明 | **S10 才教** |
| `ULyraAbilityTagRelationshipMapping` | 仅前置声明 | **S10 才教** |
| `ULyraInputConfig` | 仅前置声明 | **S13 才教** |
| `ULyraCameraMode` | 仅前置声明 | **S14 才教** |
| `TObjectPtr` | UE5 的对象指针封装 | `CoreUObject\Public\UObject\ObjectPtr.h` |

> ✅ **本轮可独立编译**：`.cpp` 只 include 自己的头，头里 5 个非 API 类型全是前置声明，一个都不需要真实定义。

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp` 两个文件：总 md + 复制文件 md + 2 个 json。
2. ⚠️ 第 23 行 `LYRAGAME_API` **不能漏**，这是前 4 个文件都没有的东西。
3. ⚠️ `.cpp` 构造函数只有 3 个 `= nullptr`，**不要补成 5 个**。
4. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 06 `System\LyraActorUtilities.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：一张没人读的规格表
往后：
├─ S11 ALyraPawn 持有 ULyraPawnData*，Spawn 时按 PawnClass 决定生成什么
├─ S10 ASC 按 AbilitySets 授予能力、按 TagRelationshipMapping 配标签关系
├─ S13 InputComponent 按 InputConfig 绑输入
└─ S14 相机组件按 DefaultCameraMode 切模式
```

---

**下一步**：第 6 个文件 `Source\LyraGame\System\LyraActorUtilities.h` + `.cpp`（Actor 工具函数集，零依赖）。