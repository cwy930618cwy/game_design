# 12 — `Source/LyraGame/LyraGameplayTags.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp`（**99 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraGameplayTags.cpp`
> **⚠️ 本节不能独立编译** —— 依赖 `GameplayTagsManager.h`（引擎 `GameplayTags` 模块，`LyraGame.Build.cs:54` 已声明）和上一轮的 `LyraGameplayTags.h`；模块整体仍要等 S01~S05 插件就位。

---

## 一、这个文件解决什么问题（为什么）

### 场景：头文件只「声明」，标签得有人「造出来」

上一轮 `LyraGameplayTags.h` 里 35 个标签全是：

```cpp
LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Death);
// 展开后 = extern FNativeGameplayTag Status_Death;
```

`extern` 的意思是「这个变量存在，但定义在别处」。**如果只写 `.h` 不写 `.cpp`，链接期就会报 `unresolved external symbol`** —— 就像你在合同上写了「甲方签字」，但甲方根本没签。

这个 `.cpp` 就是「甲方签字」的地方：

1. **35 个 `UE_DEFINE_GAMEPLAY_TAG_COMMENT`** —— 真正创建 `FNativeGameplayTag` 对象，把 `"Status.Death"` 这种字符串标签在模块加载时注册进 `UGameplayTagsManager`。
2. **2 个 `TMap` 定义** —— `MovementModeTagMap` / `CustomMovementModeTagMap`，把 `EMovementMode` 枚举值映射到标签。
3. **`FindTagByString` 实现** —— 上一轮只声明了，这里给函数体。

🔑 **一句话比喻**：`.h` 是「通讯录上写了这些人的名字和分机号」，`.cpp` 是「真的把这些人招进公司、分好工位」。名字写在纸上（`extern`）公司里没人，电话打过去没人接（链接报错）。

### 核心机制：`UE_DEFINE_GAMEPLAY_TAG_COMMENT` 干了三件事

展开后是：

```cpp
FNativeGameplayTag Status_Death(UE_PLUGIN_NAME, UE_MODULE_NAME, "Status.Death", TEXT("Target has the death status."), ENativeGameplayTagToken::PRIVATE_USE_MACRO_INSTEAD);
```

| 参数 | 值 | 作用 |
|---|---|---|
| 参数 1 `UE_PLUGIN_NAME` | 编译期宏，本模块不在插件里 → 空 | 记录「哪个插件注册的」 |
| 参数 2 `UE_MODULE_NAME` | `LyraGame` | 记录「哪个模块注册的」 |
| 参数 3 `"Status.Death"` | **标签路径字符串** | 真正的标签名，点号分层 |
| 参数 4 `TEXT("...")` | **英文说明文本** | 编辑器 `Project Settings > GameplayTags` 里显示的开发者备注 |
| 参数 5 `ENativeGameplayTagToken::...` | 固定值 | 防止有人在 `.h` 里误用的「钥匙」 |

三件事：
1. **静态构造**：模块加载时（`FNativeGameplayTag` 的构造函数）自动向 `UGameplayTagsManager` 注册 `Status.Death`。
2. **绑定变量**：把注册后的 `FGameplayTag` 存进 `Status_Death` 这个变量里，C++ 里直接用。
3. **自动注销**：模块卸载时 `~FNativeGameplayTag()` 自动注销，不会残留。

> ⚠️ **`static_assert(HasFileExtension(__FILE__), ...)`** —— 宏里自带这个断言，**只允许在 `.cpp` 里用**。你在 `.h` 里写 `UE_DEFINE_GAMEPLAY_TAG_COMMENT` 会直接编译失败，并提示「请改用 `UE_DECLARE_GAMEPLAY_TAG_EXTERN`」。

### 为什么 `TMap<uint8, FGameplayTag>` 要写在 `.cpp`

`.h` 里是 `extern const TMap<...> MovementModeTagMap;`（只声明）。真正的初始化列表写在 `.cpp`：

```cpp
const TMap<uint8, FGameplayTag> MovementModeTagMap =
{
    { MOVE_Walking, Movement_Mode_Walking },
    ...
};
```

**为什么不在 `.h`**：头文件会被多个 `.cpp` include，如果 `TMap` 的定义写在头里 → 每个 `.cpp` 各有一份副本 → 违反 ODR（单一定义规则）→ 链接报错「重复定义」。所以「声明在 `.h`、定义在 `.cpp`」是 C++ 的硬规则。

**为什么 Key 是 `uint8` 而不是 `EMovementMode`**：
```cpp
MOVE_Walking = 1, MOVE_NavWalking = 2, MOVE_Falling = 3, MOVE_Swimming = 4, MOVE_Flying = 5, MOVE_Custom = 6
```
`EMovementMode` 是 `UENUM`，底层就是 `uint8`。用 `uint8` 当 Key 就不必让 UHT 参与，运行时用 `(uint8)MovementMode` 强转查表即可。

### `FindTagByString` 的两种查询模式

| 模式 | `bMatchPartialString` | 行为 |
|---|---|---|
| 精确 | `false`（默认） | `RequestGameplayTag(FName("Status.Death"))` → 有就返回，没有返回**空标签** |
| 部分匹配兜底 | `true` | 精确失败后再遍历**全部标签**，找到第一个「名字里包含该字符串」的就返回，并打 `Display` 日志告知「我做的是模糊匹配」 |

**典型用途**：控制台命令 / 作弊指令里用户手打标签名（`godmode` 而不是 `Cheat.GodMode`），用 `true` 兜底能容错。

---

## 二、内部结构全景

```
LyraGameplayTags.cpp（99 行）
├─ 版权注释（1）                                        // 中文
├─ #include "LyraGameplayTags.h"（3）                    // 自己的头（35 个 extern 声明）
├─ #include "Engine/EngineTypes.h"（5）                  // EMovementMode / MOVE_Walking 等枚举
├─ #include "GameplayTagsManager.h"（6）                 // UGameplayTagsManager（FindTagByString 用）
├─ #include "LyraLogChannels.h"（7）                     // LogLyra（模糊匹配时打日志）
└─ namespace LyraGameplayTags（9~98）
   ├─ 35 个 UE_DEFINE_GAMEPLAY_TAG_COMMENT（11~56）
   │  ├─ Ability 激活失败 7（11~17）
   │  ├─ Ability 行为 1（19）
   │  ├─ Input 5（21~25）
   │  ├─ InitState 4（27~30）
   │  ├─ GameplayEvent 3（32~34）
   │  ├─ SetByCaller 2（36~37）
   │  ├─ Cheat 2（39~40）
   │  ├─ Status 5（42~46）
   │  └─ Movement 6（49~56，中间 48 行有注释、55 行有注释）
   ├─ MovementModeTagMap 定义（59~67）                   // 6 条映射
   ├─ CustomMovementModeTagMap 定义（70~73）             // 空表（只有一条注释）
   └─ FindTagByString 实现（75~97）                      // 精确查 + 部分匹配兜底
```

> ⚠️ **源码第 47 行是一行「Tab + 空格」的空白行**（`Status_Death_Dead` 之后）。敲的时候**直接留空行**即可。

---

## 三、依赖分析

| 文件 | 依赖工程内类？ | 能否独立编译 | 需挂起？ |
|---|---|---|---|
| `LyraGameplayTags.cpp` | ✅ 依赖同工程的 `LyraGameplayTags.h`、`LyraLogChannels.h` | ⚠️ 两个头都在了，语法上可以；模块整体等 S05 | 编译验收放到 S05 末 |

**关键依赖表**

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `LyraGameplayTags.h` | 35 个 `extern FNativeGameplayTag` 声明 + 2 个 `extern TMap` | 第 11 轮已写 |
| `Engine/EngineTypes.h` | `EMovementMode` / `MOVE_Walking` / `MOVE_NavWalking` / `MOVE_Falling` / `MOVE_Swimming` / `MOVE_Flying` / `MOVE_Custom` | `Engine\Source\Runtime\Engine\Classes\Engine\EngineTypes.h` |
| `GameplayTagsManager.h` | `UGameplayTagsManager::Get()` / `RequestGameplayTag()` / `RequestAllGameplayTags()` | `Engine\Source\Runtime\GameplayTags\Public\GameplayTagsManager.h` |
| `LyraLogChannels.h` | `LogLyra` 频道（第 9 轮已写）；模糊匹配成功时打 `Display` 日志 | 第 09 轮已写 |
| `FName` / `TEXT()` | 标签名包装、字符串字面量 | `Core` |

> ⚠️ **`#include "Engine/EngineTypes.h"` 是本轮唯一新增的引擎头**。没有它，`MOVE_Walking` 这些枚举值找不到 → 第 61~66 行 6 条映射全部报「未定义标识符」。

---

## 四、怎么教（推进节奏）

1. 本轮只教这一个文件：**两件套 = 本总 md + `12_LyraGameplayTags.cpp复制文件.md`**。
2. 你新建文件 `Source\LyraGame\LyraGameplayTags.cpp`，注释行不抄。
3. 敲完说「下一步」→ 剔注释逐字比对 → 通过后 **S00 工程骨架到此结束**，我发「S00 编译里程碑检查单」。
4. **本轮敲完仍然不能编译** —— `LyraGame` 模块的插件依赖要等 S01~S05。

---

## 五、预期现象（不是错误）

| 现象 | 原因 | 什么时候好 |
|---|---|---|
| `MOVE_Walking` 标红 | `EngineTypes.h` 没被解析（模块没编过） | S05 末 |
| `UGameplayTagsManager` 标红 | 同上 | S05 末 |
| `UE_DEFINE_GAMEPLAY_TAG_COMMENT` 报「只能在 .cpp 用」 | 用错文件了 —— 这是断言在正常工作，别改成 `.h` | — |
| 编辑器里标签列表为空 | 编译没过 / 模块没加载 | S05 末编译成功后可见 |

---

**下一步**：S00 收尾 → 发「S00 编译里程碑检查单」（12 轮全清单 + Config 5 项 + 预期报错对照表），然后进 S01 插件①（`AsyncMixin` 4 个文件 + `ModularGameplayActors` 16 个文件）。