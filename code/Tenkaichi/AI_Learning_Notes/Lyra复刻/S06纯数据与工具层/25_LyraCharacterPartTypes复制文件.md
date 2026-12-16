# 25 — `Cosmetics\LyraCharacterPartTypes.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Cosmetics\LyraCharacterPartTypes.h`（**77 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Cosmetics\LyraCharacterPartTypes.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`//////` 分隔线是纯符号，照抄）。
>
> ⚠️ **先建目录**：`Source\LyraGame\Cosmetics\`（一级，目前还不存在）。
> ⚠️ **本轮无 `.cpp`** —— 77 行全在头文件里。
> ⚠️ **一个文件里塞了三个类型**：`ECharacterCustomizationCollisionMode`（UENUM）+ `FLyraCharacterPartHandle`（USTRUCT）+ `FLyraCharacterPart`（USTRUCT）。
> ⚠️ **本文件里同时出现四种手法**：UENUM + enum class（同 06 号）、`friend` 声明（同 03/12 号）、`private:` UPROPERTY（同 03/12 号）、`USTRUCT` 里的 `static` 函数（同 08 号）。
> ⚠️ **三条 `//////` 分隔线（第 14 / 27 / 52 行，每条 70 个斜杠）** —— 纯符号，不是英文，照抄不译。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 二、`LyraCharacterPartTypes.h`（77 行代码 / 113 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型；FName / TSubclassOf / int32 都由它带进
#include "CoreMinimal.h"
// 引入 Actor 基类；AActor 是第 62 行 TSubclassOf<AActor> 的模板参数
#include "GameFramework/Actor.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraCharacterPartTypes.generated.h"

// 前置声明子 Actor 组件；本文件其实没直接用到它，源项目原文保留
class UChildActorComponent;
// 前置声明角色部件组件；本文件其实没直接用到它，源项目原文保留
class ULyraPawnComponent_CharacterParts;
// 前置声明角色部件列表结构体；第 72 行 friend 声明用到
// ★ 用 struct 不用 class —— FLyraCharacterPartList 是 USTRUCT
struct FLyraCharacterPartList;

//////////////////////////////////////////////////////////////////////

// 生成的部件 Actor 上该怎么配置碰撞
// 声明为 UENUM；空括号零说明符
UENUM()
// 强类型枚举，底层类型必须是 uint8 —— UHT 只支持 uint8
// ★ 与 06 号 EBlueprintExposedNetMode 同款写法（UENUM + enum class : uint8）
enum class ECharacterCustomizationCollisionMode : uint8
{
	// 关闭生成出来的角色部件的碰撞
	NoCollision,

	// 保持角色部件自身的碰撞设置不动
	UseCollisionFromCharacterPart
};

//////////////////////////////////////////////////////////////////////

// 添加一条角色部件记录时创建的句柄，之后可用它来移除该部件
// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 角色部件句柄；内部包一层 int32，只能由 FLyraCharacterPartList 改写
struct FLyraCharacterPartHandle
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 把句柄重置为无效值
	void Reset()
	{
		// INDEX_NONE = -1，表示「无效句柄」
		PartHandle = INDEX_NONE;
	}

	// 判断句柄是否有效
	// ★ const —— 只读，不改自身
	bool IsValid() const
	{
		// 不等于 INDEX_NONE 就是有效
		return PartHandle != INDEX_NONE;
	}

// 私有区：句柄本体只给朋友类改
private:
	// 把 PartHandle 注册进反射但不暴露给蓝图（★ 没有 BlueprintReadOnly / EditAnywhere）
	UPROPERTY()
	// 句柄本体；默认 INDEX_NONE 表示无效
	int32 PartHandle = INDEX_NONE;

	// ★ 友元声明：只授权 FLyraCharacterPartList 读写 PartHandle（同 03/12 号手法）
	friend FLyraCharacterPartList;
};

//////////////////////////////////////////////////////////////////////
// 一条角色部件请求

// 声明为蓝图可见结构体
USTRUCT(BlueprintType)
// 角色部件请求；描述「要生成哪个部件、挂到哪个插槽、碰撞怎么处理」
struct FLyraCharacterPart
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 要生成的部件类
	// ★ EditAnywhere + BlueprintReadWrite（策划可在编辑器选、蓝图可读写）
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> PartClass;

	// 要挂载到的插槽名（如果没有就不写）
	// ★ 类型是 FName 不是 FString —— 插槽名在骨架网格体上按 FName 查找
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName;

	// 部件的图元组件（PrimitiveComponent）碰撞该怎么处理
	// ★ 默认值 = NoCollision（枚举的第一个值），显式写出完整限定名
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ECharacterCustomizationCollisionMode CollisionMode = ECharacterCustomizationCollisionMode::NoCollision;

	// 与另一条部件比较是否相同 —— ★ 忽略碰撞模式
	// ★ static 函数，两个形参都是 const 引用
	static bool AreEquivalentParts(const FLyraCharacterPart& A, const FLyraCharacterPart& B)
	{
		// 只比部件类与插槽名；碰撞模式不参与
		return (A.PartClass == B.PartClass) && (A.SocketName == B.SocketName);
	}
};
```

---

## 本段新元素

### ① 一个文件里塞三个类型（第 26 / 42 / 79 行）

```json
{
  "UENUM": "ECharacterCustomizationCollisionMode",
  "USTRUCT": "FLyraCharacterPartHandle",
  "USTRUCT": "FLyraCharacterPart"
}
```

```text
├─ 这是 S06 里第一次「一个 .h 里同时定义 UENUM + 两个 USTRUCT」
├─ 三者用三条 `//////` 分隔线分开（第 14 / 27 / 52 行）
└─ 为什么放一起：它们都属于「角色外观部件」这一主题，互相引用（后者用前者的枚举）
```

### ② `UENUM()` + `enum class : uint8`（第 26 / 29 行）

```cpp
UENUM()
enum class ECharacterCustomizationCollisionMode : uint8
{
	NoCollision,
	UseCollisionFromCharacterPart
};
```

```text
★ 与 06 号的 EBlueprintExposedNetMode **同款写法**（UENUM() 空括号 + enum class : uint8）

├─ UENUM() 空括号：不写说明符（没有 BlueprintType）
├─ enum class：强类型枚举，值必须写 ECharacterCustomizationCollisionMode::NoCollision
├─ : uint8：UHT 只支持 uint8 底层类型
└─ 两个枚举值都在注释里说明了含义
```

### ③ `FLyraCharacterPartHandle` 的封装手法（第 44~72 行）

```cpp
USTRUCT(BlueprintType)
struct FLyraCharacterPartHandle
{
	GENERATED_BODY()

	void Reset() { PartHandle = INDEX_NONE; }
	bool IsValid() const { return PartHandle != INDEX_NONE; }

private:
	UPROPERTY()
	int32 PartHandle = INDEX_NONE;

	friend FLyraCharacterPartList;
};
```

```text
★ 这个结构体是「句柄」的经典封装：

├─ 数据私有（private: PartHandle）—— 外部不能随意改
├─ 只暴露两个公开方法：Reset() / IsValid()
├─ friend 授权：只有 FLyraCharacterPartList 能改 PartHandle
├─ ★ friend + private 的组合与 03 号 FGameplayTagStack、12 号 FLyraVerbMessageReplicationEntry 同款
└─ 为什么：句柄只能由创建它的列表管理，防止外部伪造句柄

★ UPROPERTY() 空括号：
├─ 只把 PartHandle 注册进反射（参与 GC 追踪 / 序列化）
├─ 没有 BlueprintReadOnly → 蓝图看不到它
└─ ★ 与 03/12 号的 `UPROPERTY()` 空括号同款
```

### ④ `AreEquivalentParts` 静态比较函数（第 103~106 行）

```cpp
static bool AreEquivalentParts(const FLyraCharacterPart& A, const FLyraCharacterPart& B)
{
	return (A.PartClass == B.PartClass) && (A.SocketName == B.SocketName);
}
```

```text
★ 与 08 号的 static bool 函数同款写法（static + 两个 const& 形参）

├─ 比较两个 FLyraCharacterPart 是否「等价」
├─ ★ 只比 PartClass 与 SocketName，**忽略 CollisionMode**
│   （注释里明说：Compares against another part, ignoring the collision mode）
├─ 为什么忽略碰撞模式：判断「是不是同一个部件」时，碰撞设置是表现细节
│   同一部件可以有不同的碰撞模式，但仍是「同一个部件」
└─ 返回 bool，不修改任何对象
```

### ⑤ 三个前置声明（第 15 / 17 / 20 行）

```cpp
class UChildActorComponent;
class ULyraPawnComponent_CharacterParts;
struct FLyraCharacterPartList;
```

```text
├─ UChildActorComponent：本文件其实没直接用到，源项目原文保留
├─ ULyraPawnComponent_CharacterParts：第 72 行 friend 声明用到？
│   ★ 实际第 72 行 friend 的是 FLyraCharacterPartList，不是它
│   → 第 17 行这个前置声明本文件其实没用到（源项目原文保留）
├─ struct FLyraCharacterPartList：第 72 行 friend 声明用到
└─ ★ 为什么前两个用 class、第三个用 struct：UCLASS 用 class、USTRUCT 用 struct
```

### ⑥ 三条 `//////` 分隔线（第 14 / 27 / 52 行）

```text
//////////////////////////////////////////////////////////////////////
```

```text
├─ 每条正好 **70 个斜杠**
├─ 纯符号，不是英文，照抄不译
├─ 第 14 行分隔前置声明与 UENUM
├─ 第 27 行分隔 UENUM 与 FLyraCharacterPartHandle
└─ 第 52 行分隔 FLyraCharacterPartHandle 与 FLyraCharacterPart
```

### ⑦ `TSubclassOf<AActor>` + `FName` 插槽名（第 89 / 94 行）

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite)
TSubclassOf<AActor> PartClass;

UPROPERTY(EditAnywhere, BlueprintReadWrite)
FName SocketName;
```

```text
├─ PartClass 是 TSubclassOf<AActor>：任何 AActor 子类都可以当角色部件
│   （头盔 / 背包 / 武器挂件的蓝图类）
├─ SocketName 是 FName：插槽名在骨架网格体（SkeletalMesh）上按名字查找
│   → FName 查找快（内部就是索引），不用 FString
├─ 二者都是 EditAnywhere + BlueprintReadWrite（策划可配、蓝图可读写）
└─ ★ 没有 Category 说明符（与 24 号有 Category 不同）
```

### ⑧ `CollisionMode` 默认值用完整限定名（第 99 行）

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite)
ECharacterCustomizationCollisionMode CollisionMode = ECharacterCustomizationCollisionMode::NoCollision;
```

```text
├─ 默认值写成完整限定名 ECharacterCustomizationCollisionMode::NoCollision
├─ 为什么不能简写 NoCollision：C++ 里 enum class 的值不能隐式转换
│   必须写完整限定名（在类作用域以外）
└─ 对比：普通 enum（非 class）可以直接写 NoCollision
```

### ⑨ `FLyraCharacterPartHandle::IsValid` 的 const（第 58 行）

```cpp
bool IsValid() const
{
	return PartHandle != INDEX_NONE;
}
```

```text
├─ 末尾 const —— 只读判断，不改成员
├─ 与 Reset()（第 50 行）形成对比：Reset 改成员，所以没有 const
└─ 两个方法都是内联在类体里的
```

### ⑩ 第 53 / 69 行的 `INDEX_NONE` 用法

```cpp
PartHandle = INDEX_NONE;
int32 PartHandle = INDEX_NONE;
```

```text
├─ INDEX_NONE = -1（CoreMinimal 的宏）
├─ 为什么用 -1 而不是 0 当「无效」：0 可能是合法编号（第一个部件）
├─ 两个方法都靠 `!= INDEX_NONE` / `= INDEX_NONE` 判有效 / 清空
└─ 与 22 号 GenericTeamIdToInteger 里的 INDEX_NONE 用法一致
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | 新建了 `Source\LyraGame\Cosmetics\`（**一级**） |
| 行数 | 代码 77 行 / 含注释 108 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 15 / 17 / 20 行 | 三个前置声明（前两个 `class`，第三个 **`struct`**） |
| 第 22 / 38 / 75 行 | 三条 `//////` 分隔线，**每条 70 个斜杠** |
| 第 26 行 | `UENUM()` —— **空括号**，零说明符 |
| 第 29 行 | `enum class ECharacterCustomizationCollisionMode : uint8` |
| 第 42 行 | `USTRUCT(BlueprintType)` —— 给 FLyraCharacterPartHandle |
| 第 44 行 | `struct FLyraCharacterPartHandle` |
| 第 50 / 58 行 | `Reset()`（无 const）/ `IsValid() const` |
| 第 65 行 | `private:` —— 对 struct 而言是罕见的私有区 |
| 第 67 行 | `UPROPERTY()` —— **空括号**，没有 BlueprintReadOnly |
| 第 69 行 | `int32 PartHandle = INDEX_NONE;` |
| 第 72 行 | `friend FLyraCharacterPartList;` |
| 第 79 行 | `USTRUCT(BlueprintType)` —— 给 FLyraCharacterPart |
| 第 88 / 93 / 98 行 | `UPROPERTY(EditAnywhere, BlueprintReadWrite)` —— **无 Category** |
| 第 89 行 | `TSubclassOf<AActor> PartClass;` |
| 第 94 行 | `FName SocketName;` —— **FName 不是 FString** |
| 第 99 行 | `= ECharacterCustomizationCollisionMode::NoCollision` —— **完整限定名** |
| 103 行 | `static bool AreEquivalentParts(...)` —— 两个 const& 形参 |
| 106 行 | `return (A.PartClass == B.PartClass) && (A.SocketName == B.SocketName);` —— **忽略 CollisionMode** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Cosmetics\LyraCharacterPartTypes.h:1-77`（全 77 行实查）
- `UENUM` / `USTRUCT` / `TSubclassOf`：`UObject\ObjectMacros.h` / `Templates\SubclassOf.h`
- `INDEX_NONE`：`Core\Public\Containers\ContainerAllocationPolicies.h`（宏定义在 CoreMinimal 链上）