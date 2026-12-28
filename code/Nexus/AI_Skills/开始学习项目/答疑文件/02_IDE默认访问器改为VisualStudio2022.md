# 把默认源码访问器从 VSCode 改为 VisualStudio2022

> 相关：`01_生成sln记录.md`（那次要靠 `-ProjectFileFormat=VisualStudio2022` 才能出 sln）

---

## 一、为什么默认是 VSCode

UBT 生成工程时按固定顺序决定 `ProjectFileFormat`（`GenerateProjectFilesMode.cs:118`）：

```
命令行 -ProjectFileFormat
  └─ BuildConfiguration.xml 的 ProjectFileGenerator.Format
       └─ 编辑器设置 PreferredAccessor（ProjectFileGenerator.cs:843 GetPreferredSourceCodeAccessor）
            └─ 平台默认（Windows 默认 VisualStudio，BuildHostPlatform.cs:264）
```

本机 `PreferredAccessor` 的出处不在项目里，而在用户级设置：

```
C:\Users\v_vweiychen\AppData\Local\UnrealEngine\5.6\Saved\Config\WindowsEditor\EditorSettings.ini:66
[/Script/SourceCodeAccess.SourceCodeAccessSettings]
PreferredAccessor=VisualStudioCode
```

这一行是之前在 UE 编辑器里选过 VSCode 作为源码编辑器时写进去的，所以之后每次生成都被带偏。

UBT 侧对这个字符串的映射（`ProjectFileGenerator.cs:850-886`，全部转小写后比较）：

| PreferredAccessor 值 | 映射到的 ProjectFileFormat |
|---|---|
| `VisualStudioCode` | `VisualStudioCode` |
| `VisualStudioSourceCodeAccessor` | `VisualStudio` |
| `VisualStudio2022` | `VisualStudio2022` |
| `clionsourcecodeaccessor` / `codelitesourcecodeaccessor` / `xcodesourcecodeaccessor` / `kdevelopsourcecodeaccessor` | CLion / CodeLite / XCode / KDevelop |

> 注意：5.6 这份映射表里**没有 Rider 分支**。写 `Rider` 会走不到任何 `if`，函数返回 `false`，最终退到平台默认的 `VisualStudio`（不是 Rider 工程）。真要 Rider 只能命令行 `-ProjectFileFormat=Rider`。

---

## 二、改动（只改了一行）

文件：`C:\Users\v_vweiychen\AppData\Local\UnrealEngine\5.6\Saved\Config\WindowsEditor\EditorSettings.ini`

```ini
[/Script/SourceCodeAccess.SourceCodeAccessSettings]
- PreferredAccessor=VisualStudioCode
+ PreferredAccessor=VisualStudio2022
```

> 这是用户级全局设置，影响本机所有 UE 5.6 项目，不只是 Nexus。项目里没有 `Config\DefaultEditorSettings.ini`，所以无法在项目内覆盖。

---

## 三、验证

不带 `-ProjectFileFormat` 直接跑：

```powershell
& "D:\ue5\Epic Games\UE_5.6\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe" `
  -projectfiles `
  -project="E:\ue5\game_design\code\Nexus\Nexus.uproject" `
  -game -rocket -Automated
```

日志第一行变为 `Generating VisualStudio2022 project files:`，`Result: Succeeded`。

---

## 四、备选恢复方式

- 回滚：把该行改回 `VisualStudioCode` 即可。
- 只对单次命令生效（不改全局）：加 `-ProjectFileFormat=VisualStudio2022`，见 `01_生成sln记录.md`。
- 想改 Rider：命令行 `-ProjectFileFormat=Rider`（默认路径不走 Rider）。
