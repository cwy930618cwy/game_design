# Rider 常用快捷键大全 · Windows 版 VS Code 键位

适用环境为 **JetBrains Rider 2026.3 · Windows · VS Code 键位方案**。在 Rider 的 `Settings → Keymap` 里可以查看或切换。配置文件里的方案名是 `VSCode`，以前用的是 `Visual Studio 2022`。

**先记住 `Ctrl+P` 找文件，`F12` 追代码，`Alt+←` 跳回来，`Ctrl+Shift+P` 查忘掉的命令。**

[读 UE 源码](#1-读-ue-源码) · [搜索替换](#2-搜索替换) · [编辑和注释](#3-编辑和注释) · [多光标](#4-多光标) · [补全和重构](#5-补全和重构) · [窗口和折叠](#6-窗口和折叠) · [构建和调试](#7-构建和调试) · [Git](#8-git) · [按键没反应](#9-按键没反应)

## 先记这 12 个

| 想做什么 | 按什么 | 在 Nexus 里怎么用 |
| --- | --- | --- |
| 按文件名打开 | `Ctrl+P` | 输入 `LyraCameraComponent.h` |
| 搜索所有内容 | 连按两次 `Shift` | 只记得一部分名字时用 |
| 查 Rider 命令 | `Ctrl+Shift+P` | 输入 `Reformat Code` 查格式化 |
| 去声明或定义 | `F12` | 光标放在 `IsFalling` 上 |
| 回到刚才的位置 | `Alt+←` | 读完引擎源码回到自己的文件 |
| 同名头文件和源文件互切 | `Alt+O` | `.h` ↔ `.cpp`，字母 O |
| 快速看谁用过它 | `Shift+F12` | 光标放在函数名上，弹窗看引用 |
| 全项目搜文字 | `Ctrl+Shift+F` | 搜 `JumpCurrentCount++` |
| 快速修复或查看可用操作 | `Ctrl+.` | 光标放在报错处或函数声明上 |
| 注释或取消注释 | `Ctrl+/` | 选中几行一起切换 |
| 格式化代码 | `Shift+Alt+F` | 选中只处理选区，未选中通常处理整个文件 |
| 重命名代码符号 | `F2` | 改名并让 Rider 查找相关引用 |

**两个按法**　`Ctrl+P` 表示同时按。`Ctrl+K` → `Ctrl+I` 表示先按第一组，松开，再按第二组。符号键按英文键盘位置找。

## 1. 读 UE 源码

| 想做什么 | 快捷键 | 用法 |
| --- | --- | --- |
| 在当前文件找函数或成员 | `Ctrl+Shift+O` | 长文件里直接输入 `CanAttemptJump` |
| 跨文件找符号 | `Ctrl+T` | 输入类名、方法名或变量名 |
| 去指定行 | `Ctrl+G` | 文档说第 1191 行，就输入 `1191` |
| 查声明或用法 | `F12` | 也可以按住 `Ctrl` 单击符号 |
| 预览定义或实现 | `Alt+F12` | 在当前位置看一小段代码 |
| 查派生类或重写成员 | `Ctrl+F12` | 在基类或虚函数上使用，结果取决于符号 |
| 弹窗看用法 | `Shift+F12` | 快速看几处引用 |
| 列出全部用法 | `Alt+Shift+F12` | 结果多时用查找窗口看 |
| 返回 / 前进 | `Alt+←` / `Alt+→` | 沿代码跳转记录移动 |
| 回到最后编辑点 | `Ctrl+K` → `Ctrl+Q` | 回到最后修改代码的位置 |
| 显示快速文档 | `Ctrl+K` → `Ctrl+I` | 读接口说明和参数 |
| 跳到匹配的括号 | `Ctrl+Shift+\` | 在一对大括号之间跳转 |
| 显示文件结构 | `Alt+7` | 查看当前类的成员列表 |
| 在项目树定位当前文件 | `Ctrl+K` → `E` | 查看文件所在目录 |
| 查看最近文件 | `Ctrl+E` | 重新打开刚才读过的文件 |

### 跟着第 13 课走一遍

1. 在完整的 Nexus 工程里按 `Ctrl+P`，打开 `LyraCharacterMovementComponent.cpp`。
2. 按 `Alt+O`，看对应的头文件。再按一次回到实现。
3. 把光标放在 `IsFalling` 上，按 `F12`。如果到了函数声明，再用 `Alt+O` 切到实现文件，按 `Ctrl+Shift+O` 搜 `IsFalling`。
4. 按 `Alt+←` 回到上一个位置。跳了几次就可以退几次。
5. 想看跳跃次数在哪增加，打开 [UE 5.6 的 Character.cpp](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L1191)，按 `Ctrl+G` 输入 `1191`。也可以在这个文件里按 `Ctrl+F` 搜 `JumpCurrentCount++`。

`Alt+O` 切换成对的 C++ 文件。`F12` 跟着光标下的名字走，两者去的地方可能完全不同。参见 [JetBrains 的 C++ 导航说明](https://www.jetbrains.com/help/rider/Navigation_in_CPP.html)。

## 2. 搜索替换

| 操作 | 快捷键 |
| --- | --- |
| 当前文件查找 / 替换 | `Ctrl+F` / `Ctrl+H` |
| 下一个 / 上一个匹配 | `F3` / `Shift+F3` |
| 多文件查找 / 替换 | `Ctrl+Shift+F` / `Ctrl+Shift+H` |
| 显示查找结果窗口 | `Alt+3` |
| 打开文件或目录 | `Ctrl+O` |
| 打开解决方案或项目 | `Ctrl+K` → `Ctrl+O` |

**搜文件名**用 `Ctrl+P`。**搜代码里的文字**用 `Ctrl+Shift+F`。**想知道哪个函数用了这个变量**，把光标放在变量上按 `Shift+F12`。

Nexus 的 `Source` 和 `AI_Skills` 手写目录里可能有同名文件。打开后先看路径。只找正式项目的代码，可以在多文件查找里把目录限定为 `Nexus/Source`。要找 UE 源码时，扩大范围并确认 Rider 已为引擎建立索引。

## 3. 编辑和注释

| 操作 | 快捷键 |
| --- | --- |
| 保存当前文件 / 保存全部 | `Ctrl+S` / `Ctrl+K` → `S` |
| 撤销 / 重做 | `Ctrl+Z` / `Ctrl+Y` 或 `Ctrl+Shift+Z` |
| 复制 / 剪切 / 粘贴 | `Ctrl+C` / `Ctrl+X` / `Ctrl+V` |
| 从剪贴板历史中选一条粘贴 | `Ctrl+Shift+Insert` |
| 粘贴纯文本 | `Ctrl+Alt+Shift+V` |
| 复制文件路径 | `Alt+Shift+C` |
| 当前行往上 / 往下移 | `Alt+↑` / `Alt+↓` |
| 向下复制整行或选中的多行 | `Shift+Alt+↓` |
| 删除整行 | `Ctrl+Shift+K` |
| 光标下方 / 上方插入新行 | `Ctrl+Enter` / `Ctrl+Shift+Enter` |
| 合并行 | `Ctrl+Shift+J` |
| 切换行注释 `//` | `Ctrl+/` |
| 切换块注释 `/* … */` | `Shift+Alt+A` |
| 增加 / 减少缩进 | `Tab` / `Shift+Tab` |
| 删除前一个 / 后一个单词 | `Ctrl+Backspace` / `Ctrl+Delete` |
| 切换自动换行显示 | `Alt+Z` |

**从旧键位切过来尤其注意**　`Ctrl+D` 现在会选中下一个相同内容。要把当前行再复制一份，用 `Shift+Alt+↓`。

## 4. 多光标

| 操作 | 快捷键 |
| --- | --- |
| 逐个增加相同选区 | 选中一段文字，反复按 `Ctrl+D` |
| 一次选中所有匹配项 | `Ctrl+Shift+L` |
| 撤掉最近一次增加的选区 | `Ctrl+U` |
| 在指定位置添加或去掉光标 | `Alt+鼠标左键` |
| 上一行 / 下一行加光标 | `Ctrl+Alt+↑` / `Ctrl+Alt+↓` |
| 给选中范围的每行添加光标 | `Shift+Alt+I` |
| 扩大 / 缩小语法选区 | `Shift+Alt+→` / `Shift+Alt+←` |
| 按单词左右移动 | `Ctrl+←` / `Ctrl+→` |
| 按单词左右选择 | `Ctrl+Shift+←` / `Ctrl+Shift+→` |
| 当前行开头 / 末尾 | `Home` / `End` |
| 选到行首 / 行尾 | `Shift+Home` / `Shift+End` |
| 文件开头 / 结尾 | `Ctrl+Home` / `Ctrl+End` |
| 退出多光标 | `Esc` |

改几条注释里的相同文字，选中一处后按 `Ctrl+D`。需要把变量名和使用它的地方一起改，优先用 `F2`，再看预览。UE 蓝图、配置和字符串中的名字需要另外留意。

## 5. 补全和重构

| 操作 | 快捷键 |
| --- | --- |
| 手动弹出补全列表 | `Ctrl+Space`，输入法占用时可试 `Ctrl+I` |
| 查看函数参数和重载 | `Ctrl+Shift+Space` |
| 上下文操作、建议修复 | `Ctrl+.` |
| 生成代码菜单 | `Alt+Insert` |
| 在当前目录新建文件 | `Ctrl+Alt+Insert` |
| 打开重构菜单 | `Ctrl+Shift+R` |
| 重命名 | `F2` |
| 提取为方法 | `Ctrl+Alt+M` |
| 提取为局部变量 | `Ctrl+Alt+V` |
| 更改函数签名 | `Ctrl+F6` |
| 格式化 | `Shift+Alt+F` |
| 跳到下一个 / 上一个代码问题 | `Alt+F8` / `Alt+Shift+F8` |
| 查看问题列表 | `Ctrl+Shift+M` |

**写 UE C++ 的两个例子**

- 不记得 `RegisterInitState` 的三个参数怎么排，把光标放在调用的圆括号里，按 `Ctrl+Shift+Space`。
- 在 `.h` 写好函数声明后，把光标放到函数名上，按 `Ctrl+.`。如果已有对应的 `.cpp`，查看菜单中是否有生成实现的选项。可用动作取决于当前代码和索引状态。详见 [JetBrains 的 C++ 编码辅助说明](https://www.jetbrains.com/help/rider/Coding_Assistance_in_CPP.html)。

## 6. 窗口和折叠

| 操作 | 快捷键 |
| --- | --- |
| 解决方案 / 项目目录树 | `Ctrl+Shift+E` |
| 隐藏或显示侧边栏 | `Ctrl+B` |
| 在最近的文件间切换 | `Ctrl+Tab` |
| 上一个 / 下一个标签页 | `Ctrl+PageUp` / `Ctrl+PageDown` |
| 关闭当前页 / 重开刚关的页 | `Ctrl+W` / `Ctrl+Shift+T` |
| 关闭所有编辑器标签页 | `Ctrl+K` → `Ctrl+W` |
| 左右分屏 | `Ctrl+\` |
| 在左右分屏间切换 | `Ctrl+K` → `Ctrl+←` 或 `Ctrl+→` |
| 折叠 / 展开当前代码块 | `Ctrl+Shift+[` / `Ctrl+Shift+]` |
| 折叠全部 / 展开全部 | `Ctrl+K` → `Ctrl+0` / `Ctrl+K` → `Ctrl+J` |
| 放大 / 缩小当前编辑器文字 | `Ctrl+=` / `Ctrl+-` |
| 打开终端 | `Ctrl` 加键盘左上角 Esc 下方的反引号键 |
| 打开设置 | `Ctrl+,` |
| 打开插件管理 | `Ctrl+Shift+X` |

## 7. 构建和调试

| 操作 | 快捷键 | 在什么情况下用 |
| --- | --- | --- |
| 构建解决方案 | `Ctrl+Shift+B` | 开始构建，不启动游戏 |
| 取消构建 | `Ctrl+F9` | 构建进行中 |
| 不调试直接运行 | `Ctrl+F5` | 已选好运行配置 |
| 开始调试 / 继续 | `F5` | 启动当前配置，或从断点恢复 |
| 选择调试配置 | `Alt+Shift+F9` | 想指定启动哪个目标 |
| 附加到进程 | `Ctrl+Alt+F5` | UE 已经开着，选择对应的 `UnrealEditor.exe` |
| 添加或移除行断点 | `F9` | 光标放在可执行语句上 |
| 查看断点 | `Ctrl+Shift+F8` | 断点位置也可编辑条件 |
| 单步跳过 | `F10` | 执行当前行，通常不进入函数内部 |
| 单步进入 | `F11` | 跟进当前调用的函数 |
| 单步跳出 | `Shift+F11` | 执行到当前函数返回 |
| 运行到光标 | `Alt+F9` | 在暂停时选中想停的位置 |
| 暂停 / 停止调试 | `F6` / `Shift+F5` | 停止前确认当前调试的目标 |
| 打开运行 / 调试窗口 | `Ctrl+Shift+U` / `Ctrl+Shift+Y` | 查看输出、变量和调用栈 |

记住 **F9 放断点，F5 跑过去，F10 看下一行，F11 进函数，Shift+F11 回来**。在未加入实际构建的手写练习副本中放断点，不会让正式工程运行到那份文件。

## 8. Git

| 操作 | 快捷键 |
| --- | --- |
| 打开版本控制窗口 | `Ctrl+Shift+G` |
| 打开提交窗口 | `Alt+0`，数字 0 |
| 跳到下一处 / 上一处修改 | `Alt+F5` / `Alt+Shift+F5` |
| 查找提交、推送或拉取操作 | `Ctrl+Shift+P`，再搜 `Commit`、`Push` 或 `Pull` |

打开提交窗口后可以先看文件差异。`Commit` 在本地生成提交，`Push` 才把已提交的改动发送到远端。

## 9. 按键没反应

1. **先点代码编辑区**，按 `Ctrl+P`。出现文件搜索框时，输入 `LyraGameInstance.h` 即可查找。按 `Esc` 退出。
2. **查看当前键位**。打开 `File → Settings → Keymap`，在顶部确认选择 `VS Code`。界面也可能显示 `VSCode`。想切回原来的布局就选 `Visual Studio 2022`。
3. **只记得操作名**。按 `Ctrl+Shift+P` 搜索命令，或在 Keymap 中搜索 `Switch Header/Source`、`Find Usages`、`Reformat Code`。
4. **只有某个文件跳不动**。先看文件有没有被索引，尤其注意 `AI_Skills` 里的练习副本。可对照 [Rider 文件无索引是什么意思](04_Rider文件无索引是什么意思.md)。

本文按本机 Rider 2026.3 内置 VS Code 键位及继承的默认绑定整理。遇到版本或自定义键位差异，以 Rider 的 Keymap 页面为准。可查阅 [JetBrains Windows 键位方案对照表](https://www.jetbrains.com/zh-cn/help/rider/Keymaps_Comparison_Windows.html) 的 **VS Code** 列和 [快捷键设置说明](https://www.jetbrains.com/help/rider/Configuring_Keyboard_and_Mouse_Shortcuts.html)。
