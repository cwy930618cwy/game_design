# 第 06 课 · UE 怎么启动编辑器模块？

[上一课 · LyraEditor.Build.cs](05_编辑器工具怎么用到游戏代码_LyraEditor.Build.cs.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraEditor/LyraEditor.cpp.md)

上节课我们点开了原版 Lyra 的「常用地图」。这次往前想一步，**你还没点它，谁把按钮放到了工具栏上？**

原版 Lyra 把这件事安排在编辑器模块启动时。今天先写到 UE 能找到这个模块的 C++ 实现类。按钮怎么加，看下面的图就好。

## 1. 在上节课的文件旁边新建 LyraEditor.cpp

打开手写项目的 [Source/LyraEditor 文件夹](../../../../学习仿照lyra项目/Source/LyraEditor/)，右键 → 新建文件 → 输入 `LyraEditor.cpp`。注意文件名里没有 `Module`，和 Lyra 原版一致。

```text
Source/
├── LyraGame/
│   ├── LyraGame.Build.cs
│   └── LyraGameModule.cpp     第 04 课，游戏主模块的入口
└── LyraEditor/
    ├── LyraEditor.Build.cs    第 05 课，你已经写好了
    └── LyraEditor.cpp         第 06 课，今天只写这个
```

把下面这段写进新文件。

```cpp
// 上节课依赖的 Core 模块提供了这个头文件，里面有默认模块类和注册宏。
#include "Modules/ModuleManager.h"

// 定义编辑器模块的实现类。先沿用父类提供的默认启动行为。
class FLyraEditorModule : public FDefaultGameModuleImpl
{
};

// 注册模块。UE 加载 LyraEditor 时，会创建一个 FLyraEditorModule 对象。
IMPLEMENT_MODULE(FLyraEditorModule, LyraEditor);
```

## 2. 看最后一行，从右往左读

```text
IMPLEMENT_MODULE(FLyraEditorModule, LyraEditor);
                 ↑                  ↑
                 创建哪个类的对象？    UE 要加载哪个模块？
                 看本文件上面的类名    看第 05 课的模块名
```

- **右边的 `LyraEditor`** 来自你上节课写的 [LyraEditor.Build.cs 第 4 行](../../../../学习仿照lyra项目/Source/LyraEditor/LyraEditor.Build.cs#L4)。这里按宏的写法填模块名，不加引号。
- **左边的 `FLyraEditorModule`** 就是刚才在 `class` 后面写的 C++ 类名。开头的 `F` 要保留。

`IMPLEMENT_MODULE` 是宏，写在类结尾的 `};` 下面。它生成登记模块所需的代码，没有要你接收的返回值。你也不用手动创建对象。

## 3. 类里面空着，UE 会调用谁？

沿着图往下读。先看共同的三步，再看最后的分叉。

```text
打开完整工程，UE 要加载 LyraEditor
              │
              ▼
UE 按 IMPLEMENT_MODULE 登记的对应关系
创建 FLyraEditorModule 对象
              │
              ▼
UE 调用这个对象的 StartupModule()
              │
              ├── 本课 S01
              │   沿用继承来的空实现，执行完就返回。今天停在这里。
              │
              └── 原版 Lyra
                  自己写了 StartupModule()
                         ↓
                  请 UE 的工具菜单系统在就绪时调用 RegisterGameEditorMenus()
                         ↓
                  RegisterGameEditorMenus() 把 Common Maps 加入工具栏
                         ↓
                  你展开菜单，才会调用 GetCommonMapsDropdown() 读取地图列表
```

所以，**把按钮加到工具栏**和**点开按钮读取地图**发生在两个时刻。上一课讲的是后半段，今天找到了前半段的入口。

## 4. 为什么第 04 课用了另一个宏？

[答疑 · IMPLEMENT_PRIMARY_GAME_MODULE 和 IMPLEMENT_MODULE 有什么区别？](../答疑/06_主游戏模块和普通模块的注册宏有什么区别.md)

| 对照位置 | 第 04 课 · 游戏 | 第 06 课 · 编辑器 |
| --- | --- | --- |
| 模块名 | `LyraGame` | `LyraEditor` |
| UE 创建的对象类型 | `FLyraGameModule` | `FLyraEditorModule` |
| 注册宏 | `IMPLEMENT_PRIMARY_GAME_MODULE` | `IMPLEMENT_MODULE` |

项目的主游戏模块已经在 [第 04 课第 9 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameModule.cpp#L9) 指定为 `LyraGame`。今天加的是编辑器扩展，用普通模块宏，填两个参数就够了。

那 UE 怎么知道它只给编辑器用？看完整工程的 [Nexus.uproject 第 16～18 行](../../../../../Nexus.uproject#L16)，`LyraEditor` 的模块类型写的是 `Editor`。这也解释了为什么两个 C++ 类都能继承 `FDefaultGameModuleImpl`。

**保存 `LyraEditor.cpp` 就完成了。** 这一步不用打开 UE，也不用加按钮。手写目录还没凑齐完整工程。

<details>
<summary>想对照图里的调用顺序？展开看本机源码，不用抄</summary>

1. **谁创建模块对象？** UE 5.6 编辑器的模块化构建中，[ModuleManager.h 第 934～936 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Public/Modules/ModuleManager.h#L934) 展示了宏生成的创建函数和登记代码。把本课的类名代入，创建语句就是 `return new FLyraEditorModule();`。
2. **谁调用启动方法？** [ModuleManager.cpp 第 1013 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Private/Modules/ModuleManager.cpp#L1013) 调创建函数，[第 1023 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Private/Modules/ModuleManager.cpp#L1023) 调 `StartupModule()`。这个方法没有参数，返回类型是 `void`。[本课 S01](../../../../../Source/LyraEditor/LyraEditor.cpp) 沿用 [ModuleInterface.h 第 31 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Public/Modules/ModuleInterface.h#L31) 的默认实现。
3. **原版在哪里加按钮？** 原版 [LyraEditor.cpp 第 308 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraEditor/LyraEditor.cpp#L308) 使用相同的注册宏。[第 208～220 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraEditor/LyraEditor.cpp#L208) 在模块启动时登记菜单回调。[第 185～198 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraEditor/LyraEditor.cpp#L185) 给按钮绑定展开菜单时调用的方法，并把按钮加入工具栏。

</details>

[下一课 · 已复制插件，直接进入第 08 课学习移动输入标签](08_角色代码怎么认出移动输入_LyraGameplayTags.h.md)
