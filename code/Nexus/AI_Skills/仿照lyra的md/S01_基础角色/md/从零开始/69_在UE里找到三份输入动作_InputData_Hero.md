# 第 69 课 · 在 UE 里怎么对上按键、动作和标签？

[上一课 · 68](./68_绑定结束后谁会收到消息_BindInputsNow.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 70](./70_把两条配置接到角色_B_Hero_Default.md)

**这节不用写代码。** 手写目录只有练习源码和配置。要看资源，打开完整的 [Nexus.uproject](../../../../../Nexus.uproject)。先只查一条线，W 为什么能找到 `Input_Move`。项目已有资源，照着看即可。

## 1. 找 W 对应的动作

1. 在 UE 里按 **Ctrl + 空格**，打开内容侧滑菜单。点左侧的 **内容（Content）** 根目录，再进入 **Input**。
2. 双击 `IMC_Default`。展开 **Mappings（映射）**，找到动作 `IA_Move`，继续展开查看按键 W、A、S、D。
3. 沿 W 这一项展开 **Modifiers（修饰符）**。看它怎样把按键分量放到前后轴。`Swizzle Input Axis Values` 负责调换轴，`Negate` 负责取反。第 64 课的 `(0,1)` 就是前向输入的例子。
4. 用动作旁的放大镜定位 `Input/Actions/IA_Move`，双击查看 **Value Type**。回调按二维向量 `FVector2D` 读取左右和前后。

到这里，先记住一个名字 **IA_Move**。IMC 解决的是“按了哪个键，会产生哪个动作”。

## 2. 再查代码用的标签

返回 **内容 → Input**，双击 `InputData_Hero`，展开 **Native Input Actions**。点开每个数组元素，看清两列。下面按功能列出，实际数组下标无需相同。

| 动作资产 Input Action | 标签 Input Tag | 在哪份映射中找按键 | 第 67 课的回调 |
| --- | --- | --- | --- |
| `IA_Move` | `InputTag.Move` | `IMC_Default` | `Input_Move` |
| `IA_MouseLook` | `InputTag.Look.Mouse` | `IMC_MouseLook` | `Input_LookMouse` |
| `IA_Look` | `InputTag.Look.Stick` | `IMC_Default` | `Input_LookStick` |

如果在自己的空白输入配置里练习，先点数组右侧的 **+** 只加一项，展开这一行。`Input Action` 选 `IA_Move`，`Input Tag` 展开 `InputTag → Move`。主项目原有的行不要再加一遍。

## 3. 为什么两处都出现 IA_Move

```text
编辑器这一边   W ── IMC_Default ──────→ IA_Move
                                        ↑ 同一个动作资产
代码这一边     InputTag.Move ── 查表 ────┘
                                  ↓
                           绑定到 Hero.Input_Move
```

如果只想把前进键换成其他键，改映射里的按键即可，回调名和移动标签都可以保留。若按键能触发动作、标签却查不到同一份资产，[绑定方法](../../../../../Source/LyraGame/Input/LyraInputComponent.h#L22)就接不到这条输入。

可回看 [InputData_Hero 说明](../Content/Input/InputData_Hero.uasset.md) 和 [第 67 课的五个参数](./67_把三个动作接到函数_BindNativeAction.md)。下一页把这两条线接到同一个角色上。

**对照源码**　[Nexus · LyraInputConfig.cpp 第 7 行](../../../../../Source/LyraGame/Input/LyraInputConfig.cpp#L7) · [Lyra 原版第 14 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.cpp#L14) · [按文件查说明](../Source/LyraGame/Input/LyraInputConfig.cpp.md)

---

[下一课 · 70　在蓝图里，Pawn Data 和按键映射分别填在哪？](./70_把两条配置接到角色_B_Hero_Default.md)
