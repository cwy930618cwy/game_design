# 第 15 课答疑 · 在 Windows 里复制了源码，Rider 怎么还看不到？

[本课答疑](00_本课答疑.md) · [回到第 15 课](../../课堂记录/S01_从空白到角色移动/15_用标签找到输入动作.md)

**这次先在 Rider 里连按两次 Shift，搜「刷新解决方案」（Refresh Solution），按回车。** 等刷新完成，再连按两次 Shift 搜 `LyraInputConfig.h`。打开后核对文件路径末尾是 `Myra\Source\Myra\Input\LyraInputConfig.h`。

## 1　文件明明在，为什么左边不显示？

这次 Rider 2026.3.0.1 打开的是 `Myra.sln`。我核对了两个地方。

- **Windows 磁盘上**已经有 `LyraInputConfig.h/.cpp` 和 `LyraGameplayTags.h/.cpp`，不用再复制一遍。
- **Rider 的「解决方案」视图**按工程清单列文件。`Myra.sln` 引用了 `Intermediate\ProjectFiles\Myra.vcxproj`，检查时这份清单还没列出上面四个文件。前面课程新增的相机和角色移动组件也没列进去，一共漏了 8 个文件。

所以会出现一个看似矛盾的情况。左边找不到 `LyraInputConfig.cpp`，编译日志却已经在编译它。UE 构建工具能发现模块目录中的源码，Rider 的解决方案视图仍可能显示旧清单。

## 2　刚才复制的是新文件，还是改了旧文件？

| 你在 Rider 外面做了什么 | 回到 Rider 怎么做 |
| --- | --- |
| 新增、移动、重命名或删除了 `.h`、`.cpp`，当前开的是 `.sln` | 搜 **刷新解决方案**（Refresh Solution），更新工程文件清单 |
| 只改了已有文件里的几行，Rider 标签页还显示旧内容 | 先核对有没有未保存的修改。搜 **从磁盘重新加载**（当前文件）或 **从磁盘全部重新加载**（Reload All from Disk） |
| 只想马上看到硬盘上的文件 | 打开左侧资源管理器，点顶部「解决方案」下拉框，切到 **文件**（Files）或 **文件系统**（File System）。也可以搜 **显示所有文件**（Show All Files） |
| 已经能打开文件，编译却报 `C1083` | 看报错里具体缺哪个头文件，再检查 `Myra.Build.cs` 中的模块依赖 |

上面的动作都可以先用 [双击 Shift 搜索](https://www.jetbrains.com/help/rider/Searching_Everywhere.html?keymap=rider)。找不到时，打开「帮助 → 查找操作」，输入中文或英文名。如果两边都编辑过同一份文件，先比较差异，保留需要的内容，再决定加载哪个版本。

### 搜不到「刷新解决方案」，或者刷新后仍然没有

1. 保存 Rider 中未保存的修改。等正在进行的构建结束。
2. 按 **Win + E** 打开 Windows 文件资源管理器，把下面这行粘到地址栏并回车。

   ```text
   E:\ue5\game_design\code\Myra
   ```

3. 右键 **`Myra.uproject`**，选 **Generate Visual Studio project files（生成 Visual Studio 项目文件）**。Windows 11 如果没看到，先点「显示更多选项」。这一步会重建 `.sln` 使用的工程清单，用 Rider 开发也适用。
4. 回到 Rider，若提示重新加载就确认。仍然没有变化时，重新打开 `Myra.sln`。如果右键里根本没有生成选项，直接用下一节的方法。

不用手改 `.vcxproj`，也不用为了显示新文件删除 `Binaries`、`Intermediate` 或 `.idea`。JetBrains 的[UE 新源码不显示排查说明](https://support.jetbrains.com/hc/en-us/articles/40139460323730-Unreal-Engine-Unseen-Code-Files-in-Rider-After-Git-Pull)列出了这几种刷新方式。

## 3　以后每节课都要复制源码，怎样省事？

**建议以后从 Rider 里直接打开 `Myra.uproject`。** Rider 可以直接读取 UE 工程，通常能自动识别外部新增的源码，减少反复生成 Visual Studio 工程的步骤。

1. 在 Rider 里点「文件 → 打开」，选 `E:\ue5\game_design\code\Myra\Myra.uproject`。从 Rider 内部选文件可以避免 Windows 双击时启动 UE 编辑器。
2. 等首次项目加载和索引完成。下次从最近项目打开时，认准后缀 `.uproject`。`Myra.sln` 可以保留。
3. 如果外部修改的旧文件也经常不更新，打开「设置 → 外观与行为 → 系统设置」，在 **同步外部更改** 下勾选 **切换到 IDE 窗口或打开编辑器标签页时**。这个选项负责[重新读取外部修改](https://www.jetbrains.com/help/rider/System_Settings.html)。使用旧的 `.sln` 时，新增文件仍可能需要刷新清单。

## 4　用第 15 课检查一次

解压课件后，对照下面的目录摆放。源码放在与 `Myra.uproject` 同级的 `Source` 下。已经存在的 `Myra.Build.cs` 只合并新增依赖，保留前面课程的改动。

```text
Myra
├─ Myra.uproject
└─ Source
   └─ Myra
      ├─ Myra.Build.cs
      ├─ LyraGameplayTags.h
      ├─ LyraGameplayTags.cpp
      └─ Input
         ├─ LyraInputConfig.h
         └─ LyraInputConfig.cpp
```

- **看路径。** 如果搜索结果落到 `AI_Skills\...\配套`、压缩包的解压目录或 `.h.md` 文档上，回到上面这棵目录找真正参与编译的文件。
- **看清单。** 在 Rider 的「解决方案」视图下找到 `Input`，确认能打开 `LyraInputConfig.h` 和 `LyraInputConfig.cpp`。只在[文件视图](https://www.jetbrains.com/help/rider/Project_Tool_Window.html)看到，说明磁盘上有文件，还要看工程是否已识别。
- **看编译。** 上次报的 `InputAction.h` 来自 `EnhancedInput` 模块。核对时 [Myra.Build.cs](../../../../../Source/Myra/Myra.Build.cs) 已经写入 `EnhancedInput` 和 `GameplayTags`，无需再加。刷新工程后按[本课的编译步骤](../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md#build)构建一次，以新的构建结果为准。

**记住两个动作就够了。** 改旧文件，重新读磁盘。给 `.sln` 加新文件，刷新解决方案。
