# LyraPlayerController.cpp · J 键怎么接到 CommonGame？

[打开实现](../../../../Source/LyraGame/Player/LyraPlayerController.cpp) · [回到按键流程图](../../../01_怎么用CommonGame_按J让第二个玩家加入和离开.md)

## 第 9–20 行 · 让 J 键能调用方法

- 第 12 行 `Super::SetupInputComponent()` 让 UE 准备输入组件。
- 第 15 行 `IsPrimaryPlayer()` 使用 UE 控制器对首位玩家的判断。它没有读取上一课私有的 `PrimaryPlayer` 变量。
- 第 18 行 `BindKey` 的四个参数按顺序是按键 `J`、按下事件 `IE_Pressed`、接收事件的当前控制器 `this`、要执行的方法 `&ThisClass::ToggleSecondPlayer`。松开 J 不触发。

## 第 23–49 行 · 同一个方法走两个分支

[第 26 行](../../../../Source/LyraGame/Player/LyraPlayerController.cpp#L26) 的 `GetGameInstance<UCommonGameInstance>()` 获取 UE 已经创建的游戏实例，按父类类型使用它。游戏实例类型不匹配就直接返回。

[第 33 行](../../../../Source/LyraGame/Player/LyraPlayerController.cpp#L33) 先问“上一次创建的 B 还在吗？”第一次为空，跳到第 42 行。第二次如果取到了 B，就执行第 36 行，移除 B 并返回。第 38 行的 `return` 防止刚移除 B 又立刻创建一个。

| 第 49 行的值 | 方向 | 谁提供，做什么 |
| --- | --- | --- |
| `UserId` | 输入 | 第 42 行根据平台用户索引 `1` 获取。示例假设 A 使用索引 `0`。 |
| `ErrorString` | 输出 | 第 45 行准备的字符串，创建失败时 UE 可写入原因。 |
| `true` | 输入 | 立即尝试为新加入的人创建玩家控制器。 |
| `ULocalPlayer*` | 返回 | 成功返回 B，失败返回空指针。结果存入 `SecondPlayer`。 |

第 36 行的 `RemoveLocalPlayer(ExistingPlayer)` 接收 B 的指针，返回是否成功移除。示例使用已保存的玩家对象，随后清除控制器里的弱引用。详见[上一课的移除逻辑](../../../Plugins/CommonGame/Source/Private/CommonGameInstance.cpp.md)。
