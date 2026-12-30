# Config · 先有对象，再让配置指向它

[返回首页](../00_新项目先读我.md) · [旧工程 Config](E:/ue5/game_design/code/Nexus/Config)

**空白项目第一课，保留新项目自己的配置。** 做出第一张图以后，才有一张可选的图。写出自定义类并能在编辑器中找到以后，才把默认类切过去。

## 旧项目实际记录和早期教程的差异

| 项目 | 本次整理时旧工程的值 | 新工程怎么处理 |
| --- | --- | --- |
| 编辑器启动地图 | `/Game/MainMap.MainMap` | 自己新建练习图后，用「编辑 → 项目设置 → 地图和模式 → 编辑器启动地图」选择 |
| 游戏默认地图 | `/Game/MainMap.MainMap` | 需要独立运行进入这张图时，才选游戏默认地图。编辑器里播放当前地图不用先改这一项 |
| 全局游戏模式 | `/Script/Engine.GameModeBase` | 初期保留新项目现有值。教学先只改练习图的「世界设置 → GameMode Override」 |
| 项目后备角色数据 | `DefaultPawnData=None` | 新建自己的 PawnData 后，先在体验蓝图里明确选择。后备值可以继续留空 |
| 体验扫描 | `/Game/System/Experiences` | 等体验类与自定义资产管理器就绪，再设置扫描规则并在新项目中创建那份体验 |
| 老教程里的地图目录、额外鼠标映射 | 旧课出现过 `/Game/self/maps/MainMap` 和 `IMC_MouseLook` | 新课程从空白创建一张图、一份映射。第一课不依赖这两个名字 |

这些值来自旧配置文本。单张地图可能另有覆盖，实际运行结果要在将来对应实操课观察。不要把本表原样粘进新项目。

## 五份配置文件分别管什么

### 1. [DefaultEngine.ini](E:/ue5/game_design/code/Nexus/Config/DefaultEngine.ini)

| 什么时候遇到 | 旧项目配置项 | 依赖与画面 |
| --- | --- | --- |
| 想重开工程回到刚做的练习图 | `EditorStartupMap` | 地图先保存。下次打开时看地图标签 |
| 让本局使用自己的出生规则 | `GlobalDefaultGameMode` | 先在单张练习图配好再决定是否推广到整个项目。地图覆盖优先 |
| 让组件知道初始化阶段先后 | `GameInstanceClass` → `LyraGameInstance` | 类要存在，`Init` 才能注册四个阶段 |
| 让体验通过 ID 找到配置 | `AssetManagerClassName` → `LyraAssetManager` | 配套代码里使用 `CastChecked`。启用依赖它的模式前就要选好类型 |
| 让地图有自己的体验选择 | `WorldSettingsClassName` → `LyraWorldSettings` | 在世界设置面板看体验字段，已有地图需重新打开观察 |
| 让胶囊挡路、外观不重复挡路 | `LyraPawnCapsule`、`LyraPawnMesh` 和自定义通道 | 与角色构造函数使用的名称配套。在练习图用路障看结果 |

旧项目还含渲染、平台、音频和设备设置。它们不决定第一课能否做出一张基础地图，保留新项目自身选择。

### 2. [DefaultGame.ini](E:/ue5/game_design/code/Nexus/Config/DefaultGame.ini)

项目身份保留新工程自己的值。资产管理设置里，体验类型为 `LyraExperienceDefinition`，以实际原生类为基类，扫描蓝图类。旧工程另有 `GameFeatureData` 的 `/Game/Unused` 占位设置，将来做到插件时再按实际目录设计。

如果模式里指定的默认体验找不到，先看「新蓝图的父类、所在文件夹、是否扫描蓝图类、资产名与选择逻辑是否一致」。选了地图上的体验，也仍要能查到它的主资产 ID。

### 3. [DefaultInput.ini](E:/ue5/game_design/code/Nexus/Config/DefaultInput.ini)

旧工程的 `DefaultPlayerInputClass` 为 `EnhancedPlayerInput`，`DefaultInputComponentClass` 为 `LyraInputComponent`。自定义输入组件尚未建立时，沿用项目现有类型。接入 Hero 时再到「项目设置 → 输入」指定。旧代码会把实际输入组件转成 `ULyraInputComponent`，类型不匹配可能出现「能出生但 W 没反应」。

### 4. [DefaultEditor.ini](E:/ue5/game_design/code/Nexus/Config/DefaultEditor.ini)

含简单地图、蓝图编辑和预览场景设置。`SimpleMapName` 不负责决定玩家从哪里出生。

### 5. [DefaultEditorPerProjectUserSettings.ini](E:/ue5/game_design/code/Nexus/Config/DefaultEditorPerProjectUserSettings.ini)

旧工程记录内容浏览器的选中路径。它不参与选择体验、角色或输入。

## 最容易填错的四个位置

```text
世界设置里的 GameMode Override      选游戏模式类
世界设置里的默认体验                 选体验蓝图类
体验里的 Default Pawn Data          选数据资产
角色数据里的 Pawn Class              选角色类
```

每次只改当前练习需要的那一项。新工程的 `/Script/模块名.类名` 必须对应已创建的原生类，`/Game/` 指向本工程的 Content。文档中的旧路径只供辨认。
