# UE_DECLARE_GAMEPLAY_TAG_EXTERN 是干嘛的（有他没他的写法对比）

> 疑问来源：`LyraNotificationMessage.h:15-18`
> ```cpp
> // 声明一个原生标签；★ 本文件只声明，定义在 .cpp 第 11 行
> // ★ LYRAGAME_API 在宏前面，导出的是「全局标签变量」而非类或函数
> // ★ 宏名 = TAG_ + 路径用下划线（Lyra.AddNotification.Message）
> LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_AddNotification_Message);
> ```
>
> **结论先行**：这行只是**声明一个全局变量**——"有个叫 `TAG_Lyra_AddNotification_Message` 的标签变量，定义在别的 .cpp 里"。展开就是：
> ```cpp
> extern FNativeGameplayTag TAG_Lyra_AddNotification_Message;
> ```
> 有了它，**别的 .cpp / 别的模块**才能用这个标签；没有它，标签只能在定义它的那个 .cpp 内部用。

---

## 一、先看清全貌：.h 声明 + .cpp 定义

这是一个**跨文件共享标签**的标准配对（你项目里的真实代码）：

| 文件 | 行号 | 代码 | 作用 |
|---|---|---|---|
| `LyraNotificationMessage.h` | 18 | `LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_AddNotification_Message);` | **声明**：告诉别人"有这么个变量" |
| `LyraNotificationMessage.cpp` | 11 | `UE_DEFINE_GAMEPLAY_TAG(TAG_Lyra_AddNotification_Message, "Lyra.AddNotification.Message");` | **定义**：真正创建变量，绑定标签路径 |

引擎宏定义（`NativeGameplayTags.h:31,41`）：

```cpp
// 声明一个在 .cpp 中用 UE_DEFINE_GAMEPLAY_TAG 定义的原生标签
// 让其他模块或代码能使用这个标签变量
#define UE_DECLARE_GAMEPLAY_TAG_EXTERN(TagName) extern FNativeGameplayTag TagName;

// 定义一个原生标签（无注释版）
#define UE_DEFINE_GAMEPLAY_TAG(TagName, Tag) \
	FNativeGameplayTag TagName(UE_PLUGIN_NAME, UE_MODULE_NAME, Tag, TEXT(""), ...);
```

---

## 二、有他 vs 没他：两种写法对比

### 2.1 有这行声明（能跨文件/跨模块用）

**头文件**（你现在的写法）：

```cpp
// 导出标签变量，全工程可见
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_AddNotification_Message);
```

**别的 .cpp 里就能这样用**：

```cpp
// 别的 .cpp（甚至别的模块）include 这个头文件后：
#include "Messages/LyraNotificationMessage.h"

void SomeFunction()
{
	// 直接用这个变量当 FGameplayTag
	FGameplayTag ContainerTag = TAG_Lyra_AddNotification_Message;

	// 或拿它去查/比/投递消息
	if (InTag == TAG_Lyra_AddNotification_Message)
	{
		// 这是"添加通知消息"的标签
	}
}
```

### 2.2 没有这行声明（只能在定义的 .cpp 内用）

假如头文件里**删掉**第 18 行，只在 `.cpp` 里写：

```cpp
// .cpp
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Lyra_AddNotification_Message, "Lyra.AddNotification.Message");
```

（`UE_DEFINE_GAMEPLAY_TAG_STATIC` 是引擎提供的"仅本 .cpp 可见"版本，`NativeGameplayTags.h:46`）

那么**别的 .cpp 想用就会编译报错**：

```cpp
// 别的 .cpp
#include "Messages/LyraNotificationMessage.h"

void SomeFunction()
{
	FGameplayTag Tag = TAG_Lyra_AddNotification_Message;  // ❌ 编译错误：未声明的标识符
}
```

**报错原因**：编译器在别的 .cpp 里从没见过这个名字——头文件没告诉它这个变量存在。

### 2.3 还有一种"半有"的情况

如果你在 `.cpp` 里定义，但头文件**忘记**加声明：

```cpp
// .cpp 定义了（非 STATIC 版）
UE_DEFINE_GAMEPLAY_TAG(TAG_Lyra_AddNotification_Message, "Lyra.AddNotification.Message");
```

```cpp
// .h 里没有 extern 声明 —— 别的 .cpp 照样用不了
```

**结果**：`.cpp` 内部能用，但别的 .cpp include 头文件后**还是编译失败**。所以想共享就必须头文件有 `UE_DECLARE_GAMEPLAY_TAG_EXTERN`。

---

## 三、对照表

| 场景 | 头文件写 `UE_DECLARE_..._EXTERN` | .cpp 写什么 | 别的 .cpp 能用吗 |
|---|---|---|---|
| **你的写法**（跨模块共享） | ✅ 有 + `LYRAGAME_API` 导出 | `UE_DEFINE_GAMEPLAY_TAG` | ✅ 能，全工程可见 |
| 仅本文件用 | ❌ 不需要 | `UE_DEFINE_GAMEPLAY_TAG_STATIC` | ❌ 不能（也没打算） |
| 头文件忘了声明 | ❌ 没有 | `UE_DEFINE_GAMEPLAY_TAG` | ❌ 编译报错 |
| 头文件声明了但 .cpp 忘了定义 | ✅ 有 | ❌ 没写 | ❌ 链接报错（unresolved external） |

**关键**：`extern` 声明和定义**必须配对**，缺一个都不行。

---

## 四、为什么需要"全局变量"这一步（回顾之前答疑）

你之前问过 `UE_DEFINE_GAMEPLAY_TAG_COMMENT`（在 `LyraGameplayTags.cpp`）——那是**定义**标签。现在这个是**声明**，两者是同一套机制的上下半场：

```
.h   UE_DECLARE_GAMEPLAY_TAG_EXTERN(X)   ← 声明"有 X 这个全局变量"（本行）
.cpp UE_DEFINE_GAMEPLAY_TAG(X, "路径")   ← 定义 X，构造时自动注册进标签管理器
   ↓
结果：全工程都能用 X 这个变量名，等价于字符串 "Lyra.AddNotification.Message"
```

和之前讲过的 `extern` 原理完全一样（防止多份实例）：

- 头文件被 100 个 .cpp include → 如果头文件里直接定义，会有 100 份变量 → 链接冲突
- `extern` 只说"变量在别处"，全工程唯一实体在 `.cpp`

---

## 五、三个细节解释（你文件里的注释）

### 5.1 `LYRAGAME_API` 为什么放在宏前面

```cpp
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_AddNotification_Message);
```

展开后：

```cpp
LYRAGAME_API extern FNativeGameplayTag TAG_Lyra_AddNotification_Message;
```

`LYRAGAME_API` 是模块导出宏——**让别的模块**（不只是 LyraGame 内部）能链接到这个变量。如果只在模块内部用，可以不加；但 Lyra 加了，方便其他模块（如 UI 模块）使用这个标签。

### 5.2 宏名为什么是 `TAG_Lyra_AddNotification_Message`

命名约定：`TAG_` 前缀 + 标签路径的**点号换成下划线**。

| 标签路径 | 变量名 |
|---|---|
| `Lyra.AddNotification.Message` | `TAG_Lyra_AddNotification_Message` |
| `Ability.ActivateFail.IsDead` | `TAG_Ability_ActivateFail_IsDead`（之前讲过的） |

这不是强制规则，是 Lyra 的命名习惯，方便一眼看出变量对应哪个标签。

### 5.3 这个标签是干嘛的

标签路径 `Lyra.AddNotification.Message` —— 从名字看是"**添加通知消息**"这个事件/动作的类型标签。

配合下面的 `FLyraNotificationMessage` 结构体（一条通知消息：目标频道、目标玩家、文字、附带标签、图标），这个标签大概率用于消息系统里标记"这是一条添加通知的消息"——比如通过 GameplayMessageSubsystem 投递时，用这个标签作为**频道（Channel）**。

> 注：在 Lyra 5.6 的 C++ 源码里，这个标签只被定义，没有 C++ 调用点——它可能被蓝图层或还没复刻到的系统使用。但你照抄定义和声明即可，将来用到时直接用变量名。

---

## 六、几个要记住的点

1. **本质**：`UE_DECLARE_GAMEPLAY_TAG_EXTERN(X)` = `extern FNativeGameplayTag X;`——声明一个全局标签变量。
2. **为什么需要**：让别的 .cpp / 别的模块能引用这个标签；没有它只能在定义的 .cpp 内用。
3. **必须配对**：头文件声明 + .cpp 定义（`UE_DEFINE_GAMEPLAY_TAG`），缺一个编译/链接报错。
4. **`LYRAGAME_API`**：导出变量给别的模块链接用。
5. **命名习惯**：`TAG_` + 路径点号换下划线。
6. **和之前答疑的关系**：`UE_DEFINE_GAMEPLAY_TAG_COMMENT` 是"定义"，这个是"声明"——同一机制的上下半场。
7. **用起来**：`FGameplayTag Tag = TAG_Lyra_AddNotification_Message;`，隐式转换成 `FGameplayTag`。

---

## 依据清单

**你的文件**
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\LyraNotificationMessage.h:15-18`（疑问处）、`:28-58`（配套的消息结构体）
- 同目录 `LyraNotificationMessage.cpp:11`（定义处，待你复刻）

**Lyra 真实源码**
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Messages\LyraNotificationMessage.h:11`
- `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\Messages\LyraNotificationMessage.cpp:8`

**引擎源码（5.4，与项目关联版本一致）**
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\GameplayTags\Public\NativeGameplayTags.h:28-46` —— 四个宏定义（DECLARE / DEFINE / DEFINE_COMMENT / DEFINE_STATIC）与注释
