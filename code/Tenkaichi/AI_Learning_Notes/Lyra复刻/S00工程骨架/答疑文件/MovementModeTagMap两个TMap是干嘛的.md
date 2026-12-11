# MovementModeTagMap / CustomMovementModeTagMap 两个 TMap 是干嘛的

> 疑问来源：`Source\LyraGame\LyraGameplayTags.h:98-102`
> ```cpp
> // 下面这两个 TMap 把「移动模式枚举」映射成「移动模式标签」
> // 定义在 .cpp（第 12 轮），这里只声明；Key 用 uint8 是因为 TMap 要求可哈希，直接拿 UENUM 当 Key 会牵扯 UHT
> LYRAGAME_API	extern const TMap<uint8, FGameplayTag> MovementModeTagMap;
> // 自定义移动模式映射；Lyra 留空，给扩展者自己填
> LYRAGAME_API	extern const TMap<uint8, FGameplayTag> CustomMovementModeTagMap;
> ```
>
> **结论先行**：这是两张**「移动模式编号 → GameplayTag」的查找表**。角色切换移动模式（走/跑/跳/游泳/飞）时，引擎给的是数字枚举 `EMovementMode`，而 GAS 里用的是标签 `FGameplayTag`；这两张表就是**把数字翻译成标签**的字典。GAS 的技能、属性、UI 靠标签判断状态，所以要这一层转换。

---

## 一、为什么需要这张表（问题背景）

引擎里角色的移动模式是一个枚举（`EngineTypes.h:889-919`）：

```cpp
/** 角色移动模式 */
UENUM(BlueprintType)
enum EMovementMode : int
{
	MOVE_None,        // 无（禁用移动）
	MOVE_Walking,     // 在地表行走
	MOVE_NavWalking,  // 在导航网格上简化行走
	MOVE_Falling,     // 下落（跳跃/走下边缘）
	MOVE_Swimming,    // 游泳
	MOVE_Flying,      // 飞行
	MOVE_Custom,      // 用户自定义模式（可含多个子模式）
	MOVE_MAX,         // 隐藏
};
```

而 GAS（GameplayAbilitySystem）的世界里不用枚举，用**标签** `FGameplayTag`（如 `Movement.Mode.Walking`）。原因：标签是字符串层级结构，能匹配父子、能配表、能网络复制、能被技能条件查询。

于是出现一个断层：

```
CharacterMovementComponent.MovementMode = MOVE_Falling   （数字枚举）
                    ↓ 需要翻译
GAS 里要有标签 Movement.Mode.Falling                    （FGameplayTag）
```

**这张 TMap 就是那个翻译器。**

---

## 二、表的真实样子（Lyra 原文 `.cpp:58-73`）

`MovementModeTagMap` 是填好的：

```cpp
// 引擎自带的移动模式
const TMap<uint8, FGameplayTag> MovementModeTagMap =
{
	{ MOVE_Walking,    Movement_Mode_Walking },
	{ MOVE_NavWalking, Movement_Mode_NavWalking },
	{ MOVE_Falling,    Movement_Mode_Falling },
	{ MOVE_Swimming,   Movement_Mode_Swimming },
	{ MOVE_Flying,     Movement_Mode_Flying },
	{ MOVE_Custom,     Movement_Mode_Custom }
};
```

`CustomMovementModeTagMap` **故意留空**：

```cpp
// 自定义移动模式（留给扩展者填）
const TMap<uint8, FGameplayTag> CustomMovementModeTagMap =
{
	// 在这里填入你自己的自定义模式
};
```

对应关系一览：

| Key（枚举值） | Value（标签变量） | 标签字符串 |
|---|---|---|
| `MOVE_Walking` | `Movement_Mode_Walking` | `Movement.Mode.Walking` |
| `MOVE_NavWalking` | `Movement_Mode_NavWalking` | `Movement.Mode.NavWalking` |
| `MOVE_Falling` | `Movement_Mode_Falling` | `Movement.Mode.Falling` |
| `MOVE_Swimming` | `Movement_Mode_Swimming` | `Movement.Mode.Swimming` |
| `MOVE_Flying` | `Movement_Mode_Flying` | `Movement.Mode.Flying` |
| `MOVE_Custom` | `Movement_Mode_Custom` | `Movement.Mode.Custom`（占位，见第五节） |

> 注意 `MOVE_None` 和 `MOVE_MAX` **不在表里**——不需要给标签的状态就不放。

---

## 三、谁在用这两张表（真实调用点）

使用处全在 `LyraCharacter.cpp`：

### 3.1 切换移动模式时打标签（`LyraCharacter.cpp:401-424`）

```cpp
// 先把旧模式的标签关掉，再给新模式打上标签
SetMovementModeTag(PrevMovementMode, PreviousCustomMode, false);
SetMovementModeTag(LyraMoveComp->MovementMode, LyraMoveComp->CustomMovementMode, true);

void ALyraCharacter::SetMovementModeTag(EMovementMode MovementMode, uint8 CustomMovementMode, bool bTagEnabled)
{
	if (ULyraAbilitySystemComponent* LyraASC = GetLyraAbilitySystemComponent())
	{
		const FGameplayTag* MovementModeTag = nullptr;
		if (MovementMode == MOVE_Custom)
		{
			// 自定义模式 → 查第二张表
			MovementModeTag = LyraGameplayTags::CustomMovementModeTagMap.Find(CustomMovementMode);
		}
		else
		{
			// 引擎自带模式 → 查第一张表
			MovementModeTag = LyraGameplayTags::MovementModeTagMap.Find(MovementMode);
		}

		if (MovementModeTag && MovementModeTag->IsValid())
		{
			// 把标签计数设为 1（有）或 0（无）
			LyraASC->SetLooseGameplayTagCount(*MovementModeTag, (bTagEnabled ? 1 : 0));
		}
	}
}
```

流程：

```
角色移动模式变化
   ↓ 是 MOVE_Custom 吗？
   ├─ 是 → 查 CustomMovementModeTagMap[自定义子模式号]
   └─ 否 → 查 MovementModeTagMap[MOVE_xxx]
   ↓ 拿到 FGameplayTag
SetLooseGameplayTagCount(标签, 1)   ← 给 ASC 打上这个标签
SetLooseGameplayTagCount(标签, 0)   ← 旧模式标签移除
```

**关键**：`MOVE_Custom` 只是一个大类，下面还有 `CustomMovementMode`（0~255）表示具体子模式，所以要**两张表**分开查。

### 3.2 初始化时清空旧标签（`LyraCharacter.cpp:270-292`）

```cpp
// 清掉上一个 Pawn 可能残留在 ASC 上的标签
for (const TPair<uint8, FGameplayTag>& TagMapping : LyraGameplayTags::MovementModeTagMap)
{
	LyraASC->SetLooseGameplayTagCount(TagMapping.Value, 0);
}
for (const TPair<uint8, FGameplayTag>& TagMapping : LyraGameplayTags::CustomMovementModeTagMap)
{
	LyraASC->SetLooseGameplayTagCount(TagMapping.Value, 0);
}
```

角色被替换（Possess 新 Pawn）时，遍历两张表把所有移动标签计数归零，避免旧角色状态残留。

---

## 四、为什么 `TMap<uint8, FGameplayTag>` 这样写

### 4.1 `extern const` —— 头文件只声明，定义在 `.cpp`

```cpp
LYRAGAME_API extern const TMap<uint8, FGameplayTag> MovementModeTagMap;
```

| 关键字 | 作用 |
|---|---|
| `extern` | 声明「这个变量在别处定义」，本文件不分配内存。**多个 .cpp include 这个 .h 不会重复定义** |
| `const` | 全局只读，谁都不能改表内容 |
| `LYRAGAME_API` | 导出宏，让别的模块（`LyraEditor` 等）能链接到这个符号 |

**你的工程目前只有 `.h`，没有 `LyraGameplayTags.cpp`**（我查过 `Source\LyraGame\` 下不存在）。讲义注释说"定义在 .cpp（第 12 轮）"——现在只声明不用没问题，但**一旦有代码调用 `MovementModeTagMap` 而 `.cpp` 还没写，链接会报 unresolved external symbol**。这是正常的阶段性状态，别慌。

### 4.2 Key 为什么是 `uint8` 而不是 `EMovementMode`

Lyra 选 `uint8` 的理由：

1. **`EMovementMode` 底层是 `int`**（`EngineTypes.h:891` `enum EMovementMode : int`），占 4 字节；`uint8` 占 1 字节，表更省。
2. **`TMap` 要求 Key 可哈希**。用原生整数类型最省事，引擎对整数有现成的 `GetTypeHash`。
3. **第二张表根本不是 `EMovementMode`**：`CustomMovementMode` 的类型就是 `uint8`（见 `LyraCharacter.cpp:405` 函数签名），是 0~255 的自定义子模式编号。两张表用同一种 Key 类型，代码可以统一写 `TPair<uint8, FGameplayTag>`。
4. **避开 UHT 复杂化**：你文件注释里说的"直接拿 UENUM 当 Key 会牵扯 UHT"指的是——`UENUM` 参与反射，用作 `TMap` Key 在头文件里声明时可能触发 UHT 对模板实例化的处理麻烦；用 `uint8` 是纯 C++ 类型，干干净净。

> 实际查证：`MOVE_Walking` 等枚举值能隐式转换成 `uint8` 当 Key（`LyraGameplayTags.cpp:61-66` 就是直接 `{ MOVE_Walking, ... }`），C++ 枚举到整型是隐式转换。

### 4.3 Value 为什么是 `FGameplayTag` 不是字符串

`FGameplayTag` 是 GAS 的标签类型，有层级、能比较、能复制、能配表。字符串只是它的显示形式（如 `Movement.Mode.Falling`），不能直接拿来当技能条件。

---

## 五、`Movement_Mode_*` 这些变量从哪来（标签声明）

这两个表引用的 `Movement_Mode_Walking` 等，是紧挨着的 `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 声明（你文件 `:104-114`）：

```cpp
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Movement_Mode_Walking);
```

配套的 `.cpp` 定义（Lyra 原文 `LyraGameplayTags.cpp:49-56`）：

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Movement_Mode_Walking, "Movement.Mode.Walking", "默认的角色移动标签");
```

**原生标签（Native Gameplay Tag）机制**：

- `.h` 用 `UE_DECLARE_GAMEPLAY_TAG_EXTERN(变量名)` 声明一个外部引用
- `.cpp` 用 `UE_DEFINE_GAMEPLAY_TAG_COMMENT(变量名, "标签字符串", "注释")` 真正定义
- 两个宏都来自 `NativeGameplayTags.h`（你文件第 5 行 include 的那个）

`Movement_Mode_Custom` 的注释原文（已译）：「这是无效的，应该替换为你自己的标签。参见 LyraGameplayTags::CustomMovementModeTagMap。」——**它是占位符**，提醒扩展者：如果你加了自定义移动模式，要自己填 `CustomMovementModeTagMap` 并把占位标签换成真实标签。

---

## 六、为什么要两张表（不能合并吗）

| | `MovementModeTagMap` | `CustomMovementModeTagMap` |
|---|---|---|
| 查表条件 | `MovementMode != MOVE_Custom` | `MovementMode == MOVE_Custom` |
| Key | 引擎枚举 `MOVE_Walking` 等（0~6） | 用户自定义子模式号（0~255） |
| 谁填的 | Epic（引擎自带模式） | **项目自己填**（Lyra 留空） |
| 内容 | 6 项，固定 | 默认 0 项 |

**Key 的命名空间不同**：引擎模式编号 1=Walking，自定义子模式 1 可能是"滑铲"——如果用一张表会冲突。分两张表，同名数字各管各的域。调用处先判断是不是 `MOVE_Custom` 再选表（`LyraCharacter.cpp:410-417`），逻辑很干净。

---

## 七、几个要记住的点

1. **本质**：两张「数字 → GameplayTag」的字典，把引擎的 `EMovementMode` 翻译成 GAS 能用的标签。
2. **为啥要翻译**：GAS 用标签（层级/可复制/可配表），引擎用枚举（数字），需要一层转换。
3. **两张表的原因**：`MOVE_Custom` 下面还有 `uint8 CustomMovementMode` 子模式，Key 的命名空间不同，分开查避免冲突。
4. **`extern const`**：头文件声明、`.cpp` 定义；只读、只定义一次；`LYRAGAME_API` 供跨模块链接。
5. **Key 用 `uint8`**：省空间、可哈希、匹配 `CustomMovementMode` 类型、避开 UHT 复杂度。
6. **你现在的状态**：只有 `.h`，`.cpp` 未写（第 12 轮才写）；现在不用不会出错，调用就会链接失败——阶段性正常。
7. **`Movement_Mode_Custom` 是占位标签**：扩展项目时自己填 `CustomMovementModeTagMap` 并替换它。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraGameplayTags.h:98-102`（疑问处）、`:104-114`（标签声明）

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\LyraGameplayTags.h:49-59`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp:48-73`（两张表定义）、`:75-97`（FindTagByString）
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Character\LyraCharacter.cpp:270-292,401-424`（两处使用）

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\Engine\Classes\Engine\EngineTypes.h:889-919` —— `EMovementMode` 枚举定义
