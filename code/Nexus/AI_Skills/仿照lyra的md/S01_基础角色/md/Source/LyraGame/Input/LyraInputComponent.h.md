# LyraInputComponent.h · 把动作连接到回调

[S01 操作首页](../../../00_从蓝图新建角色.md)

[第 29 课 · 怎么把 IA_Move 绑定到 Input_Move？](../../../从零开始/29_怎么把IA_Move绑定到Input_Move_LyraInputComponent.h.md)

项目文件为 [Source/LyraGame/Input/LyraInputComponent.h](../../../../../../../Source/LyraGame/Input/LyraInputComponent.h)。Lyra 对照路径为 `Source/LyraGame/Input/LyraInputComponent.h`。

## 它在角色中负责什么

ULyraInputComponent 是项目默认的增强输入组件，英雄组件使用它完成动作绑定。

## 数据从哪里来

BindNativeAction 的 InputConfig 提供动作表，InputTag 选择动作，TriggerEvent 选择时机，Object 和 Func 指定接收者及方法。返回值为空。

## 从这里接着看

从 InputTag_Move 跟到英雄组件的 Input_Move。模板写在头文件里，调用处才能按目标方法类型实例化。

[LyraInputConfig.cpp](LyraInputConfig.cpp.md) · [LyraHeroComponent.cpp](../Character/LyraHeroComponent.cpp.md) · [DefaultInput.ini](../../../Config/DefaultInput.ini.md)

