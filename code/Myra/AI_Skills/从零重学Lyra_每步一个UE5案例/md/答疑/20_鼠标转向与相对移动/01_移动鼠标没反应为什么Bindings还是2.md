# 第 20 课答疑 · 移动鼠标没反应，为什么日志还是 Bindings=2？

[本课答疑](00_本课答疑.md) · [回到第 20 课](../../课堂记录/S01_从空白到角色移动/20_鼠标转向与相对移动.md)

**第一次检查时，`IMC_Default` 里缺了鼠标映射。复查时已经补好并保存，不用再加一行。** 现在直接[检查视角是否转动](#test)。如果依然不动，可以[在游戏画面里看鼠标值](#debug)。

当时表里只有 W、D、A、S，四个键都给了 `IA_Move`。虽然 `IA_Look_Mouse` 和标签都已配置，鼠标仍然没有对应的动作。下面保留补映射的步骤，方便以后对照。

## 先找对「＋」

1. 如果正在运行，先停止。按 **Ctrl + 空格**，进入 **内容 → Input → Mappings**，双击 **IMC_Default**。
2. 把 `IA_Move` 左边的小三角收起来。找到上一层 **「映射」** 标题旁的 **＋**，鼠标停上去，提示 **「添加操作映射」** 就点它。若加号变灰，先找已有的空白动作行，直接填那一行。
3. 在新出现的空白动作栏里搜 `Look`，选 **IA_Look_Mouse**。它和 `IA_Move` 应该平级。
4. 展开 **IA_Look_Mouse**，点下面按键栏的**下拉箭头**，搜 `XY`，选 **鼠标XY 2D轴**（Mouse XY 2D-Axis）。这一行同时接收左右和上下。「修改器」先留空，按 **Ctrl + S** 保存。

对照下面的层级检查。第 19 课给 `IA_Move` 加键时用的是第二个「＋」，这一次用最上面的「＋」。

```text
映射                              ＋  ← 点这里，新建一组动作
├─ IA_Move                       ＋  ← 这里给移动动作加键
│  ├─ W
│  ├─ D
│  ├─ A
│  └─ S
└─ IA_Look_Mouse
   └─ 鼠标XY 2D轴
```

如果误点了 `IA_Move` 旁的「＋」，只移除刚多出的空白按键行，保留原来的 WASD 和修改器。

<a id="test"></a>

## 怎样算修好了？

回到 **L_Practice**，点绿色「运行」，在游戏画面里单击一次。先松开键盘，把鼠标往右移，观察前方白色路障是否往画面左边移。再上下移动，观察地面和天空的占比是否变化。**不用等日志变成 3。**

- **能转，但上下反了**　停止后再按[第 20 课第 4 步](../../课堂记录/S01_从空白到角色移动/20_鼠标转向与相对移动.md)只对 Y 加「否定」。能转但太快时再调「标量」。
- **W 能走，鼠标仍没反应**　停止后重新打开 `IMC_Default`，核对鼠标键在 `IA_Look_Mouse` 下面。再看 `InputData_Hero` 的第 1 行是否选中了同一份动作。
- **W 也不动**　先确认正在「运行」并点进游戏画面，再查[第 18 课的角色接管和输入设置](../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md)。

<a id="debug"></a>

## 仍然不转，怎样看鼠标值？

1. 在「运行」的游戏画面里单击，按 **Esc 下方的波浪号键**打开控制台。输入 `showdebug enhancedinput`，按 **Enter**，回到游戏画面。
2. 找到 `IMC_Default` 和 `IA_Look_Mouse`。持续左右移动鼠标几秒，同时看动作旁的数值和触发状态。停住时鼠标增量回到 0 是正常的。
3. 如果只看到 `IA_Move`，检查运行时使用的映射表。若能看到 `IA_Look_Mouse` 但数值一直为 0，先确认控制台已收起，重新单击游戏画面再移动。若出现 `Triggered` 且数值变化，说明动作已收到输入，下一步查 `Input_LookMouse` 回调与[第 10 课相机](../../课堂记录/S01_从空白到角色移动/10_让相机跟随角色.md)。
4. 再执行一次 `showdebug enhancedinput`，收起增强输入调试信息。

## 为什么日志看起来正常？

补映射前后的运行日志都是 `S01 Hero Config=InputData_Hero Mappings=1 Bindings=2`。这两个数字在初始化时打印，移动鼠标时不会重新计数。

| 检查位置 | 本次读到的值 | 说明 |
| --- | --- | --- |
| `B_SimpleHeroPawn → LyraHero → Default Input Mappings` | 1 项，指向 `IMC_Default` | `Mappings=1` 数的是 Hero 配了几张表。往表里加一行，它仍是 1 |
| `内容 → InputData_Hero → Native Input Actions` | 第 0 行是移动，第 1 行是 `InputTag.Look.Mouse → IA_Look_Mouse` | Hero 能找到两个动作。`Bindings=2` 数的是输入组件的动作事件绑定，没检查鼠标按键 |
| `内容 → Input → Actions → IA_Look_Mouse` | `Axis2D` | 动作能接收两个轴，无需重建 |
| `内容 → Input → Mappings → IMC_Default` | 初查 4 行，复查 5 行 | 新增的第 5 行是 **鼠标XY 2D轴 → IA_Look_Mouse**，内部键名为 `Mouse2D` |

## 源码对照

- **两个加号**　UE 5.6.1 的 Enhanced Input 插件中，[ActionMappingDetails.h 第 58～61 行](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/InputEditor/Private/ActionMappingDetails.h#L58) 声明了 `FActionMappingsNodeBuilderEx` 的两个操作。[外层 AddActionMappingButton_OnClick](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/InputEditor/Private/ActionMappingDetails.cpp#L522) 新增空白动作，[组内 AddActionMappingToGroupButton_OnClick](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/InputEditor/Private/ActionMappingDetails.cpp#L602) 沿用当前动作。
- **鼠标键**　UE InputCore 模块 [InputCoreTypes.cpp 第 521 行](C:/ue5/epic/UE_5.6/Engine/Source/Runtime/InputCore/Private/InputCoreTypes.cpp#L521) 中，`EKeys::Initialize` 把 `MouseX` 和 `MouseY` 配成 `Mouse2D`。简体中文资源 `Engine/Content/Localization/Engine/zh-Hans/Engine.locres` 的 `InputKeys / Mouse2D` 对应「鼠标XY 2D轴」。
- **绑定和计数**　[Lyra 的 ULyraHeroComponent::InitializePlayerInput 第 252～286 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L252) 先添加映射情境，再按标签绑定动作。[Myra 同名方法第 92～112 行](../../../../../Source/Myra/Character/LyraHeroComponent.cpp#L92) 保留移动和鼠标视角，额外打印两个计数。UE 的 [UEnhancedInputComponent::GetActionEventBindings 第 410 行](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h#L410) 返回事件绑定列表。
- **上下方向**　[Lyra 的 Input_LookMouse 第 404～423 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L404) 用 `Value.Y`，[Myra 第 127～134 行](../../../../../Source/Myra/Character/LyraHeroComponent.cpp#L127) 用 `-Axis.Y`。先让视角动起来，再根据实际方向决定是否反转 Y。

- **看实时输入**　[Myra 的 DefaultInput.ini 第 83 行](../../../../../Config/DefaultInput.ini#L83) 指定了控制台键 `Tilde`。UE 的 [AHUD::ShowDebug](C:/ue5/epic/UE_5.6/Engine/Source/Runtime/Engine/Private/HUD.cpp#L358) 切换调试类别，[FEnhancedInputModule::OnShowDebugInfo](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Private/EnhancedInputModule.cpp#L322) 处理 `EnhancedInput`，由 [IEnhancedInputSubsystemInterface::ShowMappingContextDebugInfo](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Private/EnhancedInputSubsystemInterfaceDebug.cpp#L287) 显示动作名、触发状态和值。

**核对范围**　通过 MCP 只读检查了 Myra 的 `L_Practice`、蓝图和输入资产。复查时映射已保存，运行中玩家 0 控制 `B_SimpleHeroPawn`。读取镜头角度前该次播放已结束，未确认实际转向效果。已查本机源码与日志，未修改工程资产或 C++，未重新编译。
