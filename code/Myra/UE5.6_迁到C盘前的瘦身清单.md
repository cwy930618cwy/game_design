# UE 5.6、game_design 和 Lyra 迁到 C 盘前的瘦身清单

**三个目录都放得下。** 按源目录实测，全部搬入约 **57.59 GiB**。我建议只跳过 Myra 和 Nexus 各自的 `Intermediate`，这样约搬 **46.26 GiB**。如果想再省一点，按第 2 节继续精简，可降到 **44.22 GiB**。

> **先不删原件，复制时跳过即可。** 如果已经复制完，也可以关掉 UE 和 Rider，只在新副本里清理第 1 节列出的两个目录。确认新项目编译、运行正常后，再处理旧目录。

| 你指定的源目录 | 当前大小 | 第 1、2 节都跳过后 |
| --- | ---: | ---: |
| `D:\ue5\Epic Games\UE_5.6` | 26.74 GiB | 26.74 GiB |
| `E:\ue5\game_design`（含 Myra 和 Nexus） | 26.00 GiB | 13.89 GiB |
| `E:\ue5\LyraStarterGame5.6` | 4.85 GiB | 3.60 GiB |
| **合计** | **57.59 GiB** | **44.22 GiB** |

扫描时 C 盘约有 **227.68 GiB** 可用。按三个目录全量新增估算，原样搬完约剩 **170.10 GiB**，只跳过两个大目录约剩 **181.42 GiB**，按清单全部精简约剩 **183.46 GiB**。未计算以后可能释放的空间，也未扣除安装临时文件、重新编译和缓存增长。

容量按 2026 年 12 月 31 日三个源目录共 255,455 个文件的逻辑大小统计，1 GiB = 1,024 MiB。各项和合计独立四舍五入，实际占用以磁盘为准。引擎按现有组件计，未预扣可选组件。

## 1　最先跳过这两处，少搬 11.33 GiB

| 源目录 | 实测大小 | 为什么可以跳过 |
| --- | ---: | --- |
| `E:\ue5\game_design\code\Myra\Intermediate` | **5.89 GiB** | Myra 的编译中间文件和生成的工程文件 |
| `E:\ue5\game_design\code\Nexus\Intermediate` | **5.44 GiB** | Nexus 的编译中间文件，还留着之前的 LyraEditor 编译产物 |

光是这两处的四个大型预编译头文件（`.pch`）就占了约 **8.78 GiB**。换盘后从 Rider 打开新位置的 `.uproject` 并构建，UE 会按需要重新生成中间文件。第一次会慢一些，以后目录会重新变大。[Epic 的 UE 目录说明](https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-directory-structure?lang=zh-CN)列出了中间文件和项目资产各自的用途。

**手动复制时怎么跳过？**

1. 先关闭 UE 和 Rider。在文件资源管理器里打开「查看 → 显示 → 隐藏的项目」。在目标位置新建空的 `game_design` 文件夹。
2. 在原 `game_design` 里复制除 `code` 以外的所有内容，确认隐藏的 `.git` 也带上了。目标位置另建 `code\Myra` 和 `code\Nexus`。
3. 进入原 `code\Myra`，按 Ctrl + A 全选，按住 Ctrl 单击 `Intermediate` 取消选中，再复制其余内容到目标的 `code\Myra`。`code\Nexus` 同样操作。

## 2　还想再省约 2.04 GiB，可以继续跳过这些

下表路径相对于表中写明的目录。关闭 UE 和 Rider 后再处理。需要回看报错时保留对应日志。

| 从哪里开始找 | 可以跳过的内容 | 合计 |
| --- | --- | ---: |
| `game_design\code\Myra` 和 `game_design\code\Nexus` | 两边的 `Plugins\UEBridgeMCP\Intermediate`、`Plugins\ModularGameplayActors\Intermediate`，另加 Nexus 的 `Plugins\CommonGame\Intermediate` | 623.6 MiB |
| `game_design\code\Nexus` | `Saved\webcache_4430` | 147.3 MiB |
| 上述 Myra、Nexus 两个项目根目录 | 各自的 `DerivedDataCache`、`Saved\Logs`、`Saved\ShaderDebugInfo` | 33.9 MiB |
| `LyraStarterGame5.6\LyraStarterGame` | `Intermediate`、`Saved\Logs`、`Saved\ShaderDebugInfo` | 130.1 MiB |
| `LyraStarterGame5.6\LyraStarterGame` | `DerivedDataCache`，主要是 `Compressed.ddp` | 1.12 GiB |

**如果你经常打开 Lyra，我建议带上最后一项。** 这是样例附带的[预先算好的缓存包](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/using-derived-data-cache-in-unreal-engine?application_version=5.6)。跳过它不会丢模型、材质或代码，但第一次打开可能要等更久。引擎可重新计算需要的数据，不一定生成同名的 `.ddp` 包。

## 3　这些东西保留

| 路径或名称 | 保留原因 |
| --- | --- |
| `E:\ue5\game_design\.git`（**12.66 GiB**） | Myra、Nexus 所在仓库的版本历史和本地状态。不要手删 `objects`、`pack` 或整个 `.git`。文件资源管理器里勾选「查看 → 显示 → 隐藏的项目」可看到它 |
| `game_design\code\Nexus\Saved\GrassImportCheck` | 实际找到了 `GrassImportCheck.uproject` 和 Python 脚本。**不要整删 Saved**。同级的 `NexusAbilityLesson01`、`S02Experience` 也保留 |
| 各项目的 `Saved\Autosaves`、`Saved\SaveGames`、`Saved\Config` | 自动保存、游戏存档和本机设置。Lyra 里已经有存档和自动保存 |
| `.uproject`、`Source`、`Content`、`Config`、`Build`、`Platforms`、`SourceArt`、`Plugins` | 工程入口、源码、资产和插件。只跳过第 2 节点名的插件中间目录。保留各处的 `Binaries`，避免丢失预编译插件 |
| `AI_Skills`、`AI_Skill`、`美术`、`设计大纲` | 课程笔记、课件和自己的创作资料。仓库的 `.gitignore` 会忽略某些文件夹，单独克隆仓库不保证带齐本地文件 |

## 4　UE 5.6.1 在 Epic 启动器里瘦身

**不要照着项目目录的做法去删 `Engine\Intermediate`、`Engine\Binaries`、`Engine\Plugins` 或 `.egstore`。** 这是 Epic 安装版。预编译库、工具、插件和安装记录都在里面。

引擎的 `Engine\Intermediate` 约 **2.13 GiB**，里面有预编译的游戏构建文件。与第 1 节的同名项目文件夹分开处理。引擎占空间最多的是 `Engine\Plugins`（约 **12.09 GiB**），也不要整删。

打开 **Epic Games 启动器 → 虚幻引擎 → 库 → UE 5.6 的下拉菜单 → 选项**。按你目前使用 Windows 和 Rider 学习 C++ 的需求，逐项核对。

| 选项 | 这台电脑上的建议 |
| --- | --- |
| 核心组件、Windows 开发所需内容、引擎源代码 | 保留，方便在 Rider 里跳转到引擎源码 |
| Android、iOS、Linux、tvOS 等目标平台 | 只做 Windows 练习时，有勾选且暂时不用的可以取消 |
| 编辑器调试符号 | 需要逐行调试 UE 内部代码或查看完整崩溃调用栈时保留。没勾选就无须处理 |
| 初学者内容包、模板和功能包 | 不再用这些模板创建项目时可按需取消。已有项目的 Content 要保留 |

实测根目录的 `Templates`、`Samples\StarterContent` 和 `FeaturePacks` 合计约 **1.42 GiB**。这是文件夹大小，启动器实际能释放的大小以选项窗口为准。只有当前已安装的可选组件才有空间可省。

**换盘前先把自己的资料带出来。** 原引擎根目录有 `AI-Skills\00_Niagara学习总md.md` 和 `AI-Skills\Source`，先复制整个 `AI-Skills` 到独立备份目录并核对。注意这个目录名里是短横线。还要记下 `Engine\Plugins\Marketplace\Developer\RiderLink`、Fab、Quixel Bridge，以及自己另装或改过的引擎插件。

**引擎换盘建议走启动器。** 同一版本只能安装一份。若采用重新安装，先确认 5.6 仍可选、网络可用、自定义文件已备份，再从启动器移除旧安装，重新选择 5.6 和 C 盘位置，例如 `C:\ue5\Epic Games\UE_5.6`。装好后在启动器验证，检查插件是否需要重新安装。仅靠资源管理器剪切目录可能留下指向 D 盘的安装记录。具体操作见 [Epic 的 UE 5.6 安装说明](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/install-unreal-engine?application_version=5.6)。

## 5　搬完先验收，再处理旧目录

1. 先等构建结束，保存关卡、蓝图和代码，再退出 UE 和 Rider。两个 E 盘目录先复制，保留原件。按原来的层级放到 `C:\ue5\game_design` 和 `C:\ue5\LyraStarterGame5.6`。目标位置可以自行调整。
2. 在 Rider 的「文件 → 打开」中分别选下面三份 `.uproject`，确认打开的是 C 盘路径。之前自动生成的 `.sln` 可能仍引用旧位置，需要时重新生成。

   ```text
   C:\ue5\game_design\code\Myra\Myra.uproject
   C:\ue5\game_design\code\Nexus\Nexus.uproject
   C:\ue5\LyraStarterGame5.6\LyraStarterGame\LyraStarterGame.uproject
   ```

3. 在新位置编译 Myra，确认结果为 `Succeeded`，打开 `L_Practice` 运行一次。再分别打开 Nexus 和 Lyra，检查常用地图、插件、输入资产和笔记。
4. 核对 `game_design` 的 Git 分支、历史和未提交文件，尤其检查被 Git 忽略的资料。课程里的 [00_明天从这里开始.md](AI_Skills/从零重学Lyra_每步一个UE5案例/md/课堂记录/S01_从空白到角色移动/00_明天从这里开始.md) 有写死的 D、E 盘命令，执行前把 `Build.bat` 和工程路径改为新位置。
5. 新位置验收通过、重要资料有备份后，再决定何时清理 E 盘原件。以后编译和加载资产还会写入缓存，给 C 盘留些余量。
