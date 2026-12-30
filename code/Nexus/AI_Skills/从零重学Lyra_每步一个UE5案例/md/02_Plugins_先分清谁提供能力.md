# Plugins · 先分清谁提供能力

[返回首页](../00_新项目先读我.md) · [旧工程插件目录](E:/ue5/game_design/code/Nexus/Plugins) · [旧项目描述](E:/ue5/game_design/code/Nexus/Nexus.uproject)

## 旧工程里的三个项目插件

| 名字 | 旧工程里做了什么 | 新课什么时候见 |
| --- | --- | --- |
| [ModularGameplayActors](E:/ue5/game_design/code/Nexus/Plugins/ModularGameplayActors) | 给 Character、Pawn、GameMode、GameState、PlayerController、PlayerState 提供模块化父类 | 写 `ALyraCharacter` 前。打开蓝图看父类，再用一个只给指定角色加灯的例子理解扩展 |
| [CommonGame](E:/ue5/game_design/code/Nexus/Plugins/CommonGame) | 当前教学版保留 `UCommonGameInstance` 和 `ACommonPlayerController` 两个父类，控制器沿用模块化父类 | 接入游戏实例和控制器时再讲。先在项目设置中认出游戏实例，再去模式默认值看控制器 |
| [UEBridgeMCP](E:/ue5/game_design/code/Nexus/Plugins/UEBridgeMCP) | 旧工程的编辑器工具，帮助助手查询正在打开的关卡、创建或调整实例 | 新项目接入后，第一件事是读项目名和当前地图，再只操作本课目标。没有它也能按步骤手动学习 |

## 一个角色和一盏灯，把名称分清

```text
引擎 ModularGameplay
    提供 GameFrameworkComponentManager、初始化接口和组件请求
                ↑
项目 ModularGameplayActors
    提供能接入这些机制的角色等父类
                ↑
项目 LyraGame
    ALyraCharacter 继承 AModularCharacter
                ↑
练习蓝图
    玩家 A 与练习角色 B 可以来自同一个父类
```

将来做小实验时，先让 A 和 B 并排站好。把添加灯的请求发给一个共同的、已经注册为接收者的类，两个匹配实例都会受到影响。再把目标缩小到 A 所属的专用子类，只看 A 亮。**按键由谁按，和请求的目标类覆盖谁，是两个问题。** 若目标只是切换 A 身上的灯，直接控制 A 自己的组件即可。

## 哪些能力由引擎提供

| 功能 | 在下一套课中的可见案例 |
| --- | --- |
| Enhanced Input | 在映射里改一个键，玩家控制方向随映射变化 |
| GameplayTags 模块 | 在输入配置的标签下拉框选 `InputTag.Move`，通过同一动作连接键盘和角色 |
| ModularGameplay | 同一类两个角色一起响应组件请求，收回请求后观察组件的变化 |
| GameFeatures | 当场景已能正常启动，再让一个功能随玩法进入和退出。用灯亮和熄灭表示效果 |
| GameplayAbilities | 后续单独做一个按键技能。启用插件只代表模块可用，还需要组件、授予和激活 |

旧工程的 `GameFeatures/GameFeatureAction_AddInputContextMapping.h` 只定义了输入映射与优先级结构。旧版 Hero 直接应用映射。旧 S02 的体验组件只演示加载体验资源和广播，完整 Game Feature 启停、技能、装备都要另开课程。

## 新项目重建的顺序

1. 基础关卡与形状练习无需 Lyra 游戏插件。先让学生在编辑器里有东西可看。
2. 用到某个 Lyra 父类时，再对照原版构建该部分。分清 `.uplugin` 的模块声明、`.uproject` 的启用项、`Build.cs` 的编译依赖。三处各有用途。
3. 引擎自带插件用新项目自己的「编辑 → 插件」启用。新工程不引用旧工程磁盘上的 DLL、Binaries、Intermediate，也不整包搬 Nexus 的 Plugins。
4. 编辑器连接独立处理。旧工程的 MCP 连接不会自动代表新工程已经连好。同时打开两个项目时，先确认服务返回的工程路径和世界名。不能确认目标时，只讲操作，不往旧场景里下指令。
