# LyraGameplayTags.h · 先给四个阶段起名字

[打开示例代码](../../../Source/LyraGame/LyraGameplayTags.h) · [你的手写版第 13 行](../../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.h#L13) · [原版 Lyra 第 28 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/LyraGameplayTags.h#L28)

只抽出角色初始化用到的四个声明。移动、鼠标和手柄输入的标签没有放进来。

| C++ 名称 | 读这一步时要问什么 |
|---|---|
| `InitState_Spawned` | 扩展组件能取得所属 Pawn 吗？ |
| `InitState_DataAvailable` | 这个角色的数据和所需的控制器就位了吗？ |
| `InitState_DataInitialized` | 同一角色上已登记的所有功能都拿到数据了吗？ |
| `InitState_GameplayReady` | 扩展组件允许进入最后一步了吗？ |

`UE_DECLARE_GAMEPLAY_TAG_EXTERN` 接收变量名，向其他源文件声明这个标签。它没有函数返回值。具体字符串在 [LyraGameplayTags.cpp](./LyraGameplayTags.cpp.md) 中定义。想看请求时怎么用，直接打开[角色扩展组件第 43 行](../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L43)。

[回到入口和调用图](../../00_从灯到角色_先看这里.md) · [跟角色 A 走一遍](../../01_角色什么时候能进GameplayReady.md)
