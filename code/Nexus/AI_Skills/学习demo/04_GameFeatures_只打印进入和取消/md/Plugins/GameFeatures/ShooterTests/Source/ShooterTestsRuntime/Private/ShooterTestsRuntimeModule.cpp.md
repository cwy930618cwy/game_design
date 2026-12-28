# ShooterTestsRuntimeModule.cpp · 模块入口

[查看文件](../../../../../../../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsRuntimeModule.cpp)。`IMPLEMENT_MODULE` 的第一个参数是 UE 提供的默认模块实现，第二个参数与插件描述里的模块名一致。编辑器可以一直载着这个模块，所以每局要执行的两句打印放在[子系统](ShooterTestsSubsystem.cpp.md)中。
