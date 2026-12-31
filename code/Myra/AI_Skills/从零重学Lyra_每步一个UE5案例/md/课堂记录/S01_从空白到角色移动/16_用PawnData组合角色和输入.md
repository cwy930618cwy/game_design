# 第 16 课 · 用PawnData组合角色和输入

[上一课](15_用标签找到输入动作.md) · [S01 总入口](00_明天从这里开始.md) · [课堂目录](../00_课堂目录.md) · [本课答疑](../../答疑/16_用PawnData组合角色和输入/00_本课答疑.md)

**目标**　用一份资产同时选出角色蓝图和输入配置。

1. 关闭 UE，在 Character 下新建 LyraPawnData.h，按本课代码写完后编译。这个类只有属性，暂时无需单独实现文件。
2. 按 **Ctrl + 空格**，进入「内容 → Characters → Heroes」，新建文件夹 `SimplePawnData`。在其中右键空白处 → **其他 → 数据资产**。在「选择数据资产实例的类」窗口搜 `Lyra`，选 `LyraPawnData`（可能显示 `Lyra Pawn Data`）。资产也命名为 `SimplePawnData`。
3. 双击 `SimplePawnData`，在「细节」里找两行自定义属性。**Pawn Class**（源码 `PawnClass`）选择第 11 课的 `B_SimpleHeroPawn`，**Input Config**（源码 `InputConfig`）选择第 15 课的 `InputData_Hero`。按 Ctrl + S 保存。
4. 点 **Input Config** 旁的放大镜，在内容浏览器中找到并打开该资产。核对 `InputTag.Move` 对应 `IA_Move`。如果找不到 `B_SimpleHeroPawn`，先确认你展开的是 **Pawn Class** 这一格，再检查子蓝图父类和编译结果。

**读代码**　`TSubclassOf<APawn>` 让你选择一种身体的类，`TObjectPtr<ULyraInputConfig>` 引用一份已经创建的配置。本组身体已经手放，改 Pawn Class 不会替换关卡实例。第 17 课先让身体读到输入配置。

## 本课代码清单

[本课增量源码包](配套/16_源码.zip) · [统一编译方法](00_明天从这里开始.md#build)

- [Source/Myra/Character/LyraPawnData.h](../../Source/Myra/Character/LyraPawnData.h.md#s16)

包内路径从 Myra 根目录算起。只新增缺少的文件，已有文件对照本课版本合并。相同文件只用进度对应的版本。

[直接进入第 17 课](17_角色数据与四个初始化状态.md)

