# Config · 先有对象，再让配置指向它

[返回首页](../00_新项目先读我.md) · [Lyra Config](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Config)

**先看 [Myra 的实际配置](../../../Config)，再对照 Lyra。** 做出第一张图以后，才有一张可选的图。写出自定义类并能在编辑器中找到以后，才把默认类切过去。

## 迁移时 Myra 的设置

| 项目 | 文件中读到的值 | 怎么验证 |
| --- | --- | --- |
| 编辑器启动地图与游戏默认地图 | [DefaultEngine.ini](../../../Config/DefaultEngine.ini#L4) 两项都指向 `/Game/L_Practice.L_Practice` | 重开工程看地图标签，独立运行时再查游戏默认地图。保留已有的 MainMap |
| 全局游戏模式 | Myra 的 DefaultEngine.ini 未显式指定 `GlobalDefaultGameMode` | 先看练习图的「世界设置 → GameMode Override」，再看运行中的实际对象 |
| 角色碰撞 | [DefaultEngine.ini](../../../Config/DefaultEngine.ini#L97) 定义 `LyraPawnCapsule` 和 `LyraPawnMesh` | 与角色构造函数核对名称，用练习图的路障检查碰撞 |
| 默认输入 | [DefaultInput.ini](../../../Config/DefaultInput.ini#L79) 指定 `EnhancedPlayerInput` 和 `EnhancedInputComponent` | 等到第 18 课自定义输入组件编译成功，再按[输入课说明](Config/DefaultInput.ini.md)调整 |

这些值来自配置文件。蓝图和关卡可能另有覆盖，运行结果需在 C 盘的编辑器中复核。

## 对照 Lyra 的五份配置文件

### 1. [DefaultEngine.ini](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultEngine.ini)

| 什么时候遇到 | Lyra 配置项 | 依赖与画面 |
| --- | --- | --- |
| 想重开工程回到刚做的练习图 | `EditorStartupMap` | 地图先保存。下次打开时看地图标签 |
| 让本局使用自己的出生规则 | `GlobalDefaultGameMode` | 先在单张练习图配好再决定是否推广到整个项目。地图覆盖优先 |
| 让组件知道初始化阶段先后 | `GameInstanceClass` → `B_LyraGameInstance_C` | 原生父类在 [ULyraGameInstance::Init](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraGameInstance.cpp#L97) 注册四个阶段 |
| 让体验通过 ID 找到配置 | `AssetManagerClassName` → `LyraAssetManager` | [ULyraAssetManager::Get](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraAssetManager.cpp#L40) 使用 `Cast` 检查管理器类型，失败时记录致命错误 |
| 让地图有自己的体验选择 | `WorldSettingsClassName` → `LyraWorldSettings` | 在世界设置面板看体验字段，已有地图需重新打开观察 |
| 让胶囊挡路、外观不重复挡路 | `LyraPawnCapsule`、`LyraPawnMesh` 和自定义通道 | 与角色构造函数使用的名称配套。在练习图用路障看结果 |

Lyra 的游戏实例和默认游戏模式指向自己的蓝图，见原版第 66～67 行。Myra 的第 17 课使用自己的原生游戏实例，见[分课说明](Config/DefaultEngine.ini.md)。保留 Myra 自己的渲染、平台、音频和设备设置。

### 2. [DefaultGame.ini](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultGame.ini)

保留 [Myra 的项目设置](../../../Config/DefaultGame.ini)。Lyra 第 65 行对 `LyraExperienceDefinition` 启用蓝图类扫描，目录包含 `/Game/System/Experiences`。讲到体验时，按 Myra 已有的原生类和实际资源目录设置，再给体验选择自己的 PawnData。

如果模式里指定的默认体验找不到，先看「新蓝图的父类、所在文件夹、是否扫描蓝图类、资产名与选择逻辑是否一致」。选了地图上的体验，也仍要能查到它的主资产 ID。

### 3. [DefaultInput.ini](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultInput.ini)

Lyra 第 32～33 行使用 `LyraPlayerInput` 和 `LyraInputComponent`。[ULyraHeroComponent::InitializePlayerInput](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L274) 会把实际组件转成 `ULyraInputComponent`。第 18 课如果角色能出生却对 W 没反应，先检查 Myra 的默认输入组件类和实际创建的组件类型。

### 4. [DefaultEditor.ini](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultEditor.ini)

原版有 CommonUI 和 UMG 的编辑器设置。玩家出生规则要去看当前地图和游戏模式。

### 5. [DefaultEditorPerProjectUserSettings.ini](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultEditorPerProjectUserSettings.ini)

原版有内容浏览器的界面偏好。Myra 目前无需额外创建此文件。

## 最容易填错的四个位置

```text
世界设置里的 GameMode Override      选游戏模式类
世界设置里的默认体验                 选体验蓝图类
体验里的 Default Pawn Data          选数据资产
角色数据里的 Pawn Class              选角色类
```

每次只改当前练习需要的那一项。新工程的 `/Script/模块名.类名` 必须对应已创建的原生类，`/Game/` 指向本工程的 Content。Lyra 的 `/Script/LyraGame` 路径不能直接填进 Myra。
