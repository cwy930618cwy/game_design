# 26 — `Cosmetics\LyraCosmeticAnimationTypes.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Cosmetics\LyraCosmeticAnimationTypes.h`（**82 行**）+ `.cpp`（**35 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Cosmetics\LyraCosmeticAnimationTypes.h` + `.cpp`
> **⚠️ S06 第 26 个文件**，组⑥ 第 5 轮（目录已存在，第 25 轮已建 `Cosmetics\`）。
> **⚠️ 组⑥ 里结构最对称的一份**：四个 USTRUCT 两两成对（「规则条目」+「规则集合」），一套管动画层、一套管体型网格体。
> **⚠️ `.h` 第 49 / 90 行各是一个 **两个 Tab` 的空行**（`'\t\t'`）—— 源项目原文，别写成纯空行。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：给角色换外观时，用两张「**规则表**」决定用哪套动画层、用哪个体型网格体。

```text
玩家穿了件新装备 → 身上多了「Cosmetic 标签」（如 Cosmetic.Helm）
系统要回答两个问题：

├─ ① 用哪套动画层（AnimInstance 子类）？   → FLyraAnimLayerSelectionSet
└─ ② 用哪个骨骼网格体（SkeletalMesh）？    → FLyraAnimBodyStyleSelectionSet

两套都是「规则表」模式：
┌─ 规则条目（Entry）：条件是什么 + 满足后用啥
│   ├─ Anim 版：Layer（TSubclassOf<UAnimInstance>） + RequiredTags
│   └─ Body 版：Mesh（TObjectPtr<USkeletalMesh>）  + RequiredTags
├─ 规则集合（Set）：一串条目 + 一个兜底默认值
│   ├─ Anim 版：LayerRules（TArray<Entries>）+ DefaultLayer
│   └─ Body 版：MeshRules（TArray<Entries>）  + DefaultMesh + ForcedPhysicsAsset
└─ 选择函数：遍历规则，找第一条「全匹配」的返回；都不匹配返回默认值
```

---

## 二、十个设计要点

### ① 四个 USTRUCT 两两成对（`.h` 第 25 / 43 / 66 / 84 行）

```text
┌──────────────────────────────┬──────────────────────────────────┐
│ 动画层（Anim）                │ 体型网格体（Body Style）          │
├──────────────────────────────┼──────────────────────────────────┤
│ FLyraAnimLayerSelectionEntry │ FLyraAnimBodyStyleSelectionEntry │
│   Layer (TSubclassOf<UAnimInstance>) │ Mesh (TObjectPtr<USkeletalMesh>) │
│   + RequiredTags             │   + RequiredTags                 │
├──────────────────────────────┼──────────────────────────────────┤
│ FLyraAnimLayerSelectionSet   │ FLyraAnimBodyStyleSelectionSet   │
│   LayerRules (TArray<...>)   │   MeshRules (TArray<...>)        │
│   + DefaultLayer             │   + DefaultMesh + ForcedPhysicsAsset │
│   + SelectBestLayer()        │   + SelectBestBodyStyle()        │
└──────────────────────────────┴──────────────────────────────────┘

★ 「条目」= 一条条件规则；「集合」= 一串规则 + 兜底值
★ 两套逻辑完全一样，只是「产物」不同（动画层是类，网格体是对象）
```

### ② `meta=(Categories="Cosmetic")`（`.h` 第 38 / 79 行）

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="Cosmetic"))
FGameplayTagContainer RequiredTags;
```

```text
├─ 作用：编辑器细节面板里只列出「Cosmetic」分类下的标签
├─ 不写的话会列出所有 GameplayTag，挑起来眼花
└─ 写法：`meta=(...)` 等号两边**无空格**（与 19/20 号的 `meta = (...)` 不同）
```

### ③ `meta=(TitleProperty=Layer)` / `(TitleProperty=Mesh)`（`.h` 第 52 / 93 行）

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(TitleProperty=Layer))
TArray<FLyraAnimLayerSelectionEntry> LayerRules;
```

```text
├─ 作用：编辑器里数组的每一行标题显示哪个字段（Layer / Mesh）
├─ 对 TArray<USTRUCT> 特别有用，否则每行都显示「FLyraAnimLayerSelectionEntry_0」
└─ TitleProperty 指定的字段名必须是结构体里真有的成员名
```

### ④ `TSubclassOf<UAnimInstance>` vs `TObjectPtr<USkeletalMesh>`（`.h` 第 34 / 76 行）

```text
| | Anim 侧 | Body Style 侧 |
|---|---|---|
| 字段 | `TSubclassOf<UAnimInstance> Layer;` | `TObjectPtr<USkeletalMesh> Mesh = nullptr;` |
| 含义 | 「动画实例的类」（运行时再建） | 「骨骼网格体对象」（已有资产实例） |
| 默认值 | 无（TSubclassOf 默认就是空） | 显式 `= nullptr` |
```

### ⑤ `ForcedPhysicsAsset` 只有 `EditAnywhere`（`.h` 第 102~103 行）

```cpp
UPROPERTY(EditAnywhere)
TObjectPtr<UPhysicsAsset> ForcedPhysicsAsset = nullptr;
```

```text
★ 这个 UPROPERTY 少了 BlueprintReadWrite（同文件其他字段都有）

├─ 为什么：物理资产是「强制覆盖」项，只给策划在编辑器配
│   蓝图运行时不需要读它
└─ ★ 源项目原文如此，照抄
```

### ⑥ 选择函数的两条分支（`.cpp` 第 15~29 / 33~47 行）

```cpp
for (const FLyraAnimLayerSelectionEntry& Rule : LayerRules)
{
	if ((Rule.Layer != nullptr) && CosmeticTags.HasAll(Rule.RequiredTags))
	{
		return Rule.Layer;
	}
}
return DefaultLayer;
```

```text
关键三点：
├─ ① 判断「不为空」：(Rule.Layer != nullptr)
│    外面还有一层括号：(Rule.Layer != nullptr) —— 源项目原文写法
│    ★ 不能漏：否则「空 Layer + 空 RequiredTags」会被判为匹配
├─ ② CosmeticTags.HasAll(Rule.RequiredTags)
│    HasAll = 「传入的标签是否**全部**存在」
│    对比 HasTag = 存在任意一个就够（源码注释明说 all of these must be present）
├─ ③ 第一条匹配就 return —— 顺序敏感，规则表是有序的，前面优先
└─ 循环结束还没返回 → return DefaultLayer / DefaultMesh（兜底）
```

### ⑦ `.cpp` 的两个 include（`.cpp` 第 7 / 9 行）

```cpp
#include "Animation/AnimInstance.h"
#include "Engine/SkeletalMesh.h"
```

```text
├─ 为什么不 include 在 .h 里：
│   .h 只用 TObjectPtr<USkeletalMesh>（前置声明够），
│   .h 第 16 / 18 / 20 行三个前置声明就是这个原因
├─ .cpp 要比较 Rule.Mesh != nullptr、return Rule.Mesh（需要完整定义）
└─ AnimInstance.h 同理：TSubclassOf<UAnimInstance> 的 operator!= 需要
```

### ⑧ 两个「两个 Tab 空行」（`.h` 第 49 / 90 行）

```cpp
	GENERATED_BODY()
		
	// 要应用的层规则列表；...
```

```text
★ 第 49 行（GENERATED_BODY() 之后）只有两个 Tab 字符：'\t\t'
★ 第 90 行同理

├─ 不是纯空行（纯空行 = 0 字符）
├─ 源项目原文的特殊空白（与 21/22 号的 Tab 脏行同类）
└─ ★ 铁律：原样保留 —— 敲的时候按两次 Tab 再回车
```

### ⑨ `.h` 里没有 `#include "CoreMinimal.h"`（`.h` 第 8~10 行）

```cpp
#include "GameplayTagContainer.h"
#include "Templates/SubclassOf.h"
```

```text
★ 对比 24/25 号都有 CoreMinimal.h，本文件没有

├─ 为什么能编过：GameplayTagContainer.h 内部会 include CoreMinimal
├─ 源项目原文如此，照抄不补
└─ ★ 依赖传递的脆弱写法（同 14 号零前置声明一个道理）
```

### ⑩ 两条 `//////` 分隔线（`.h` 第 22 / 63 行）

```text
//////////////////////////////////////////////////////////////////////
```

```text
├─ 每条 **70 个斜杠**（与 25 号的三条同款）
├─ 第 22 行分隔前置声明与「动画层」那一组
├─ 第 63 行分隔「动画层」与「体型网格体」两组
└─ 纯符号，照抄不译
```

---

## 三、内部结构全景

```text
LyraCosmeticAnimationTypes.h（82 行代码 / 107 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "GameplayTagContainer.h"（8）★ 无 CoreMinimal
├─ #include "Templates/SubclassOf.h"（10）
├─ #include "LyraCosmeticAnimationTypes.generated.h"（13）★ 必须最后
├─ class UAnimInstance;（16）
├─ class UPhysicsAsset;（18）
├─ class USkeletalMesh;（20）
├─ ////// 分隔线（22）★ 70 斜杠
├─ USTRUCT(BlueprintType)（25）
├─ struct FLyraAnimLayerSelectionEntry（27~40）
│  ├─ GENERATED_BODY()（30）
│  ├─ Layer（33~34）
│  └─ RequiredTags（38~39）★ meta=(Categories="Cosmetic")
├─ USTRUCT(BlueprintType)（43）
├─ struct FLyraAnimLayerSelectionSet（45~62）
│  ├─ GENERATED_BODY()（48）
│  ├─ 【两 Tab 空行】（49）★ '\t\t'
│  ├─ LayerRules（52~53）★ meta=(TitleProperty=Layer)
│  ├─ DefaultLayer（56~57）
│  └─ SelectBestLayer 声明（60）
├─ ////// 分隔线（63）
├─ USTRUCT(BlueprintType)（66）
├─ struct FLyraAnimBodyStyleSelectionEntry（68~81）
│  ├─ GENERATED_BODY()（71）
│  ├─ Mesh（75~76）★ = nullptr
│  └─ RequiredTags（79~80）
├─ USTRUCT(BlueprintType)（84）
├─ struct FLyraAnimBodyStyleSelectionSet（86~107）
│  ├─ GENERATED_BODY()（89）
│  ├─ 【两 Tab 空行】（90）★ '\t\t'
│  ├─ MeshRules（93~94）★ meta=(TitleProperty=Mesh)
│  ├─ DefaultMesh（97~98）
│  ├─ ForcedPhysicsAsset（102~103）★ 只有 EditAnywhere
│  └─ SelectBestBodyStyle 声明（106）
└─ };（107）

LyraCosmeticAnimationTypes.cpp（35 行代码 / 48 行含注释）
├─ 版权注释（1）
├─ #include 自己（4）
├─ #include "Animation/AnimInstance.h"（7）
├─ #include "Engine/SkeletalMesh.h"（9）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（12）
├─ SelectBestLayer 实现（15~29）
│  ├─ for 遍历（18）
│  ├─ if ((Rule.Layer != nullptr) && HasAll)（21）
│  └─ return DefaultLayer（29）
└─ SelectBestBodyStyle 实现（33~47）
   ├─ for 遍历（36）
   ├─ if ((Rule.Mesh != nullptr) && HasAll)（39）
   └─ return DefaultMesh（47）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `GameplayTagContainer.h` | `FGameplayTagContainer` + 间接带进 CoreMinimal | 引擎 | ✅ |
| `Templates/SubclassOf.h` | `TSubclassOf` | 引擎 | ✅ |
| `Animation/AnimInstance.h` | `.cpp` 里 `TSubclassOf<UAnimInstance>` 比较 | 引擎 | ✅ |
| `Engine/SkeletalMesh.h` | `.cpp` 里 `Rule.Mesh != nullptr` / 返回 | 引擎 | ✅ |
| `UAnimInstance` / `UPhysicsAsset` / `USkeletalMesh` | 三个前置声明 | 引擎 | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），无 json。
2. ⚠️ **四个 USTRUCT 两两成对** —— 讲清「条目 Entry」和「集合 Set」的关系。
3. ⚠️ **`.h` 第 49 / 90 行的两 Tab 空行** —— 别写成纯空行。
4. ⚠️ **`.h` 第 22 / 63 行的分隔线各 70 个斜杠**。
5. ⚠️ **`meta=(...)` 等号两边无空格**（`Categories` / `TitleProperty`）。
6. ⚠️ **`ForcedPhysicsAsset` 只有 EditAnywhere** —— 少了 BlueprintReadWrite。
7. ⚠️ **`.cpp` 的 `if` 外层括号** `((Rule.Layer != nullptr) && ...)`。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 27 号。

---

## 六、本文件在项目里的位置

```text
现在：两张没人用的「外观规则表」
往后：
├─ S17 外观系统：ULyraPawnComponent_CharacterParts 持有它们并按标签挑层/挑网格体
└─ 组⑥ 依赖链（22 → ... → 28）：
    22 LyraTeamAgentInterface         ✅
    23 LyraCameraAssistInterface      ✅
    24 LyraPenetrationAvoidanceFeeler ✅
    25 LyraCharacterPartTypes         ✅（用户已还原）
    26 LyraCosmeticAnimationTypes     ← 本轮
    27 LyraPerformanceScalingSettings ⬜
    28 ...
```

---

**下一步**：第 27 轮 `Source\LyraGame\Performance\LyraPerformanceScalingSettings.h`（25 行，性能缩放设置）。