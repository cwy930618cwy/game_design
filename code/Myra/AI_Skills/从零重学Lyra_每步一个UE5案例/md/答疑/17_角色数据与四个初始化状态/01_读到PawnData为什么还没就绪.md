# 有数据日志时，组件是否已经完成初始化

[本课答疑](00_本课答疑.md) · [回到第 17 课](../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md) · [答疑总目录](../00_答疑目录.md)

不一定。SetPawnData 收到数据就能打印日志。要判断进度，可以在 [扩展组件的实现](../../Source/Myra/Character/LyraPawnExtensionComponent.cpp.md#s17) 的 CheckDefaultInitialization 里观察 GetInitState()。

| 看到的状态 | 接下来查什么 |
| --- | --- |
| 空 | 游戏实例有没有登记四个状态，组件是否已登记功能并尝试进入 Spawned |
| Spawned | 选中关卡实例，检查 Practice Pawn Data |
| DataAvailable | 打开 SimplePawnData，确认 Input Config 已填 InputData_Hero |
| GameplayReady | 扩展组件已完成本课的准备，Hero 另有自己的初始化进度 |

第 17 课还没有接入 Hero，W 不能走属于预期。第 18 课再看 Hero 的日志。

