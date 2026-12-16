# 26 — `Cosmetics\LyraCosmeticAnimationTypes.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Cosmetics\LyraCosmeticAnimationTypes.h`（**82 行**）+ `.cpp`（**35 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Cosmetics\LyraCosmeticAnimationTypes.h` + `.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`//////` 分隔线是纯符号，照抄）。
>
> ⚠️ **目录已存在**：`Source\LyraGame\Cosmetics\`（第 25 轮已建）。
> ⚠️ **本文件是组⑥ 里结构最对称的一份**：四个 USTRUCT，两两成对（「规则条目」+「规则集合」），分别管「动画层」与「体型网格」。
> ⚠️ **`.h` 第 49 / 90 行各是一个纯空行带两个 Tab**（`'\t\t'`）—— 源项目原文，别写成纯空行。
> ⚠️ **`.h` 第 22 / 63 行各一条 `//////` 分隔线**（70 个斜杠）。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、先看全貌

```text
这个文件解决什么：给角色换「外观」时，怎么挑动画层 / 怎么挑体型网格

玩家穿了件新装备 → 身上多了「Cosmetic 标签」（如 Cosmetic.Helm）
系统要回答两个问题：
├─ ① 用哪套动画层（AnimInstance 子类）？   → FLyraAnimLayerSelectionSet
└─ ② 用哪个骨骼网格体（SkeletalMesh）？    → FLyraAnimBodyStyleSelectionSet

两套都是「规则表」模式：
┌─ 规则条目（Entry）：条件是什么 + 满足后用啥
│   ├─ Anim 版：Layer（TSubclassOf<UAnimInstance>） + RequiredTags
│   └─ Body 版：Mesh（TObjectPtr<USkeletalMesh>）  + RequiredTags
├─ 规则集合（Set）：一串条目 + 一个兜底默认值
│   ├─ Anim 版：TArray<FLyraAnimLayerSelectionEntry> LayerRules + DefaultLayer
│   └─ Body 版：TArray<FLyraAnimBodyStyleSelectionEntry> MeshRules + DefaultMesh
└─ 选择函数：遍历规则，找第一条「全匹配」的返回；都不匹配返回默认值
```

---

## 二、`LyraCosmeticAnimationTypes.h`（82 行代码 / 107 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入 GameplayTags 的标签容器；FGameplayTagContainer 在这里
// ★ 注意本文件**没有** include CoreMinimal.h（对比 25 号）—— 源项目原文如此
#include "GameplayTagContainer.h"
// 引入 TSubclassOf 模板；TSubclassOf<UAnimInstance> 用到
#include "Templates/SubclassOf.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraCosmeticAnimationTypes.generated.h"

// 前置声明动画实例；TSubclassOf<UAnimInstance> 的模板参数
class UAnimInstance;
// 前置声明物理资产；第 103 行 TObjectPtr<UPhysicsAsset> 用到
class UPhysicsAsset;
// 前置声明骨骼网格体；第 76 / 98 行 TObjectPtr<USkeletalMesh> 用到
class USkeletalMesh;

//////////////////////////////////////////////////////////////////////

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 一条「动画层选择规则」：条件是什么 + 满足后用哪个动画层
struct FLyraAnimLayerSelectionEntry
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 标签匹配时应用的动画层
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UAnimInstance> Layer;

	// 需要的 Cosmetic 标签（必须**全部**存在才算匹配）
	// ★ 有 meta=(Categories="Cosmetic") —— 编辑器里只列出 Cosmetic 分类的标签
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="Cosmetic"))
	FGameplayTagContainer RequiredTags;
};

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 一套「动画层选择规则表」：一串规则 + 兜底默认值
struct FLyraAnimLayerSelectionSet
{
	// UHT 生成的样板代码
	GENERATED_BODY()
		
	// 要应用的层规则列表；第一条匹配的会被采用
	// ★ 有 meta=(TitleProperty=Layer) —— 编辑器里每行显示 Layer 列名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(TitleProperty=Layer))
	TArray<FLyraAnimLayerSelectionEntry> LayerRules;

	// 所有 LayerRules 都没匹配上时使用的层
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UAnimInstance> DefaultLayer;

	// 根据规则挑出最合适的动画层；实现在 .cpp 第 15~29 行
	TSubclassOf<UAnimInstance> SelectBestLayer(const FGameplayTagContainer& CosmeticTags) const;
};

//////////////////////////////////////////////////////////////////////

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 一条「体型选择规则」：条件是什么 + 满足后用哪个网格体
struct FLyraAnimBodyStyleSelectionEntry
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 标签匹配时应用的网格体（骨架）
	// ★ 类型是 TObjectPtr<USkeletalMesh>（硬对象引用）不是 TSubclassOf
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USkeletalMesh> Mesh = nullptr;

	// 需要的 Cosmetic 标签（必须**全部**存在才算匹配）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="Cosmetic"))
	FGameplayTagContainer RequiredTags;
};

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 一套「体型选择规则表」：一串规则 + 兜底默认网格 + 强制物理资产
struct FLyraAnimBodyStyleSelectionSet
{
	// UHT 生成的样板代码
	GENERATED_BODY()
		
	// 要应用的网格体规则列表；第一条匹配的会被采用
	// ★ 有 meta=(TitleProperty=Mesh) —— 编辑器里每行显示 Mesh 列名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(TitleProperty=Mesh))
	TArray<FLyraAnimBodyStyleSelectionEntry> MeshRules;

	// 所有 MeshRules 都没匹配上时使用的网格体
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USkeletalMesh> DefaultMesh = nullptr;

	// 如果设置了，就保证一定使用这个物理资产
	// ★ 只有 EditAnywhere，**没有 BlueprintReadWrite**
	UPROPERTY(EditAnywhere)
	TObjectPtr<UPhysicsAsset> ForcedPhysicsAsset = nullptr;

	// 根据规则挑出最合适的体型网格体；实现在 .cpp 第 33~47 行
	USkeletalMesh* SelectBestBodyStyle(const FGameplayTagContainer& CosmeticTags) const;
};
```

---

## 三、`LyraCosmeticAnimationTypes.cpp`（35 行代码 / 48 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraCosmeticAnimationTypes.h"

// 引入动画实例完整定义；TSubclassOf<UAnimInstance> 的用法与第 21 行比较需要
#include "Animation/AnimInstance.h"
// 引入骨骼网格体完整定义；第 39 行 Rule.Mesh != nullptr 与第 47 行返回需要
#include "Engine/SkeletalMesh.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraCosmeticAnimationTypes)

// 从层规则里挑出最合适的动画层
TSubclassOf<UAnimInstance> FLyraAnimLayerSelectionSet::SelectBestLayer(const FGameplayTagContainer& CosmeticTags) const
{
	// 遍历所有规则（★ const 引用，不拷贝）
	for (const FLyraAnimLayerSelectionEntry& Rule : LayerRules)
	{
		// 两个条件同时满足才算匹配：Layer 不为空 && 标签全包含
		if ((Rule.Layer != nullptr) && CosmeticTags.HasAll(Rule.RequiredTags))
		{
			// 第一条匹配的直接返回（后面的不再看）
			return Rule.Layer;
		}
	}

	// 一条都没匹配上 → 返回兜底默认层
	return DefaultLayer;
}

// 从体型规则里挑出最合适的骨骼网格体
USkeletalMesh* FLyraAnimBodyStyleSelectionSet::SelectBestBodyStyle(const FGameplayTagContainer& CosmeticTags) const
{
	// 遍历所有规则
	for (const FLyraAnimBodyStyleSelectionEntry& Rule : MeshRules)
	{
		// 两个条件同时满足：Mesh 不为空 && 标签全包含
		if ((Rule.Mesh != nullptr) && CosmeticTags.HasAll(Rule.RequiredTags))
		{
			// 第一条匹配的直接返回
			return Rule.Mesh;
		}
	}

	// 一条都没匹配上 → 返回兜底默认网格体
	return DefaultMesh;
}
```

---

## 本段新元素

### ① 四个 USTRUCT 两两成对（`.h` 第 25 / 43 / 66 / 84 行）

```text
结构对称：

┌──────────────────────────┬──────────────────────────┐
│ 动画层（Anim）            │ 体型网格体（Body Style）   │
├──────────────────────────┼──────────────────────────┤
│ FLyraAnimLayerSelectionEntry │ FLyraAnimBodyStyleSelectionEntry │
│   Layer (TSubclassOf<UAnimInstance>) │ Mesh (TObjectPtr<USkeletalMesh>) │
│   + RequiredTags          │   + RequiredTags          │
├──────────────────────────┼──────────────────────────┤
│ FLyraAnimLayerSelectionSet │ FLyraAnimBodyStyleSelectionSet │
│   LayerRules (TArray<...Entry>) │ MeshRules (TArray<...Entry>) │
│   + DefaultLayer          │   + DefaultMesh + ForcedPhysicsAsset │
│   + SelectBestLayer()     │   + SelectBestBodyStyle() │
└──────────────────────────┴──────────────────────────┘

★ 「条目」= 一条条件规则；「集合」= 一串规则 + 兜底值
★ 两套逻辑完全一样，只是「产物」不同（动画层 是类，网格体 是对象）
```

### ② `meta=(Categories="Cosmetic")`（`.h` 第 38 / 79 行）

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="Cosmetic"))
FGameplayTagContainer RequiredTags;
```

```text
├─ 作用：编辑器细节面板里只列出「Cosmetic」分类下的标签
├─ 不写的话会列出所有 GameplayTag，挑起来眼花
└─ 写法注意：`meta=(...)` 等号两边无空格（与 19/20 号的 `meta = (...)` 不同）
```

### ③ `meta=(TitleProperty=Layer)` / `(TitleProperty=Mesh)`（`.h` 第 52 / 93 行）

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(TitleProperty=Layer))
TArray<FLyraAnimLayerSelectionEntry> LayerRules;
```

```text
├─ 作用：编辑器里数组的每一行标题显示哪个字段（Layer / Mesh）
├─ 对 TArray<USTRUCT> 特别有用：否则每行都显示「FLyraAnimLayerSelectionEntry_0」之类的
└─ TitleProperty 指定字段名必须是那个结构体里真有的成员名
```

### ④ `TSubclassOf<UAnimInstance>` vs `TObjectPtr<USkeletalMesh>`（`.h` 第 34 / 76 行）

```text
| | Anim 侧 | Body Style 侧 |
|---|---|---|
| 字段 | `TSubclassOf<UAnimInstance> Layer;` | `TObjectPtr<USkeletalMesh> Mesh = nullptr;` |
| 含义 | 「动画实例的类」（运行时再 new） | 「骨骼网格体对象」（已有实例） |
| 为什么不统一 | 动画层是「类」概念（同一层可以有多个实例）；网格体是「资产对象」 | |

★ 注意 Mesh / DefaultMesh / ForcedPhysicsAsset 都写了 `= nullptr`（显式默认值）
★ 而 Layer / DefaultLayer 没写（TSubclassOf 默认就是空）
```

### ⑤ `ForcedPhysicsAsset` 只有 `EditAnywhere`（`.h` 第 102~103 行）

```cpp
UPROPERTY(EditAnywhere)
TObjectPtr<UPhysicsAsset> ForcedPhysicsAsset = nullptr;
```

```text
★ 这个 UPROPERTY 少了 BlueprintReadWrite（同文件其他字段都有）

├─ 为什么：物理资产是「强制覆盖」项，只给策划在编辑器配
│   蓝图运行时不需要读它（引擎会自动用）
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
│   为什么加括号：(Rule.Layer != nullptr) 外层再加一层括号（源项目原文写法）
│   ★ 不能漏：否则「空 Layer + 空 RequiredTags」会被判为匹配
├─ ② CosmeticTags.HasAll(Rule.RequiredTags)
│   HasAll = 「传入的标签是否**全部**存在」
│   对比 HasTag = 存在任意一个就够
│   ★ 源码注释里明说：all of these must be present
├─ ③ 第一条匹配就 return —— 「first one that matches will be used」
│   顺序敏感：规则表是有序的，前面的规则优先
└─ 循环结束还没返回 → return DefaultLayer / DefaultMesh（兜底）
```

### ⑦ `.cpp` 的 `#include "Engine/SkeletalMesh.h"`（`.cpp` 第 9 行）

```cpp
#include "Animation/AnimInstance.h"
#include "Engine/SkeletalMesh.h"
```

```text
├─ 为什么不 include 在 .h 里：
│   .h 里只用了 TObjectPtr<USkeletalMesh>（指针/包装，前置声明够）
│   第 16/18/20 行三个前置声明就是这个原因
├─ .cpp 要读 Rule.Mesh != nullptr 与 return Rule.Mesh（需要完整定义或至少能比较）
│   ★ 且返回类型是 USkeletalMesh*，比较 nullptr 需完整类型
└─ AnimInstance.h 同理：TSubclassOf<UAnimInstance> 的 operator!= 需要
```

### ⑧ 两个「两 Tab 空行」（`.h` 第 49 / 90 行）

```cpp
	GENERATED_BODY()
		
	// 要应用的层规则列表；...
```

```text
★ 第 49 行（第 48 行 GENERATED_BODY() 之后）只有两个 Tab 字符：'\t\t'

├─ 不是纯空行（纯空行 0 字符）
├─ 这是源项目原文的特殊空白（与 21/22 号的 Tab 脏行同类）
├─ ★ 铁律：原样保留
└─ 敲的时候：在那一行按两次 Tab 再回车

★ 第 90 行同理（第 89 行 GENERATED_BODY() 之后）
```

### ⑨ `.h` 里没有 `#include "CoreMinimal.h"`（`.h` 第 8 行起）

```cpp
#include "GameplayTagContainer.h"
#include "Templates/SubclassOf.h"
```

```text
★ 对比 25 号 / 24 号 都有 #include "CoreMinimal.h"，本文件没有

├─ 为什么能编过：GameplayTagContainer.h 内部会 include CoreMinimal
├─ 源项目原文如此，照抄不补
└─ ★ 这也是「依赖传递」的脆弱写法（同 14 号零前置声明一个道理）
```

### ⑩ 两个 `//////` 分隔线（`.h` 第 22 / 63 行）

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

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\Cosmetics\`（已存在） |
| `.h` 行数 | 代码 82 行 / 含注释 107 行 |
| `.cpp` 行数 | 代码 35 行 / 含注释 48 行 |
| `.h` 无 `CoreMinimal.h` | ✅ 只有 GameplayTagContainer.h + Templates/SubclassOf.h |
| `.h` 第 16 / 18 / 20 行 | 三个前置声明（UAnimInstance / UPhysicsAsset / USkeletalMesh） |
| `.h` 第 22 / 63 行 | 两条 `//////` 分隔线，各 **70 斜杠** |
| `.h` 第 38 / 79 行 | `meta=(Categories="Cosmetic")` —— **等号无空格** |
| `.h` 第 52 / 93 行 | `meta=(TitleProperty=Layer)` / `(TitleProperty=Mesh)` |
| `.h` 第 49 / 90 行 | **两个 Tab 的空行**（`'\t\t'`） |
| `.h` 第 76 / 98 / 103 行 | 三个字段有 `= nullptr` |
| `.h` 第 102 行 | `UPROPERTY(EditAnywhere)` —— **少了 BlueprintReadWrite** |
| `.cpp` 第 21 / 39 行 | `if ((Rule.X != nullptr) && CosmeticTags.HasAll(Rule.RequiredTags))` —— **外层括号不能漏** |
| `.cpp` 第 29 / 47 行 | `return DefaultLayer;` / `return DefaultMesh;` —— 兜底 |
| `.cpp` 有 `Animation/AnimInstance.h` + `Engine/SkeletalMesh.h` | ✅ |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Cosmetics\LyraCosmeticAnimationTypes.h:1-82`（全 82 行实查）
- `E:\ue5\LyraStarterGame\Source\LyraGame\Cosmetics\LyraCosmeticAnimationTypes.cpp:1-35`（全 35 行实查）
- `FGameplayTagContainer::HasAll`：`GameplayTags\Public\GameplayTagContainer.h`
- `TSubclassOf` / `TObjectPtr`：`CoreUObject\Public\Templates\SubclassOf.h` / `UObject\ObjectPtr.h`