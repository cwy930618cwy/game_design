# 25 — `Cosmetics\LyraCharacterPartTypes.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Cosmetics\LyraCharacterPartTypes.h`（**77 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Cosmetics\LyraCharacterPartTypes.h`
> **⚠️ S06 第 25 个文件**，组⑥ 第 4 轮。**先建目录** `Source\LyraGame\Cosmetics\`。
> **⚠️ 一个 `.h` 里塞了三个类型**：1 个 UENUM + 2 个 USTRUCT。
> **⚠️ 封装手法**：`private:` + `friend FLyraCharacterPartList` —— 句柄只能由列表改。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**角色外观部件的「点菜单 + 取餐号」**。

```text
玩家想给角色戴顶帽子：
├─ ① 写一条「请求」：戴哪个蓝图（PartClass）、挂到哪个插槽（SocketName）、碰撞怎么处理
│     → FLyraCharacterPart
├─ ② 提交给部件列表 → 列表生成部件，并回一张「取餐号」
│     → FLyraCharacterPartHandle（句柄）
└─ ③ 之后想摘掉帽子 → 凭取餐号找列表删掉

三个类型：
┌─ ECharacterCustomizationCollisionMode  碰撞怎么处理（关了 / 保留原样）
├─ FLyraCharacterPartHandle               句柄（取餐号）—— 内部 int32，外部不能改
└─ FLyraCharacterPart                     部件请求（类 + 插槽 + 碰撞模式）
```

**为什么句柄要 `private` + `friend`**：

```text
如果 PartHandle 是 public：
├─ 任何代码都能 PartHandle = 42 伪造一个句柄
├─ 拿去列表里删东西 → 删错对象 / 越界
└─ 所以：
    ├─ private: 藏起来
    ├─ 只留 Reset()（置无效）/ IsValid()（判有效）两个公开方法
    └─ friend FLyraCharacterPartList —— 只有列表能读写 PartHandle
```

---

## 二、九个设计要点

### ① 一个文件里三个类型（第 26 / 42 / 79 行）

```text
├─ 全工程第一次「一个 .h 里同时定义 UENUM + 两个 USTRUCT」
├─ 三者用三条 `//////` 分隔线分开（第 14 / 27 / 52 行，每条 70 个斜杠）
└─ 为什么放一起：都属「角色外观部件」主题，后两个共用前面的枚举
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
★ 与 06 号 EBlueprintExposedNetMode 同款写法

├─ UENUM() 空括号：不写说明符（没有 BlueprintType）
├─ enum class：强类型枚举，值必须写 ECharacterCustomizationCollisionMode::NoCollision
├─ : uint8：UHT 只支持 uint8 底层类型
└─ 两个值：NoCollision（关掉碰撞）/ UseCollisionFromCharacterPart（保留原样）
```

### ③ 句柄的封装手法（第 44~72 行）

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
★ 句柄的经典封装：

├─ 数据私有（private: PartHandle）—— 外部不能随意改
├─ 只暴露两个公开方法：Reset()（置为 INDEX_NONE）/ IsValid()（!= INDEX_NONE）
├─ friend 授权：只有 FLyraCharacterPartList 能改 PartHandle
├─ ★ 与 03 号 FGameplayTagStack、12 号 FLyraVerbMessageReplicationEntry 同款手法
└─ 为什么：句柄只能由创建它的列表管理，防止外部伪造句柄

★ UPROPERTY() 空括号（第 67 行）：
├─ 只把 PartHandle 注册进反射（参与 GC 追踪 / 序列化）
├─ 没有 BlueprintReadOnly → 蓝图看不到它
└─ ★ 与 03/12 号的 UPROPERTY() 空括号同款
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

├─ 比较两条部件请求是否「等价」
├─ ★ 只比 PartClass 与 SocketName，**忽略 CollisionMode**
│   （源项目注释明说：Compares against another part, ignoring the collision mode）
├─ 为什么忽略：判断「是不是同一个部件」时，碰撞设置只是表现细节
│   同一部件可以配不同碰撞模式，但仍是「同一个部件」
└─ 返回 bool，不修改任何对象
```

### ⑤ 三个前置声明（第 15 / 17 / 20 行）

```cpp
class UChildActorComponent;
class ULyraPawnComponent_CharacterParts;
struct FLyraCharacterPartList;
```

```text
├─ UChildActorComponent：本文件其实没直接用到（源项目原文保留）
├─ ULyraPawnComponent_CharacterParts：本文件也没用到（源项目原文保留）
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

### ⑦ `TSubclassOf<AActor>` + `FName`（第 89 / 94 行）

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite)
TSubclassOf<AActor> PartClass;

UPROPERTY(EditAnywhere, BlueprintReadWrite)
FName SocketName;
```

```text
├─ PartClass 是 TSubclassOf<AActor>：任何 AActor 子类都能当角色部件
│   （头盔 / 背包 / 挂件的蓝图类）
├─ SocketName 是 FName：插槽名在骨架网格体上按名字查找
│   → FName 查找快（内部索引），不用 FString
├─ 二者都是 EditAnywhere + BlueprintReadWrite（策划可配、蓝图可读写）
└─ ★ 没有 Category 说明符（与 24 号的 Category=PenetrationAvoidanceFeeler 不同）
```

### ⑧ `CollisionMode` 默认值用完整限定名（第 99 行）

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite)
ECharacterCustomizationCollisionMode CollisionMode = ECharacterCustomizationCollisionMode::NoCollision;
```

```text
├─ 默认值写成完整限定名 ECharacterCustomizationCollisionMode::NoCollision
├─ 为什么不能简写 NoCollision：enum class 的值不能隐式转换
│   必须写完整限定名
└─ 对比：普通 enum（非 class）可以直接写 NoCollision
```

### ⑨ `Reset()` 无 const / `IsValid() const`（第 50 / 58 行）

```text
├─ IsValid() const —— 只读判断，不改成员
├─ Reset() 无 const —— 它会改成员（PartHandle = INDEX_NONE）
└─ 两个方法都内联在类体里（没有 .cpp）
```

---

## 三、内部结构全景

```text
LyraCharacterPartTypes.h（77 行代码 / 108 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "GameFramework/Actor.h"（9）★ TSubclassOf<AActor> 需要
├─ #include "LyraCharacterPartTypes.generated.h"（12）★ 必须最后
├─ class UChildActorComponent;（15）★ 未用到
├─ class ULyraPawnComponent_CharacterParts;（17）★ 未用到
├─ struct FLyraCharacterPartList;（20）★ friend 用
├─ ////// 分隔线（22）★ 70 个斜杠
├─ UENUM()（26）★ 空括号
├─ enum class ECharacterCustomizationCollisionMode : uint8（29~36）
├─ ////// 分隔线（38）
├─ USTRUCT(BlueprintType)（42）
├─ struct FLyraCharacterPartHandle（44~73）
│  ├─ GENERATED_BODY()（47）
│  ├─ Reset()（50~54）
│  ├─ IsValid() const（58~62）
│  ├─ private:（65）
│  ├─ UPROPERTY()（67）★ 空括号
│  ├─ int32 PartHandle = INDEX_NONE;（69）
│  └─ friend FLyraCharacterPartList;（72）
├─ ////// 分隔线 + 注释（75~76）
├─ USTRUCT(BlueprintType)（79）
├─ struct FLyraCharacterPart（81~108）
│  ├─ GENERATED_BODY()（84）
│  ├─ PartClass（88~89）
│  ├─ SocketName（93~94）
│  ├─ CollisionMode（98~99）★ 完整限定名默认值
│  └─ AreEquivalentParts（103~106）★ static
└─ };（108）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | `FName`、`TSubclassOf`、`int32`、`INDEX_NONE` | 引擎 | ✅ |
| `GameFramework/Actor.h` | `AActor`（`TSubclassOf<AActor>` 的模板参数需完整定义） | 引擎 | ✅ |
| `FLyraCharacterPartList` | 第 72 行 friend 声明 | 前置声明够（**S17 才建**） | ⚠️ 前置声明 |
| `ULyraPawnComponent_CharacterParts` | 前置声明（未用到） | **S17 才建** | ⚠️ 前置声明 |

> ✅ **本轮可独立编译**（`FLyraCharacterPartList` 只用于 friend 声明，不需完整定义）。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），无 json。
2. ⚠️ **先建目录** `Source\LyraGame\Cosmetics\`。
3. ⚠️ **三条分隔线各 70 个斜杠**（第 22 / 38 / 75 行）。
4. ⚠️ **`friend FLyraCharacterPartList;`** 在 `private:` 区末尾（第 72 行）。
5. ⚠️ **`UPROPERTY()` 空括号**（第 67 行）—— 没有 BlueprintReadOnly。
6. ⚠️ **两个冗余前置声明**（第 15 / 17 行）—— 源项目原文保留。
7. ⚠️ **`AreEquivalentParts` 忽略 CollisionMode**（第 106 行）。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 26 号。

---

## 六、本文件在项目里的位置

```text
现在：一张没人用的「部件点菜单 + 取餐号」
往后：
├─ S17 外观系统：ULyraPawnComponent_CharacterParts 用它
│   （那个组件就是 friend 里的 FLyraCharacterPartList 所在的类）
└─ 组⑥ 依赖链（22 → ... → 28）：
    22 LyraTeamAgentInterface       ✅
    23 LyraCameraAssistInterface    ✅
    24 LyraPenetrationAvoidanceFeeler ✅
    25 LyraCharacterPartTypes       ← 本轮
    26 LyraCosmeticAnimationTypes   ⬜
```

---

**下一步**：第 26 轮 `Source\LyraGame\Cosmetics\LyraCosmeticAnimationTypes.h` + `.cpp`（82 + 35 行，外观动画类型）。