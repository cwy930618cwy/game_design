# 第 07 课 · 角色的父类在哪个插件里？

> 手写项目已经复制了插件，跳过本课。[直接进入第 08 课 · LyraGameplayTags.h](08_角色代码怎么认出移动输入_LyraGameplayTags.h.md)

[上一课 · LyraEditor.cpp](06_UE怎么启动编辑器模块_LyraEditor.cpp.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Plugins/ModularGameplayActors/ModularGameplayActors.uplugin.md)

前六课写完了游戏和编辑器两个模块的入口。现在回到角色。打开完整 S01 的 [LyraCharacter.h 第 15 行](../../../../../Source/LyraGame/Character/LyraCharacter.h#L15)，先看这一行，**不用抄**。

```cpp
// 项目里的角色 ALyraCharacter 继承插件提供的 AModularCharacter。
class ALyraCharacter : public AModularCharacter
```

你要写左边的角色，先得知道右边的父类在哪。点开 [ModularCharacter.h 第 10 行](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h#L10)，你会发现它在项目的 `Plugins` 目录里。

```text
ACharacter             UE 自带的角色
    └── AModularCharacter     项目插件 ModularGameplayActors 提供的父类
            └── ALyraCharacter       我们要写的角色
```

今天从中间这一层开始。**先写一份插件说明，告诉 UE 这个插件里有什么模块、还需要哪个插件。** 这份说明的扩展名叫 `.uplugin`。

## 1. 先把文件放对地方

1. 打开 [学习仿照lyra项目](../../../../学习仿照lyra项目/)。现在里面有一个 `Source` 文件夹。
2. 右键 **学习仿照lyra项目** → 新建文件夹 → 输入 `Plugins`。让它和 `Source` 平级。
3. 右键 `Plugins` → 新建文件夹 → 输入 `ModularGameplayActors`。
4. 右键刚建好的文件夹 → 新建文件 → 输入 `ModularGameplayActors.uplugin`。

```text
学习仿照lyra项目/
├── Source/                                  前六课写的文件都留在这里
└── Plugins/
    └── ModularGameplayActors/
        └── ModularGameplayActors.uplugin    今天只写这一个文件
```

## 2. 在新文件里写这些

这是 JSON 配置。字段说明放在下面，文件里只写这一段。注意最后的 `false` 和 `true` 都不加引号。

```json
{
    "FileVersion": 3,
    "Version": 1,
    "VersionName": "1.0",
    "FriendlyName": "Modular Gameplay Actors",
    "Description": "允许游戏功能插件为角色扩展组件。",
    "Category": "Gameplay",
    "CreatedBy": "Epic Games, Inc.",
    "CanContainContent": false,
    "Modules": [
        {
            "Name": "ModularGameplayActors",
            "Type": "Runtime",
            "LoadingPhase": "Default"
        }
    ],
    "Plugins": [
        {
            "Name": "ModularGameplay",
            "Enabled": true
        }
    ]
}
```

## 3. 为什么会出现两个 Name？

回头看你手写的 [LyraGame.Build.cs 第 20 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L20)。当时你写了 `"ModularGameplay"` 和 `"ModularGameplayActors"` 两个模块名。现在看看它们各自从哪里来。

```text
今天的 ModularGameplayActors.uplugin
│
├── Modules   我里面提供什么模块？
│   └── ModularGameplayActors   在项目里，提供角色父类 AModularCharacter
│
└── Plugins   我还需要哪个插件？
    └── ModularGameplay         在 UE 安装目录里，提供组件管理器
```

举个具体例子。游戏里生成一个英雄，父类 `AModularCharacter` 会把这个英雄登记给组件管理器。以后有功能请求给这类角色添加组件，管理器就知道哪些角色可以接收。

- **谁去登记？** 项目插件里的 [ModularCharacter.cpp 第 10 行](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp#L10)。这一行传进去的 `this` 就是刚才那个英雄。
- **谁接收登记？** 引擎插件 [ModularGameplay](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/ModularGameplay.uplugin) 提供的 `UGameFrameworkComponentManager`。UE 已经带了这个插件，所以今天只建带 `Actors` 的文件夹。

回到第 06 课的注册宏。后面写这个插件的 C++ 入口时，[宏的第二个参数](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameplayActorsModule.cpp#L6) 应该填哪个名字？看 **`Modules` 里的 `Name`**，填 `ModularGameplayActors`。

## 4. 写完停在哪里？

保存文件。现在手写项目多了一份插件说明，里面声明了模块名。父类的 C++ 代码还没写，所以这一步不用打开 UE、编译或搜索角色。

<details>
<summary>想逐项了解 JSON 里的值，点这里</summary>

UE 读取这份配置。这里没有需要你调用的函数，也没有出参或返回值。

| 字段 | 这次填的值代表什么 |
| --- | --- |
| `FileVersion` | `3` 是插件描述文件的格式版本。UE 5.6 的 Lyra 这里也填 3。 |
| `Version`、`VersionName` | `1` 是插件的整数版本号，`"1.0"` 是显示给人看的版本名。 |
| `FriendlyName` | 插件列表显示的名字，可以带空格。C++ 注册宏使用下面的模块名。 |
| `Description`、`Category`、`CreatedBy` | 插件说明、分类和作者信息。 |
| `CanContainContent` | `false` 表示这个插件不包含自己的内容资产。项目仍然可以用它的 C++ 父类创建蓝图。 |
| `Modules` → `Name` | 当前插件提供的模块名。这个插件只有一个模块，恰好和插件同名。 |
| `Modules` → `Type` | `Runtime` 表示游戏运行时也能加载这个模块。 |
| `Modules` → `LoadingPhase` | `Default` 指引擎启动时的默认模块加载阶段。 |
| `Plugins` → `Name`、`Enabled` | 当前插件启用时，也需要启用 `ModularGameplay`。`true` 对应的是这条依赖。 |

完整工程在哪里启用今天的插件？看 [Nexus.uproject 第 42～43 行](../../../../../Nexus.uproject#L42)。这次只读这两行，手写项目暂时不用建工程描述文件。

</details>

<details>
<summary>对照 S01 和本机 Lyra 原版</summary>

本课照 [S01 的插件描述](../../../../../Plugins/ModularGameplayActors/ModularGameplayActors.uplugin) 手写。[原版插件描述](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/ModularGameplayActors.uplugin#L17) 的 `Modules` 和 `Plugins` 两段相同。原版说明译为「提供与 Modular Gameplay 插件配合使用的基类」。S01 把说明聚焦到角色，并省略了 `EnabledByDefault`、网址等字段。

[原版 LyraCharacter.h 第 98 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L98) 还实现了多个接口。这一课只看它继承的父类 [AModularCharacter](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h#L15)。

</details>
