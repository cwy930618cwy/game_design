# ShooterTestsRuntime.Build.cs · 构建依赖

[查看文件](../../../../../../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/ShooterTestsRuntime.Build.cs)。构建工具把当前目标作为 `Target` 传进构造函数。`Engine` 提供游戏实例子系统，`GameFeatures` 提供状态监听接口，`Core` 和 `CoreUObject` 提供日志、字符串与对象系统。插件在自己的构建文件里声明依赖，主项目不用添加打印代码。
