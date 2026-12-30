# Character_Default · 用 C++ 角色创建蓝图

[第 07 课 · 创建蓝图](../../课堂记录/07_用LyraCharacter创建角色蓝图.md) · [第 08 课 · 方块外形](../../课堂记录/08_给角色加上方块外形.md)

两课都修改同一个蓝图。资产通过内容抽屉创建，磁盘位置为 `Content/Characters/Character_Default.uasset`，编辑器资源路径为 `/Game/Characters/Character_Default`。

| 选中哪里 | 要查什么 | 值从哪里来 |
| --- | --- | --- |
| 类设置 | 父类 LyraCharacter | [LyraCharacter.h](../../Source/Myra/Character/LyraCharacter.h.md) 的原生类声明 |
| 根胶囊 | 半径 40、半高 90 | [LyraCharacter.cpp](../../Source/Myra/Character/LyraCharacter.cpp.md) 的构造函数 |
| 角色移动组件 | CharacterMovementComponent | 引擎 ACharacter 已创建 |
| BodyMarker | 根胶囊下的静态网格体，Cube，缩放 0.6、0.6、1.6，NoCollision | 第 08 课在蓝图中添加 |

在独立临时工程中已通过 UE 5.6.1 编译、保存并重开验证。课程包中不带此资产，它要在你自己的 Myra 里亲手创建。
