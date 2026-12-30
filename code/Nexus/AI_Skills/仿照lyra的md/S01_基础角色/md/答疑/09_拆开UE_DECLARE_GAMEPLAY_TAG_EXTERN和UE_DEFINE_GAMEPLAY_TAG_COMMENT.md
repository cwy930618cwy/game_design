# 第 08、09 课答疑 · 拆开 UE_DECLARE_GAMEPLAY_TAG_EXTERN 和 UE_DEFINE_GAMEPLAY_TAG_COMMENT

[第 08 课 · 声明](../从零开始/08_角色代码怎么认出移动输入_LyraGameplayTags.h.md) · [第 09 课 · 定义](../从零开始/09_InputTag_Move怎么对应到InputTag.Move_LyraGameplayTags.cpp.md) · [学习目录](../../../00_学习目录.md)

**两行代码说的是同一个变量。** `.h` 让其他文件知道有个变量叫 `InputTag_Move`。`.cpp` 创建这个变量，让它代表标签 `InputTag.Move`。UE 在创建对象时登记标签。

| 你写的宏 | 点击打开本机 UE 5.6 源码 | 展开后主要做什么 |
| --- | --- | --- |
| `UE_DECLARE_GAMEPLAY_TAG_EXTERN` | [NativeGameplayTags.h 第 31 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Public/NativeGameplayTags.h#L31) | 用 `extern` 声明一个变量 |
| `UE_DEFINE_GAMEPLAY_TAG_COMMENT` | [同一个文件第 36 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Public/NativeGameplayTags.h#L36) | 定义变量，传入标签名和说明，并检查文件扩展名 |

在代码编辑器里也可以打开下面这个文件，按 **Ctrl + G**，输入 `31` 或 `36`。

```text
D:\ue5\Epic Games\UE_5.6\Engine\Source\Runtime\GameplayTags\Public\NativeGameplayTags.h
```

> **手写练习已修正。** [你的 LyraGameplayTags.cpp](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.cpp) 已去掉首尾的 Markdown 代码块标记，七个标签定义都能和头文件对上。下面的展开示例只用来阅读，不用再贴进源码。

## 1. 先看你写的两行

```cpp
// 你的 LyraGameplayTags.h 第 25 行。告诉其他文件变量叫什么。
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);

// 你的 LyraGameplayTags.cpp 中的移动标签。给同一个变量提供定义。
UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Move, "InputTag.Move", "平面移动");
```

两处都写在 `namespace LyraGameplayTags` 里面，所以变量的完整名字叫 `LyraGameplayTags::InputTag_Move`。

把下面这张图当作阅读顺序。上面两条线指向同一个对象。

```text
.h    DECLARE(InputTag_Move) ── 声明 ──┐
                                      ├── LyraGameplayTags::InputTag_Move
.cpp  DEFINE(InputTag_Move, …) ─ 定义 ──┘       │
                                              ├─ 内部标签   InputTag.Move
                                              └─ 编辑说明   平面移动
```

图里的 `DECLARE` 和 `DEFINE` 是上面两个宏的简称。先把宏当作一段会被替换的代码。预处理器在编译前展开它们。**第一个宏不会调用第二个宏。** 其他 `.cpp` 包含头文件后能看到声明，链接时，它们对这个变量的引用会指向同一份定义。

## 2. 把第一个宏拆成普通 C++

### 第 31 行的源码

```cpp
// 声明一个在 .cpp 中定义的原生标签变量，供其他代码或模块使用。
#define UE_DECLARE_GAMEPLAY_TAG_EXTERN(TagName) extern FNativeGameplayTag TagName;
```

`#define` 表示定义宏。括号里的 `TagName` 是占位符。你传入 `InputTag_Move`，预处理器就把右边的 `TagName` 替换成它。

```cpp
// 第一步，先看你写的宏，暂时把前面的 LYRAGAME_API 放在一旁。
UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);

// 第二步，展开这个宏。上面那行就变成了下面这行。
extern FNativeGameplayTag InputTag_Move;

// 第三步，放回你原来写在宏外面的 LYRAGAME_API。
LYRAGAME_API extern FNativeGameplayTag InputTag_Move;
```

上面是同一行的三种读法。为了读起来方便，省略了宏末尾与调用处重复的分号。

| 这一段 | 在说什么 |
| --- | --- |
| `InputTag_Move` | 变量名。其他文件可以用这个名字引用它。 |
| `FNativeGameplayTag` | 变量的类型。UE 用这种对象保存原生标签，并在构造时处理登记。 |
| `extern` | 告诉编译器，变量的定义在别处。这一行不会再创建一个对象。 |
| `LYRAGAME_API` | 你在宏前面额外写的模块标记。它处理跨模块的导出、导入。本机当前编译 `LyraGame` 的编辑器配置里，它展开为 `DLLEXPORT`。 |

这也解释了为什么两个文件都可以 `#include "LyraGameplayTags.h"`。每个文件都能知道变量名和类型，真正的对象只需要在一个 `.cpp` 里定义一次。

## 3. 把第二个宏拆开，看看三个值去了哪里

### 第 36 行的源码

原文件把它写成了一整行。这里按原有顺序换行，末尾的英文报错信息译成中文。行尾的反斜杠表示宏的内容延续到下一行。

```cpp
// 定义带开发说明的原生标签，供包含了对应声明的代码使用。
#define UE_DEFINE_GAMEPLAY_TAG_COMMENT(TagName, Tag, Comment) \
    FNativeGameplayTag TagName( \
        UE_PLUGIN_NAME, \
        UE_MODULE_NAME, \
        Tag, \
        TEXT(Comment), \
        ENativeGameplayTagToken::PRIVATE_USE_MACRO_INSTEAD \
    ); \
    static_assert( \
        UE::GameplayTags::Private::HasFileExtension(__FILE__), \
        "这个宏只能用于 .cpp 文件。跨模块共享标签时，在公开头文件里声明，在私有 .cpp 文件里定义。" \
    );
```

先只看前三个占位符。**最容易看反的是第一个参数。宏里的 `TagName` 填 C++ 变量名，第二个 `Tag` 才填 UE 标签名。**

| 宏接收的参数 | 你写的值 | 替换到哪里 |
| --- | --- | --- |
| `TagName` | `InputTag_Move` | 放在类型后面，成为变量名 |
| `Tag` | `"InputTag.Move"` | 传给构造函数的第 3 个参数，成为标签名 |
| `Comment` | `"平面移动"` | 放进 `TEXT(...)`，作为构造函数的第 4 个参数，供编辑器显示 |

### 把你的值代进去

本机已有的 [Definitions.LyraGame.h 第 18～22 行](../../../../../Intermediate/Build/Win64/x64/UnrealEditor/Development/LyraGame/Definitions.LyraGame.h#L18) 也给出了前两个值。`UE_PLUGIN_NAME` 是空字符串，`UE_MODULE_NAME` 是 `"LyraGame"`。这是构建工具生成的文件，无需手改。

下面只展开创建变量的部分，保留 `TEXT` 方便阅读。

```cpp
// 在 LyraGameplayTags 命名空间里定义一个对象，名字叫 InputTag_Move。
FNativeGameplayTag InputTag_Move(
    // 第 1 个入参，所属插件名。LyraGame 是项目模块，这里为空。
    "",
    // 第 2 个入参，所属模块名，由构建工具提供。
    "LyraGame",
    // 第 3 个入参，UE 实际使用的标签名。
    "InputTag.Move",
    // 第 4 个入参，中文开发说明。TEXT 让字符串使用 UE 的字符类型。
    TEXT("平面移动"),
    // 第 5 个入参，UE 规定的枚举值。宏已经填好。
    ENativeGameplayTagToken::PRIVATE_USE_MACRO_INSTEAD
);
```

**为什么你写了三个参数，展开后括号里却有五个？** 你填的第一个值 `InputTag_Move` 成了括号外面的变量名。你填的另外两个值进入括号，再加上宏补的插件名、模块名和枚举值，正好五个。

[构造函数声明在第 64 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Public/NativeGameplayTags.h#L64)。两个宏都没有出参或返回值。上面是在创建对象，构造函数也没有单独的返回值。

### 后半句 static_assert 管什么？

`__FILE__` 表示写下这个宏的源文件路径。[HasFileExtension 第 19～25 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Public/NativeGameplayTags.h#L19) 检查路径末尾是否为 `.cpp`，返回 `true` 或 `false`。`static_assert` 在编译时检查结果。

- 放在 `LyraGameplayTags.cpp`，扩展名符合要求。
- 把这条定义放进 `LyraGameplayTags.h`，编译器会在这里报错。

这个检查只看文件扩展名。即使把 `"InputTag.Move"` 拼错，它也发现不了。

## 4. 真正把标签登记到 UE 的是哪一行？

宏展开之后，创建对象时会执行 [FNativeGameplayTag 的构造函数](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Private/NativeGameplayTags.cpp#L53)。这一步发生在模块的静态初始化期间，不用等到按下 W。只看移动标签这一条就够了。

```text
LyraGameplayTags.cpp 定义 InputTag_Move
    ↓
创建 FNativeGameplayTag 对象，自动进入构造函数
    ├─ 第 66 行   把 InputTag.Move 存入对象的 InternalTag
    ├─ 第 68 行   编辑器构建中，存下“平面移动”这段说明
    └─ 第 71 行   把这个对象的地址加入原生标签集合
                     │
                     ├─ 管理器已创建 → 第 75 行，立即把标签交给管理器
                     └─ 管理器还没创建 → 稍后构建标签树时读取这个集合
```

对应的 UE 5.6 源码节选如下。

```cpp
// 第 66 行。这里的 TagName 已经是构造函数收到的 FName，值为 InputTag.Move。
InternalTag = TagName.IsNone() ? FGameplayTag() : FGameplayTag(TagName);

// 第 71 行。this 指向刚创建的 InputTag_Move 对象。
GetRegisteredNativeTags().Add(this);

// 第 73～76 行。若标签管理器已存在，就把当前对象交给它。
if (UGameplayTagsManager* Manager = UGameplayTagsManager::GetIfAllocated())
{
    Manager->AddNativeGameplayTag(this);
}
```

这里有个容易混淆的同名参数。**宏里的 `TagName` 是 `InputTag_Move`，构造函数里的 `TagName` 是 `InputTag.Move`。** 两处各自给参数起了名字。沿着第 3 节展开后的括号看，传进构造函数第 3 个位置的是带点号的字符串。

管理器稍后读取集合的位置在 [GameplayTagsManager.cpp 第 550～554 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Private/GameplayTagsManager.cpp#L550)。已经创建好时，走 [第 2402 行的 AddNativeGameplayTag](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Private/GameplayTagsManager.cpp#L2402)。

## 5. 回到英雄组件，最后用到的是什么？

[LyraHeroComponent.cpp 第 166 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L166) 传入的是 `LyraGameplayTags::InputTag_Move`。但 [BindNativeAction 第 18 行](../../../../../Source/LyraGame/Input/LyraInputComponent.h#L18) 接收的类型叫 `const FGameplayTag&`。为什么类型不一样也能传？

[NativeGameplayTags.h 第 67 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Public/NativeGameplayTags.h#L67) 已经写好了转换方法。

```cpp
// 需要 FGameplayTag 时，C++ 可以自动调用这个转换方法。
// 无入参，无出参，返回对象里保存的标签值。
operator FGameplayTag() const { return InternalTag; }
```

```text
.h      声明 InputTag_Move，其他文件知道有这个变量
.cpp    定义 InputTag_Move，内部保存 InputTag.Move
英雄组件  传入 InputTag_Move，自动取出内部标签
输入配置  用 InputTag.Move 查到移动动作 IA_Move
```

如果只想记住一件事，记住 **`DECLARE` 让其他文件能引用它，`DEFINE` 创建它，构造函数登记它**。
