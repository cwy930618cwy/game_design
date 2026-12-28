# ShooterExplorer.uasset · 给谁加，给它加什么？

[回到操作步骤](../../../../00_先看这里_开启探索模式.md) · [查看插件为什么从已注册开始](../ShooterExplorer.uplugin.md)

在 UE 内容浏览器中打开插件 `ShooterExplorer` 根目录下同名的 **Game Feature Data** 数据资产。它保存了插件要执行的动作。本课只配了一条。

```text
Actions（动作列表）
└── [0] Add Components（添加组件）
    └── Component List（添加规则）
        └── [0]
            ├── Actor Class       = B_Hero_Default
            ├── Component Class   = B_ExplorerLight
            ├── Client Component  = 勾选
            └── Server Component  = 勾选
```

两个 `[0]` 都表示各自列表中的第一项。点开最里面的两个类型选择框，就能看到本课最重要的两个值。

| 属性 | 填什么 | 本课从哪里选 |
| --- | --- | --- |
| `Actor Class` | 接收组件的角色类 | 项目内容 `Characters/Heroes/B_Hero_Default`，包括这个类的子类。这里不选关卡里的某个实例。 |
| `Component Class` | 要创建的组件类 | 插件里的 [Blueprint/B_ExplorerLight](Blueprint/B_ExplorerLight.uasset.md)。 |
| `Client Component` 和 `Server Component` | 是否在客户端、服务端添加 | 两项保持引擎默认勾选，本课用单机。 |
| `Addition Flags` | 额外添加规则 | 保持默认值 `0`，没有额外限制。 |

## 我都没写开灯函数，谁帮我调的？

1. 你激活插件。引擎调用 `UGameFeatureAction_AddComponents::OnGameFeatureActivating`，传入这次激活的上下文。
2. 动作读取上面的表格，把角色类、灯组件类和添加选项传给组件管理器的 `AddComponentRequest`。管理器返回一份请求句柄，由动作保管。满足条件的已有角色和之后登记的角色都能获得这盏灯。
3. 你停用插件。引擎调用 `OnGameFeatureDeactivating`，传入这次停用的上下文。动作释放自己保存的句柄，本例的灯随之移除。两个回调都没有返回值。

角色能收到请求，是因为 `B_Hero_Default` 的继承链里有 [AModularCharacter](E:/ue5/game_design/code/Nexus/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp#L10)，它已把角色登记到组件管理器。

想对照源码，只需看 UE 5.6 的 [GameFeatureAction_AddComponents.h](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/GameFeatures/Source/GameFeatures/Public/GameFeatureAction_AddComponents.h) 和 [GameFeatureAction_AddComponents.cpp 第 132 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/GameFeatures/Source/GameFeatures/Private/GameFeatureAction_AddComponents.cpp#L132)。动作由引擎提供，数据由本课配置。
