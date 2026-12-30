# S02 第 30 课 · 在 UE 里哪一层选角色，哪一层填按键？

[上一课 · 29](./29_项目识别新类型_Config.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 31](./31_填写体验与游戏模式_B_LyraDefaultExperience.md)

**这一步**　打开完整的 [Nexus.uproject](../../../../../Nexus.uproject)，先检查角色和数据。已经存在的资源直接打开，不要重复新建。

**同一名英雄有两条线。** 一条让游戏模式知道“该生成谁”，另一条让生成出来的 Hero 知道“怎么响应按键”。现在逐个面板看。

## 1. 在角色蓝图上看组件

1. 按 **Ctrl + 空格**，进入 **内容 → Characters → Heroes**，打开 `B_SimpleHeroPawn`。如果只看到默认值，切到完整蓝图编辑器。
2. 点 **类设置**，看父类 `Character_Default`。模型、动画、移动、相机、角色扩展都从这一层继承。要在空工程自己做，右键 `Characters/Character_Default` 创建子蓝图并放到 Heroes 目录。
3. 选左侧组件树中类型为 **Lyra Hero Component** 的组件。自己建空蓝图时点 **添加组件** 搜索 Lyra Hero，只添加一个。
4. 右侧搜索 **Default Input Mappings**。展开两行，分别选择 `IMC_Default`、`IMC_MouseLook`，优先级均为 0。它们负责键盘与摇杆、鼠标视角。
5. 在组件树改选 **PawnExtensionComponent**。看 **Pawn Data**，这里应保持空，让本次生成时的 `SetPawnData` 写入。无需在事件图表接 BeginPlay。

## 2. 在数据资产里选类

进入 **内容 → Characters → Heroes → SimplePawnData**，双击同名数据资产。只看两个字段。

| 详情面板 | 当前选择 | 谁会读取 |
| --- | --- | --- |
| Pawn Class | `B_SimpleHeroPawn` | [第 26 课](./26_拿到要生成的类_GetDefaultPawnClassForController.md)返回角色类 |
| Input Config | `InputData_Hero` | [Hero 初始化输入](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L165)读取动作表 |

```text
SimplePawnData.PawnClass   → B_SimpleHeroPawn → Hero 组件 → 两份 IMC
SimplePawnData.InputConfig → InputData_Hero   → InputTag.Move 对应 IA_Move
```

S01 的 `B_Hero_Default` 仍然可以手动摆放。它预先选择了同一份配置，直接放进场景的实例仍然属于它自己的蓝图类。S02 改的是这份数据里“让 GameMode 自动生成时用哪个类”的字段，原来的输入表保留。

当你只是在已有主工程里阅读时，不用保存任何改动。自己新建时先编译并保存角色蓝图，再保存数据资产，下一课才去默认体验里选它。

**按文件查说明**　[B_SimpleHeroPawn.uasset](../Content/Characters/Heroes/B_SimpleHeroPawn.uasset.md) · [SimplePawnData.uasset](../Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset.md) · [B_LyraDefaultExperience.uasset](../Content/System/Experiences/B_LyraDefaultExperience.uasset.md)

---

[下一课 · 31　怎样把默认体验、游戏模式和关卡接起来？](./31_填写体验与游戏模式_B_LyraDefaultExperience.md)
