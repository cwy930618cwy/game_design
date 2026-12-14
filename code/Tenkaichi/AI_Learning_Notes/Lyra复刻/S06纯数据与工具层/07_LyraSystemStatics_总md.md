# 07 — `System\LyraSystemStatics.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraSystemStatics.h`（**49 行**）+ `.cpp`（**112 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraSystemStatics.h` + `.cpp`
> **⚠️ S06 第 7 个文件**，第二个蓝图函数库，但比 06 号复杂得多：6 个静态函数 + 4 个 `meta` 高级用法。
> **⚠️ 本轮 `.cpp` 会编译不过**：第 10 行 include 的 `LyraUserFacingExperienceDefinition.h` 要到 **S08** 才建。这是路线刻意的顺序，照写不影响进度。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是 **Lyra 给蓝图开的后门工具台**——六件「用 C++ 才好办、蓝图写起来很痛苦」的事，全打包成节点。

```text
如果没有它，蓝图里想做这些事：
├─ 按 PrimaryAssetId 取资产路径
│   → 得自己 Cast 到 UAssetManager、判空、查 TypeInfo、拼路径 …… 20 个节点
├─ 重开下一局
│   → ServerTravel 一串 URL 拼接，蓝图根本写不了
├─ 给 Actor 上所有材质统一改颜色
│   → 遍历组件、Cast 成 Mesh、遍历材质槽 …… 一堆循环节点
├─ 找 Actor 上所有某种组件
│   → GetComponentsByClass + 类型转换
└─ 把「对人友好」的体验名转成资产 ID
    → 得知道内部命名规则

有了它：六个节点，一行调用
```

**六个函数各管一件事**：

| 函数 | 用途 | 谁会用 |
|---|---|---|
| `GetTypedSoftObjectReferenceFromPrimaryAssetId` | 资产 ID → 软引用路径（**不需要加载资产**） | 关卡加载、UI 预览缩略图 |
| `GetPrimaryAssetIdFromUserFacingExperienceName` | 字符串体验名 → 资产 ID | 主菜单「选地图」 |
| `PlayNextGame` | 无参直接重开一局（ServerTravel） | 结算界面「再来一局」 |
| `SetScalarParameterValueOnAllMeshComponents` | 给整只 Actor 的所有材质改一个标量 | 受击闪白、隐身透明度 |
| `SetVectorParameterValueOnAllMeshComponents` | 改一个 Vector 参数 | 队伍颜色染色 |
| `SetColorParameterValueOnAllMeshComponents` | 改一个颜色参数 | 同上，但用 `FLinearColor` |
| `FindComponentsByClass` | 找 Actor 上某类组件 | 通用查询 |

---

## 二、五个设计要点

### ① `UObject/SoftObjectPtr.h`（第 9 行，本文件独有）

```cpp
#include "UObject/SoftObjectPtr.h"
```

```text
为什么第 06 号文件没 include 它、而这里要：
├─ 06 号 LyraActorUtilities 只返回枚举，不碰软引用
└─ 本文件第 26 行返回 TSoftObjectPtr<UObject>
   → 这是「按值返回」，编译器要知道 sizeof(TSoftObjectPtr)，所以必须完整定义

★ 关键区别：
   ├─ TSoftObjectPtr<T>* / &  → 前置声明够
   └─ 按值返回 / 按值成员     → 必须 include
```

### ② `template <typename T> class TSubclassOf;`（第 15 行）

```cpp
template <typename T> class TSubclassOf;
```

```text
这是「模板类的前置声明」，写法与普通类不同：
├─ 普通类：class AActor;
└─ 模板类：template <typename T> class TSubclassOf;

为什么需要它：
├─ 第 43/70 行有 TSubclassOf<UObject>、TSubclassOf<UActorComponent> 形参
├─ 形参是「按值传递」，但只需要 TSubclassOf 的声明（编译器知道有个模板类）
└─ 而 Templates/SubclassOf.h 会拖进一大堆东西，前置声明能让 .h 更轻

★ 但注意：第 9 行还是 include 了 SoftObjectPtr.h
   因为 TSoftObjectPtr 是「按值返回」，比按值形参要求更严
```

### ③ `meta=(DeterminesOutputType=ExpectedAssetType)`（第 42 行）

```cpp
UFUNCTION(BlueprintPure, Category = "AssetManager", meta=(DeterminesOutputType=ExpectedAssetType))
static TSoftObjectPtr<UObject> GetTypedSoftObjectReferenceFromPrimaryAssetId(FPrimaryAssetId PrimaryAssetId, TSubclassOf<UObject> ExpectedAssetType);
```

```text
┌─ 作用：让返回的 TSoftObjectPtr<UObject> 在蓝图里**自动变成** TSoftObjectPtr<ExpectedAssetType>
├─ 效果：
│   ├─ 传入 TSubclassOf<ULyraPawnData> → 返回引脚显示 TSoftObjectPtr<ULyraPawnData>
│   └─ 传入 TSubclassOf<UTexture2D>   → 返回引脚显示 TSoftObjectPtr<UTexture2D>
├─ 为什么需要：
│   C++ 返回类型写死是 TSoftObjectPtr<UObject>，蓝图若拿到裸 UObject 还得手动 Cast；
│   DeterminesOutputType 让 UHT 在蓝图侧生成泛型节点
└─ 约束：字符串必须是某个形参名（这里是 ExpectedAssetType）
```

### ④ `meta=(DefaultToSelf="TargetActor")`（第 55/59/63/69 行）

```cpp
UFUNCTION(BlueprintCallable, Category = "Rendering|Material", meta=(DefaultToSelf="TargetActor"))
static void SetScalarParameterValueOnAllMeshComponents(AActor* TargetActor, ...);
```

```text
┌─ 作用：蓝图里默认把这个引脚连到「当前蓝图的 Self」
├─ 效果：
│   ├─ 节点上的 TargetActor 引脚默认已连好，用户不用手动拖
│   └─ 但引脚仍在，可以改成别的 Actor
├─ 与 WorldContext 的区别：
│   ├─ WorldContext      → 引脚**隐藏**，只能用当前 World
│   └─ DefaultToSelf     → 引脚**显示**，只是默认连好
└─ 约束：字符串必须是某个形参名（这里是 TargetActor）
```

### ⑤ `.cpp` 会编译不过的两处（第 18 行 + 第 67 行）

```cpp
#include "GameModes/LyraUserFacingExperienceDefinition.h"   // 第 18 行，S08 才建
...
const FPrimaryAssetType Type(ULyraUserFacingExperienceDefinition::StaticClass()->GetFName());   // 第 67 行
```

```text
为什么刻意留着：
├─ 这份文件属于「资产与实例层」，而 ULyraUserFacingExperienceDefinition 属于 S08 Experience 系统
└─ 路线选择：S06 一次讲完 LyraSystemStatics（6 个函数一个文件），不为了编译通过而拆成两半

后果：
├─ 现在（S06）编译时报「找不到 LyraUserFacingExperienceDefinition.h」
└─ S08 建完那个文件后，这一行自动就好

★ 不影响后面进度：只要不是全工程 Build，单文件编译错误可以留着
```

---

## 三、内部结构全景

```text
LyraSystemStatics.h（49 行代码 / 71 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "Kismet/BlueprintFunctionLibrary.h"（7）
├─ #include "UObject/SoftObjectPtr.h"（9）★ 按值返回，必须 include
├─ #include "LyraSystemStatics.generated.h"（12）★ 必须最后
├─ 模板类前置声明（15）TSubclassOf
├─ 普通类前置声明（18 / 20 / 22 / 24）AActor / UActorComponent / UObject / FFrame
├─ UCLASS()（27）
├─ class ULyraSystemStatics : public UBlueprintFunctionLibrary（29）
│  ├─ GENERATED_BODY()（32）
│  ├─ public:（34）
│  ├─ 块注释（36~38）
│  ├─ UFUNCTION BlueprintPure + DeterminesOutputType（42~43）
│  ├─ UFUNCTION BlueprintCallable（46~47）
│  ├─ UFUNCTION + BlueprintAuthorityOnly + WorldContext（50~51）
│  ├─ UFUNCTION DefaultToSelf（55~56）SetScalar
│  ├─ UFUNCTION DefaultToSelf（59~60）SetVector
│  ├─ UFUNCTION DefaultToSelf（63~64）SetColor
│  └─ UFUNCTION DefaultToSelf + ComponentClass + DeterminesOutputType（69~70）
└─ };（71）

LyraSystemStatics.cpp（112 行代码 / 166 行含注释）
├─ 版权注释（1）
├─ #include "LyraSystemStatics.h"（4）
├─ #include Engine/AssetManagerTypes.h（6）
├─ #include Engine/Engine.h（8）
├─ #include Engine/World.h（10）
├─ #include Engine/AssetManager.h（12）
├─ #include LyraLogChannels.h（14）★ S00 已建
├─ #include Components/MeshComponent.h（16）
├─ #include GameModes/LyraUserFacingExperienceDefinition.h（18）★ S08 才建
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（21）
├─ 函数 1 GetTypedSoftObjectReferenceFromPrimaryAssetId（24~61）
│  ├─ UAssetManager::GetIfInitialized（27）
│  ├─ GetPrimaryAssetTypeInfo + bHasBlueprintClasses 检查（32）
│  ├─ IsChildOf 类型校验（38）
│  ├─ 类型信息没加载时的 UE_LOG 警告（48~52）
│  └─ GetPrimaryAssetPath 包装成 TSoftObjectPtr（56）
├─ 函数 2 GetPrimaryAssetIdFromUserFacingExperienceName（64~70）
├─ 函数 3 PlayNextGame（73~113）
│  ├─ GetWorldFromContextObject（76）
│  ├─ GetWorldContextFromWorldChecked（85）
│  ├─ #if WITH_EDITOR 剥离 PIE 前缀（90~95）
│  ├─ 加 SeamlessTravel 选项（99）
│  ├─ 去掉 host/port（105）
│  └─ ServerTravel（112）
├─ 函数 4 SetScalarParameterValueOnAllMeshComponents（116~128）
├─ 函数 5 SetVectorParameterValueOnAllMeshComponents（131~143）
├─ 函数 6 SetColorParameterValueOnAllMeshComponents（146~150）★ 转调函数 5
└─ 函数 7 FindComponentsByClass（153~166）
```

> 📌 `.h` 共 **7 个 `UFUNCTION`**（第 42/46/50/55/59/63/69 行），与 `.cpp` 的 7 个函数实现一一对应。

---

## 四、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `UBlueprintFunctionLibrary` | 蓝图函数库基类 | `Engine\Classes\Kismet\BlueprintFunctionLibrary.h` |
| `TSoftObjectPtr` | 类软引用（按值返回，必须 include） | `CoreUObject\Public\UObject\SoftObjectPtr.h:762` |
| `TSubclassOf` | 类硬引用（仅前置声明） | `CoreUObject\Public\Templates\SubclassOf.h` |
| `FPrimaryAssetId` | 主资产 ID | `Engine\Classes\Engine\AssetManagerTypes.h` |
| `UAssetManager` | 资产管理器 | `Engine\Classes\Engine\AssetManager.h` |
| `UMeshComponent` | 网格组件基类 | `Engine\Classes\Components\MeshComponent.h` |
| `GEngine` / `FWorldContext` / `FURL` | 引擎单例与世界上下文 | `Engine\Classes\Engine\Engine.h` |
| `UWorld::ServerTravel` | 服务器跳图 | `Engine\Classes\Engine\World.h` |
| `LogLyra` | Lyra 日志频道 | **S00 已建** ✅ |
| `ULyraUserFacingExperienceDefinition` | 用户可见体验定义 | **S08 才建** ⬜ |

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp` 两个文件：总 md + 复制文件 md + 2 个 json。
2. ⚠️ **`.h` 第 15 行是「模板类前置声明」** `template <typename T> class TSubclassOf;`，写法与普通类不同，别写成 `class TSubclassOf;`。
3. ⚠️ **`.h` 第 9 行必须 include `SoftObjectPtr.h`** —— 因为 `TSoftObjectPtr` 是按值返回，不能只前置声明。
4. ⚠️ **`.cpp` 第 18 行 include 的 `LyraUserFacingExperienceDefinition.h` 现在不存在**，照写，本轮编译不过属预期。
5. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 08 `System\LyraDevelopmentStatics.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：七个还没人调的蓝图节点
往后：
├─ S07 之后，蓝图层加载 Experience、切关卡都靠 PlayNextGame
├─ S08 建完 LyraUserFacingExperienceDefinition 后，本文件自动编过
├─ S17 表现层用 SetColorParameterValueOnAllMeshComponents 做队伍染色
└─ S18 UI 用 GetTypedSoftObjectReferenceFromPrimaryAssetId 做缩略图预览
```

---

**下一步**：第 8 个文件 `Source\LyraGame\System\LyraDevelopmentStatics.h` + `.cpp`（53 + 200 行，开发调试工具 + 模板方法 + AssetRegistry）。