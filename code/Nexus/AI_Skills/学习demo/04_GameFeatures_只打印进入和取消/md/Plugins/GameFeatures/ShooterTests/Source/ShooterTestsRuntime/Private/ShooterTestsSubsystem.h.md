# ShooterTestsSubsystem.h · 谁通知插件？

[查看声明](../../../../../../../Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsSubsystem.h)。`UGameInstanceSubsystem` 让 UE 负责创建和清理这个对象。`IGameFeatureStateChangeObserver` 让它能接收插件状态通知。

`Initialize` 接收 UE 的子系统集合，登记监听。`Deinitialize` 无参数，移除监听。`ShooterTestsURL` 保存自己的地址，避免其他插件切换时误打印。[接着看两个通知](ShooterTestsSubsystem.cpp.md)。
