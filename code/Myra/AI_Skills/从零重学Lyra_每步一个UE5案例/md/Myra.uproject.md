# Myra 的项目描述

[打开 Myra.uproject](../../../Myra.uproject) · [编辑器连接](.codex/config.toml.md) · [回到学习进度](07_上课模板与进度.md)

## C 盘的引擎关联

`EngineAssociation` 使用 `../../../epic/UE_5.6`。从 `C:\ue5\game_design\code\Myra` 向上三级到 `C:\ue5`，再进入 `epic\UE_5.6`。目录结构变化时重新核对。源码依据见 UE 5.6.1 的 [FDesktopPlatformBase::GetEngineIdentifierForProject](C:/ue5/epic/UE_5.6/Engine/Source/Developer/DesktopPlatform/Private/DesktopPlatformBase.cpp#L454) 第 454～476 行，它会以项目文件所在目录为基准解析路径。

迁移后，Rider 未能从版本号 `5.6` 找到引擎，也拒绝将绝对路径当作相对路径解析。改为上述相对路径后，Rider 日志出现 `Found Unreal Engine from filepath`，生成了 Win64 Development Editor 配置。若旧解决方案还在引用旧盘符，在 Myra 根目录运行下列 PowerShell 命令重新生成。保留项目和插件源码。

```powershell
$project = (Resolve-Path -LiteralPath '.\Myra.uproject' -ErrorAction Stop).Path
& 'C:\ue5\epic\UE_5.6\Engine\Build\BatchFiles\Build.bat' -ProjectFiles "-Project=$project" -Game -Engine -2022
```

[MyraEditor 构建方法](课堂记录/S01_从空白到角色移动/00_明天从这里开始.md#build)已在新位置验证。UE 编辑器运行和蓝图设置需要单独检查。

## 编辑器插件

保留原有的 `ModelingToolsEditorMode`，在 `Plugins` 中启用了两项编辑器工具。两项的 `TargetAllowList` 均为 `Editor`。

| 插件 | 本课用途 |
| --- | --- |
| PythonScriptPlugin | 让编辑器脚本可以访问 UE 的关卡编辑接口 |
| UEBridgeMCP | 在本机向 Codex 提供查询项目、读取关卡和调用编辑器工具的连接 |

UEBridgeMCP 来自本机独立缓存的 [1.19.0 上游提交](https://github.com/uuuuzz/UEBridgeMCP/tree/51c7a0c2288fc00a36aa6b11b73e2789a58ea68e)，由本机 UE 5.6.1 的 `UnrealEditor` 目标为 Myra 编译。插件设置见 [端口说明](Plugins/UEBridgeMCP/Config/DefaultUEBridgeMCP.ini.md)，请求限制见 [McpServer.cpp 说明](Plugins/UEBridgeMCP/Source/UEBridgeMCPEditor/Private/Server/McpServer.cpp.md)。

本课没有添加游戏模块。你在 `Plugins` 下看到的 C++ 文件属于这个编辑器工具。等到第 06 课，才在 Myra 的 `Source` 里写自己的角色类。

## 第 06 课开始时

首次从「工具 → 新建 C++ 类」创建角色后，向导会登记 `Myra` 运行时模块。保留现有三个编辑器插件。配套的 [ModularGameplayActors](Plugins/ModularGameplayActors/ModularGameplayActors.uplugin.md) 在自身描述文件中默认启用。主模块通过 [Myra.Build.cs](Source/Myra/Myra.Build.cs.md) 声明对它的依赖。照[第 06 课](课堂记录/06_写出第一个C++角色类.md)操作时不用手动改写本项目描述。

向导生成的文件供查阅：[游戏目标](Source/Myra.Target.cs.md) · [编辑器目标](Source/MyraEditor.Target.cs.md) · [模块头文件](Source/Myra/Myra.h.md) · [模块注册](Source/Myra/Myra.cpp.md)。

## 第 17 课的插件依赖

[Myra.Build.cs](Source/Myra/Myra.Build.cs.md#s17) 开始直接使用 `ModularGameplay` 模块。在 [Myra.uproject 的 Plugins 数组](../../../Myra.uproject#L18) 中也显式启用同名插件，和 [Lyra 5.6.1 的项目声明](C:/ue5/LyraStarterGame5.6/LyraStarterGame/LyraStarterGame.uproject#L64) 一致。详见[第 17 课的头文件报错与插件提示](答疑/17_角色数据与四个初始化状态/02_第17课C1083找不到两个头文件.md)。
