# MovementModeTagMap 与 CustomMovementModeTagMap 是干嘛的

> **针对文件**：`Source\LyraGame\LyraGameplayTags.h` 第 100 / 102 行
> **对应源码**：`E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp` 第 59~73 行
> **实际使用者**：`ALyraCharacter::SetMovementModeTag()`（`LyraCharacter.cpp` 第 405~424 行）

---

## 一、一句话结论

这两张表是**「引擎的移动模式枚举」到「GameplayTag」的翻译字典**。

引擎只会告诉你「我现在是 MOVE_Falling」，而 GAS（技能系统）只会认 GameplayTag。中间必须有个东西把前者翻译成后者 —— 就是这个 TMap。

```text
┌─────────────────────────┐        ┌──────────────────────┐        ┌─────────────────────┐
│  引擎 CharacterMovement  │        │  MovementModeTagMap  │        │  GAS（AbilitySystem）│
│  MovementMode = Falling │───────▶│  (uint8) → (FGameplayTag)│─────▶│  挂着 Movement.Mode.Falling│
└─────────────────────────┘        └──────────────────────┘        └─────────────────────┘
        说"英语"                          翻译字典                          说"标签话"
```

为什么必须翻译？

- 引擎的移动模式是 **UENUM**，只能 C++ 里判断，**蓝图和 GAS 看不见**。
- GameplayTag 是 **数据资产**，蓝图、GE、GA、DataTable、ini 都能引用。
- 想让「下落状态下不能放某个技能」，用标签写一个 `BlockTags` 就行；用枚举写就要写 C++。

---

## 二、MovementModeTagMap 逐行拆

### 2.1 头文件里的声明（你正在看的第 100 行）

```cpp
LYRAGAME_API	extern const TMap<uint8, FGameplayTag> MovementModeTagMap;
```

```text
├─ LYRAGAME_API   导出宏，让别的模块能链接到这个符号（UBT 按模块名自动生成）
├─ extern         这里是"声明"，真正的表在 .cpp 里，只有一份
├─ const          表建好后只读，禁止运行时改
├─ TMap<uint8, FGameplayTag>
│  ├─ Key   = uint8   ← 移动模式的整数值
│  └─ Value = FGameplayTag  ← 对应的标签
└─ MovementModeTagMap   变量名
```

### 2.2 .cpp 里的定义（LyraGameplayTags.cpp 第 59~67 行）

```cpp
const TMap<uint8, FGameplayTag> MovementModeTagMap =
{
	{ MOVE_Walking,    Movement_Mode_Walking    },
	{ MOVE_NavWalking, Movement_Mode_NavWalking },
	{ MOVE_Falling,    Movement_Mode_Falling    },
	{ MOVE_Swimming,   Movement_Mode_Swimming   },
	{ MOVE_Flying,     Movement_Mode_Flying     },
	{ MOVE_Custom,     Movement_Mode_Custom     }
};
```

逐行：

```text
{ MOVE_Walking,    Movement_Mode_Walking    }
  │                │
  │                └─ 右边：第 89 行定义的标签变量，实际标签路径 "Movement.Mode.Walking"
  └─ 左边：EMovementMode 的枚举值，整数值 = 1

{ MOVE_NavWalking, Movement_Mode_NavWalking }   枚举值 2，标签 "Movement.Mode.NavWalking"
{ MOVE_Falling,    Movement_Mode_Falling    }   枚举值 3，标签 "Movement.Mode.Falling"
{ MOVE_Swimming,   Movement_Mode_Swimming   }   枚举值 4，标签 "Movement.Mode.Swimming"
{ MOVE_Flying,     Movement_Mode_Flying     }   枚举值 5，标签 "Movement.Mode.Flying"
{ MOVE_Custom,     Movement_Mode_Custom     }   枚举值 6，标签 "Movement.Mode.Custom"
```

> **为什么 Key 用 uint8 而不是 EMovementMode 本身？**
> `EMovementMode` 是 UENUM，底层是 `int`（4 字节）。直接拿它当 TMap 的 Key 会牵扯 UHT 反射、`GetTypeHash` 特化等一堆麻烦。
> 用 `uint8` 只是「取它的整数值当 Key」，C++ 里枚举能隐式转成整数，所以写 `{ MOVE_Walking, ... }` 完全合法，取值时传 `(uint8)MOVE_Walking` 也一样。

---

## 三、它到底被谁用、怎么用

唯一使用者：`ALyraCharacter::SetMovementModeTag()`（`LyraCharacter.cpp` 第 405 行）

```cpp
void ALyraCharacter::SetMovementModeTag(EMovementMode MovementMode, uint8 CustomMovementMode, bool bTagEnabled)
{
	const FGameplayTag* MovementModeTag = nullptr;
	if (MovementMode == MOVE_Custom)
	{
		MovementModeTag = LyraGameplayTags::CustomMovementModeTagMap.Find(CustomMovementMode);
	}
	else
	{
		MovementModeTag = LyraGameplayTags::MovementModeTagMap.Find(MovementMode);
	}

	if (MovementModeTag && MovementModeTag->IsValid())
	{
		LyraASC->SetLooseGameplayTagCount(*MovementModeTag, (bTagEnabled ? 1 : 0));
	}
}
```

```text
├─ 输入：MovementMode（枚举）、CustomMovementMode（uint8）、bTagEnabled（true=挂上 / false=摘掉）
├─ 第一步：查表
│  ├─ 是 MOVE_Custom → 查 CustomMovementModeTagMap，用 CustomMovementMode 当 Key
│  └─ 其他           → 查 MovementModeTagMap，直接用枚举值当 Key
├─ 第二步：Find 返回 FGameplayTag*（指针，找不到是 nullptr）
└─ 第三步：找到且有效 → SetLooseGameplayTagCount(tag, 1 或 0)
   └─ "Loose" 的意思：不算 GAS 系统自己给的标签，是外部"松散挂上去"的
```

调用它的地方：

```text
ALyraCharacter::OnMovementModeChanged()     第 401~402 行
├─ 先 SetMovementModeTag(旧模式, ..., false)   ← 摘掉旧标签
└─ 再 SetMovementModeTag(新模式, ..., true )   ← 挂上新标签
```

也就是说：**角色每换一次移动状态，ASC 上的 `Movement.Mode.*` 标签就跟着换一次。**

还有一处遍历式使用（`InitializeGameplayTags()` 第 275~289 行）：角色重生时，把表里**所有**标签先清成 0，避免上一个 Pawn 的残留标签带过来。

```cpp
for (const TPair<uint8, FGameplayTag>& TagMapping : LyraGameplayTags::MovementModeTagMap)
{
	if (TagMapping.Value.IsValid())
	{
		LyraASC->SetLooseGameplayTagCount(TagMapping.Value, 0);
	}
}
```

> 这就是为什么需要**遍历整张表**：清场时要知道「总共有哪些可能被挂上的标签」。

---

## 四、CustomMovementModeTagMap 为什么是空的

```cpp
const TMap<uint8, FGameplayTag> CustomMovementModeTagMap =
{
	// Fill these in with your custom modes
};
```

关键在于引擎的设计：

```text
EMovementMode 只有 7 个值：
├─ MOVE_None
├─ MOVE_Walking
├─ MOVE_NavWalking
├─ MOVE_Falling
├─ MOVE_Swimming
├─ MOVE_Flying
└─ MOVE_Custom      ← 只有一个"自定义"槽位
```

`MOVE_Custom` 只是个**槽位**。真正区分「是爬墙还是滑翔还是坐载具」的，是 `UCharacterMovementComponent::CustomMovementMode` 这个 `uint8` 字段 —— 你自己定义 0 = 爬墙、1 = 滑翔、2 = 载具。

所以：

```text
MovementModeTagMap          → Key = EMovementMode 的值（1~6），6 个槽位，固定
CustomMovementModeTagMap    → Key = 你自己定义的 uint8（0,1,2,...），槽位数量由你决定
```

Lyra 官方没有实现任何自定义移动模式，所以这张表**故意留空**，只留一行注释告诉扩展者「往这里填」。

### 4.1 扩展示例（假设你要做爬墙）

```cpp
// 1. 在 .h 里声明标签（第 107~118 行那一组旁边）
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Movement_Mode_WallClimb);

// 2. 在 .cpp 里定义标签
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Movement_Mode_WallClimb, "Movement.Mode.WallClimb", "Wall climbing.");

// 3. 把自定义模式填进空表
const TMap<uint8, FGameplayTag> CustomMovementModeTagMap =
{
	{ 0, Movement_Mode_WallClimb }    // 你自己的 CustomMovementMode == 0 表示爬墙
};

// 4. 让移动组件在进入爬墙时设置 CustomMovementMode = 0
SetMovementMode(MOVE_Custom, 0);
```

一旦这样填好，`SetMovementModeTag()` 里那个 `MOVE_Custom` 分支就会查到 `Movement.Mode.WallClimb`，并挂到 ASC 上。这时你就能在 GE / GA 里用 `Movement.Mode.WallClimb` 写条件了。

### 4.2 那 `Movement_Mode_Custom` 这个标签是干嘛的

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Movement_Mode_Custom, "Movement.Mode.Custom",
	"This is invalid and should be replaced with custom tags.  See LyraGameplayTags::CustomMovementModeTagMap.");
```

注释原文已经说得很直白：**「This is invalid」** —— 它是个**占位符**。

```text
├─ 作用 1：让 MovementModeTagMap 的 6 个枚举值都能查到东西，不留空槽
├─ 作用 2：扩展者一旦真的用了 MOVE_Custom，就该把它替换成自己的标签
└─ 危险点：如果你用了 MOVE_Custom 却没填 CustomMovementModeTagMap，
           角色身上挂的就是这个"无效占位"标签，你的 GE 条件永远匹配不上
```

---

## 五、两张表对照总结

| 项 | `MovementModeTagMap` | `CustomMovementModeTagMap` |
|---|---|---|
| Key 含义 | `EMovementMode` 的整数值 | 你自己定义的 `CustomMovementMode` 值 |
| Key 取值范围 | 1~6（引擎固定） | 0~255（你决定用哪些） |
| Lyra 是否填了 | 填满 6 条 | **空表** |
| 查询时机 | `MovementMode != MOVE_Custom` | `MovementMode == MOVE_Custom` |
| 谁查它 | `SetMovementModeTag()` 第 416 行 | `SetMovementModeTag()` 第 412 行 |
| 扩展需求 | 不需要改 | 加自定义移动模式时必须填 |

---

## 六、常见疑问

**Q1：为什么不直接给每个移动模式写死标签，非要用 TMap？**

因为「移动模式 → 标签」这个映射需要**被遍历**。角色重生清场时要遍历所有可能挂上的标签（第 275 行），写死就变成 6 个 if 分支，且扩展自定义模式时还得改清场代码。用 TMap 后，扩展者只需要往表里加一行，清场逻辑自动覆盖到。

**Q2：Key 是 `uint8`，`MOVE_Walking` 是 `int`，为什么不会编译报错？**

C++ 的枚举可以隐式转成整数，`MOVE_Walking` 的整数值是 1，能安全塞进 `uint8`。反过来 `Find()` 时传枚举也能隐式转。

**Q3：为什么 `extern` 声明写 `const`，定义也写 `const`，两个 `const` 不会冲突吗？**

C++ 规定：`const` 全局变量默认内部链接（每个翻译单元各一份），要让多个 .cpp 共用必须写 `extern`。所以惯例是**头文件 `extern const`、实现文件 `const`** —— 两者合起来才是一个外部链接的常量。

**Q4：`Find()` 返回的是指针，我能不能长期持有？**

不能。`Find()` 返回的是表内元素的地址，表本身是 `const` 全局对象，生命周期够长，但**不要**拿它当"这个标签的有效性证据" —— 要用 `IsValid()` 判断，因为表里可能存的是无效标签（比如那个占位符）。

---

## 七、记这一条就够

> **`MovementModeTagMap` = 引擎移动模式的翻译字典（固定 6 条）；`CustomMovementModeTagMap` = 自定义移动模式的翻译字典（默认空，扩展时填）。**
> 两者的唯一用途，都是让 `SetMovementModeTag()` 能查出标签，再通过 `SetLooseGameplayTagCount()` 挂到 ASC 上，最终让 GAS 能用标签判断「角色现在是什么移动状态」。