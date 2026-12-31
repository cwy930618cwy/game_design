# 第 15 课答疑 · W 和 InputTag.Move 怎么找到同一个 IA_Move？

[回到第 15 课](../../课堂记录/S01_从空白到角色移动/15_用标签找到输入动作.md) · [本课答疑](00_本课答疑.md) · [放大看图](../../Content/Input/15_两张表与同一个移动动作.svg)

**你在两个地方选了同一份 `IA_Move`。** 第 14 课告诉引擎「按 W，给哪个动作送值？」第 15 课告诉角色代码「我要处理移动，应该监听哪个动作？」两边的答案都是 `IA_Move`。

![左边 IMC_Default 的 W 和右边 InputData_Hero 的 InputTag.Move 都指向同一份 IA_Move。下方区分第 18 课的绑定和按键。](../../Content/Input/15_两张表与同一个移动动作.png)

**读图时，先用手挡住下面的第 18 课。** 左右两条箭头都指向绿色的资产。两张表各自保存了一份引用，彼此不用找对方。按 W 时也不需要先把 W 翻译成标签。

## 在你的编辑器里，怎样看出是同一个动作？

打开内容抽屉（Ctrl + 空格），做一次只看不改的对照。

| 打开哪一份 | 展开哪里 | 对照哪一格 |
| --- | --- | --- |
| 内容 → Input → Mappings → `IMC_Default` | 映射（Mappings）→ `IA_Move` | 下面有一行按键 `W`，换轴修改器放在这一行 |
| 内容 → `InputData_Hero` | Native Input Actions → 第 0 行 | Input Tag 是 `InputTag.Move`，同一行的 Input Action 是 `IA_Move` |

分别点两处动作资产旁的**放大镜**。两次都应定位到「内容 → Input → Actions → **IA_Move**」。就算另一个文件夹里也有同名资产，也要看两次定位到的是不是同一个文件。

我在 Myra 的 `L_Practice` 中只读核对了两行，两处引用的完整对象路径都是 `/Game/Input/Actions/IA_Move.IA_Move`。你做的 `InputData_Hero` 在「内容」根目录，路径为 `/Game/InputData_Hero`。第 16 课直接选这份就行，无需重建或移动。

## 为什么有这么多相似的名字？

把你刚填的那一行放回代码里看。

```text
InputData_Hero                       你双击打开的那份数据资产
└─ NativeInputActions                可以多次点「＋」的列表
   └─ [0]                            第一个格子，类型是 FLyraInputAction
      ├─ InputAction = IA_Move       找对这一行后，交回这份动作
      └─ InputTag    = InputTag.Move 用这个标签认出这一行
```

- **谁规定有这两格？** [Myra 的 LyraInputConfig.h](../../../../../Source/Myra/Input/LyraInputConfig.h#L9) 中，`FLyraInputAction` 定义一行的两个字段。`ULyraInputConfig` 在[第 30 行](../../../../../Source/Myra/Input/LyraInputConfig.h#L30)把这些行放进数组。你新建的 `InputData_Hero` 就是按这个类填好的一份数据。
- **下划线和点号是什么关系？** [Myra 的 LyraGameplayTags.cpp 第 6 行](../../../../../Source/Myra/LyraGameplayTags.cpp#L6) 把 C++ 名字 `LyraGameplayTags::InputTag_Move` 和编辑器里显示的 `InputTag.Move` 对应起来。两种写法表示同一个标签。注册标签这一步还没选动作，是你在第 0 行把两者配到了一起。

### 查表时，代码到底拿到了什么？

看 [Myra 的 LyraInputConfig.cpp 第 4～11 行](../../../../../Source/Myra/Input/LyraInputConfig.cpp#L4)。`FindNativeInputActionForTag` 逐行检查，关键判断就在这里。

```cpp
if (Row.InputAction && Row.InputTag == Tag) return Row.InputAction.Get();
```

把本次的值代进去读一遍。

1. 调用者要找「移动」，因此传入的 `Tag` 是 `InputTag.Move`。
2. 看第 0 行。左半句检查 **Input Action 有没有选资产**，你选了 `IA_Move`。右半句检查 **Input Tag 是不是传进来的标签**，两边都是 `InputTag.Move`。
3. 两个条件都满足，立刻把指向 `IA_Move` 的指针交给调用者。拿到的是**哪一个动作**。至于这次往哪个方向走，要等动作触发时才有输入值。

如果同一个标签填了多行，函数会返回第一条有效匹配。全部找完都没匹配，返回 `nullptr`，这次就没有动作可绑定。

## 第 18 课以后，按 W 才会发生什么？

**先绑定。** [第 16 课](../../课堂记录/S01_从空白到角色移动/16_用PawnData组合角色和输入.md)在 `SimplePawnData` 的 **Input Config** 里选 `InputData_Hero`。[第 17 课](../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md)让角色读到它。[第 18 课](../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md)里，Hero 给本地玩家启用 `IMC_Default`，再用移动标签查到 `IA_Move`，约定动作触发时调用 `Input_Move`。

**再按键。** 按照[第 14 课](../../课堂记录/S01_从空白到角色移动/14_把W映射到前进.md)的 YXZ 设置，只按 W 时，输入从 `(1, 0)` 换轴成 `(0, 1)`。此时 `Input_Move` 读出 Y 为 1，沿控制器朝向的前方添加移动输入。每次按 W 都可以直接触发已绑定的回调。

**不用改工程，想一道题。** 假如以后把前进键从 W 换成 P，哪张表要改？只改 `IMC_Default` 里的按键，保留换轴。P 仍然给 `IA_Move` 送值，代码仍然通过 `InputTag.Move` 找到它，`InputData_Hero` 一格都不用动。

## 回源码核对

| 想看哪一步 | 本机源码位置 |
| --- | --- |
| 引擎把按键和动作放在同一条映射里 | UE 5.6.1 · [FEnhancedActionKeyMapping 的 Action 与 Key](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedActionKeyMapping.h#L94)，[UInputMappingContext 的 Mappings](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Public/InputMappingContext.h#L82) |
| W 的 X 为什么能变成 Y | UE 5.6.1 · [UInputModifierSwizzleAxis::ModifyRaw_Implementation](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Private/InputModifiers.cpp#L441) 第 446～447 行交换 X 和 Y |
| 标签注册和查找 | Lyra · [InputTag_Move](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/LyraGameplayTags.cpp#L21) · [ULyraInputConfig::FindNativeInputActionForTag](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.cpp#L14)。Myra 第 15 课只保留原生动作表 |
| 谁接收返回的动作 | Lyra · [ULyraInputComponent::BindNativeAction](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L43) 第 46～48 行拿到动作才调用 `BindAction` |
| 谁启用映射、指定回调、处理方向 | Lyra · `ULyraHeroComponent` 的 [InitializePlayerInput 添加映射](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L266)、[绑定移动动作](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285) 和 [Input_Move](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L374) 第 391～399 行 |

本次已读取你保存的映射与标签配置。图下方的移动过程按原版 Lyra 源码和后续课程说明，本次没有在 Myra 中运行移动测试。

[下一问 · InputData_Hero 给代码判断什么？原版 Lyra 在哪里用它？](04_InputData_Hero在原版Lyra哪里用.md)
