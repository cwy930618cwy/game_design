# LyraPlayerController.h · 谁记住了 B？

[打开头文件](../../../../Source/LyraGame/Player/LyraPlayerController.h) · [回到按 J 的例子](../../../01_怎么用CommonGame_按J让第二个玩家加入和离开.md)

| 行号 | 声明 | 为什么写 |
| --- | --- | --- |
| 3–7 | `PlayerController.h`、生成头文件、`class ULocalPlayer;` | 引入 UE 的控制器基类，让头文件能声明指向本地玩家的弱引用。 |
| 10–13 | `ALyraPlayerController : public APlayerController` | 游戏模式选择这个类以后，UE 会创建它的实例。 |
| 17 | `SetupInputComponent() override` | UE 初始化输入时调用。没有参数和返回值，负责绑定 J。 |
| 21 | `ToggleSecondPlayer()` | J 按下时执行。没有参数和返回值，负责选择加入或离开。 |
| 24 | `TWeakObjectPtr<ULocalPlayer> SecondPlayer` | 保留第一次创建的 B，方便下一次按键取回。弱引用不延长玩家对象的寿命。 |

`PrimaryPlayer` 属于[游戏实例](../../../../Plugins/CommonGame/Source/Public/CommonGameInstance.h#L40)，记录主玩家 A。`SecondPlayer` 属于 A 的控制器，记录由 J 键邀请的 B。两者各有自己的用途。

[接着看两个方法的实现](LyraPlayerController.cpp.md)
