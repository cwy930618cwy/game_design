# 插件描述

[回到第 06 课](../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../课堂记录/00_课堂目录.md)

**文件位置**　`Plugins/ModularGameplayActors/ModularGameplayActors.uplugin`

这是课件随附的最小插件，只有一个运行时模块。引擎扫描项目 Plugins 目录后，通过 EnabledByDefault 启用它，Plugins 列表再要求引擎的 ModularGameplay 插件。它没有模型和蓝图。

```json
{
    "FileVersion": 3,
    "Version": 1,
    "VersionName": "1.0",
    "FriendlyName": "Modular Gameplay Actors",
    "Description": "Myra 教学版的模块化角色父类",
    "Category": "Gameplay",
    "CanContainContent": false,
    "EnabledByDefault": true,
    "Modules": [
        { "Name": "ModularGameplayActors", "Type": "Runtime", "LoadingPhase": "Default" }
    ],
    "Plugins": [
        { "Name": "ModularGameplay", "Enabled": true }
    ]
}
```

安装后，描述文件和 Source 目录应直接位于 Myra/Plugins/ModularGameplayActors/ 下。向导生成的项目没有显式禁用它时，无需手改 .uproject。

[下载本课配套源码](../../课堂记录/配套/06_ModularGameplayActors.zip)

- [ModularGameplayActors.Build.cs](Source/ModularGameplayActors/ModularGameplayActors.Build.cs.md)
- [ModularGameplayActorsModule.cpp](Source/ModularGameplayActors/Private/ModularGameplayActorsModule.cpp.md)
- [ModularCharacter.h](Source/ModularGameplayActors/Public/ModularCharacter.h.md)
- [ModularCharacter.cpp](Source/ModularGameplayActors/Private/ModularCharacter.cpp.md)

