# 生成 Nexus.sln 记录（UE 5.6 / UBT）

> 目标：给 `E:\ue5\game_design\code\Nexus` 生成 Visual Studio 解决方案 `Nexus.sln`。
> 本机引擎：`D:\ue5\Epic Games\UE_5.6\`

---

## 一、最终可用命令

```powershell
& "D:\ue5\Epic Games\UE_5.6\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe" `
  -projectfiles `
  -project="E:\ue5\game_design\code\Nexus\Nexus.uproject" `
  -game -rocket `
  -ProjectFileFormat=VisualStudio2022 `
  -Automated
```

输出：`Result: Succeeded`，工作区根目录得到 `Nexus.sln`（约 173 KB）。

---

## 二、踩过的坑（为什么一开始只生成 VSCode 工程）

```
├─ 坑 1：默认走了 VSCode 生成器
│   日志：Generating VisualStudioCode project files:
│   原因：用户级引擎设置里 PreferredAccessor 是 VisualStudioCode
│         出处：C:\Users\v_vweiychen\AppData\Local\UnrealEngine\5.6\Saved\Config\WindowsEditor\EditorSettings.ini:66
│         （不是项目里的 ini，项目 Config 里查不到）
│   UBT 选生成器的顺序（GenerateProjectFilesMode.cs:118）：
│     └─ 命令行显式格式 → BuildConfiguration.xml 的 ProjectFileGenerator.Format → 编辑器设置 PreferredAccessor → 平台默认
│   解决：命令行显式指定 -ProjectFileFormat=VisualStudio2022
│
├─ 坑 2：-vs2022 / -VisualStudio / -VisualStudio2022 都不是 UBT 的参数
│   正确参数只有一个：-ProjectFileFormat=VisualStudio2022
│   （GenerateProjectFilesMode.cs:25 的 [CommandLine("-ProjectFileFormat")]）
│
├─ 坑 3：加 -platforms=Win64 会多出一个带后缀的 sln
│   ProjectFileGenerator.cs:1588 只要传了平台就 bAppendPlatformSuffix = true
│   → 产出 Nexus_Win64.sln，不是想要的 Nexus.sln
│   解决：不传 -platforms，只保留 Nexus.sln；Nexus_Win64.sln 已删除
│
└─ 坑 4：命令行传格式时，非 -Automated 模式会提示格式会被忽略
    解决：配合 -Automated 使用
```

---

## 三、生成的产物

```
E:\ue5\game_design\code\Nexus\
├─ Nexus.sln                                  # 主解决方案（VS2022 格式，Format Version 12.00）
└─ Intermediate\ProjectFiles\                 # 解决方案实际引用的工程文件
   ├─ Nexus.vcxproj / .filters / .user
   ├─ UE5.vcxproj   / .filters / .user
   └─ UECommon.props
```

`sln` 里的引用关系：

| 项目 | 路径 |
|---|---|
| `UE5` | `Intermediate\ProjectFiles\UE5.vcxproj` |
| `Nexus` | `Intermediate\ProjectFiles\Nexus.vcxproj` |

---

## 四、验证方式

```powershell
Get-ChildItem "E:\ue5\game_design\code\Nexus" -Filter "*.sln" | Select-Object Name,Length,LastWriteTime
```

双击 `Nexus.sln` 用 VS2022 打开，应能看到 `Nexus`（Game）与 `UE5`（Engine）两个工程。
