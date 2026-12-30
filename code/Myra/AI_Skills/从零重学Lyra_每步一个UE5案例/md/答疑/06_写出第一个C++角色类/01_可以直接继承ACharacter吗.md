# 第 06 课答疑 01 · 可以直接继承 ACharacter 吗？

[本课答疑](00_本课答疑.md) · [回到第 06 课](../../课堂记录/06_写出第一个C++角色类.md) · [全部答疑](../00_答疑目录.md)

**可以。** 如果你只想做出第 07、08 课的方块角色，直接继承 `ACharacter` 就够了。你现在的 `ALyraCharacter` 也继承了它，中间经过了 `AModularCharacter`。

```text
直接继承    ACharacter → ALyraCharacter
当前写法    ACharacter → AModularCharacter → ALyraCharacter
```

箭头从父类指向子类。两条路线都可以创建 `Character_Default` 蓝图。

## 哪一层给了你胶囊？

打开你写的 [LyraCharacter.cpp](../../../../../Source/Myra/Character/LyraCharacter.cpp)。这行做了两件事。

```cpp
// 先拿到父类已经创建的胶囊，再把半径设为 40 厘米，半高设为 90 厘米。
GetCapsuleComponent()->InitCapsuleSize(40.0f, 90.0f);
```

[引擎的 ACharacter 构造函数](<D:/ue5/Epic Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L76>) 已经创建了胶囊，稍后又创建了[角色移动组件](<D:/ue5/Epic Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L110>)。所以两种继承写法都能取得胶囊、调整尺寸、继续做蓝图。至于按 W 能不能走，还需要玩家控制和输入绑定。

## 多一层 AModularCharacter 有什么用？

假设以后开启一个玩法，要给所有符合条件的角色加一盏灯，关闭玩法时再撤掉它。组件管理器需要知道哪些角色愿意接收扩展。你项目中的 [ModularCharacter.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp) 已经处理了三个时刻。

| 什么时刻 | 哪个方法 | 它做了什么 |
| --- | --- | --- |
| 初始化组件之前 | `PreInitializeComponents()` | 用 `AddGameFrameworkComponentReceiver(this)` 登记当前角色 |
| 开始游戏时 | `BeginPlay()` | 发送 `GameActorReady` 事件，通知正在监听的扩展 |
| 结束游戏时 | `EndPlay()` | 用 `RemoveGameFrameworkComponentReceiver(this)` 取消登记 |

其中 `this` 指正在执行这段代码的那个角色。登记本身不会让灯出现，玩法还要发出添加组件的请求。直接继承 `ACharacter` 也能在蓝图中手动加灯，或自行补上这三个环节。

## 想直接继承时，具体改哪里？

这里只做对照，无需改动现有工程。对照 [LyraCharacter.h](../../../../../Source/Myra/Character/LyraCharacter.h)，只有下面两处不同。

```diff
-#include "ModularCharacter.h"
+#include "GameFramework/Character.h"

-class MYRA_API ALyraCharacter : public AModularCharacter
+class MYRA_API ALyraCharacter : public ACharacter
```

保留 `LyraCharacter.generated.h` 作为最后一条 include。第 06 课的构造函数和 `Super(ObjectInitializer)` 都可以原样保留。UE 生成的 `Super` 会指向你声明的直接父类。若整个 Myra 模块都不再使用该插件的类型，才可以从 [Myra.Build.cs](../../../../../Source/Myra/Myra.Build.cs) 去掉对应的模块依赖。

**当前项目建议保留原写法。** 你的目标是跟着 Lyra 学习，配套插件和依赖都已就位。第 07 课在蓝图里看到的胶囊和移动组件来自 `ACharacter`，以后组件扩展时再回来看中间这层。
