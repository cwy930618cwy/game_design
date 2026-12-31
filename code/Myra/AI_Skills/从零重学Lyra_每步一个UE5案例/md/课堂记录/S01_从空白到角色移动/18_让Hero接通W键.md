# 第 18 课 · 让Hero接通W键

[上一课](17_角色数据与四个初始化状态.md) · [S01 总入口](00_明天从这里开始.md) · [课堂目录](../00_课堂目录.md) · [本课答疑](../../答疑/18_让Hero接通W键/00_本课答疑.md)

**目标**　按住 W 走向白块，松开停下。前提是第 17 课日志正常。

1. 关闭 UE，加入本课的输入组件、映射结构和 Hero。合并本课 LyraCharacter.h/.cpp 中的 SetupPlayerInputComponent。确认角色类继承、相机、移动、PawnExtension 和 PracticePawnData 仍在。编译成功后才设置默认类。
2. 打开「编辑 → 项目设置」，左侧选「引擎 → 输入」，展开 **默认类（Default Classes）**。**默认玩家输入类（Default Player Input Class）** 保留 `EnhancedPlayerInput`。在 **默认输入组件类（Default Input Component Class）** 搜 `Lyra`，选 `LyraInputComponent`（可能显示 `Lyra Input Component`）。关闭并重开工程。两行的准确类路径见下方 ini。
3. 打开 `B_SimpleHeroPawn` 子蓝图。在左上角「组件」面板点 **＋ 添加**，在「搜索组件」框输入 `Hero`，选带 `Lyra Hero` 的现成组件（C++ 类型 `ULyraHeroComponent`）。只加一份，保留继承的扩展组件。选中新组件，在右侧「细节」搜索 `Mappings`。展开 **Default Input Mappings**，点 **＋**，把第 0 项的 **Input Mapping** 设为 `IMC_Default`，**Priority** 设为 `0`。编译、保存。
4. 回到 `L_Practice`，在「大纲」选 `PracticeHero`，确认 **自动控制玩家** 选了 **玩家0**，**Practice Pawn Data** 仍是 `SimplePawnData`。点击顶部绿色「运行」并点进视口。短按 W，路障应该靠近。「输出日志」中应有 `S01 Hero Config=InputData_Hero Mappings=1 Bindings=1`。
5. 停止后，到 IMC_Default 只把原来的 W 暂改为 P，保留 YXZ，保存后重新播放。确认 W 停、P 走。再停止、恢复 W 并保存。

**两次不同的调用**　接管身体时，UE 把输入组件交给角色，Hero 在本地玩家和配置就绪时添加 IMC、按标签调用 BindNativeAction。按下 W 后，增强输入触发 Input_Move，回调从二维值读取 Y 并调用 AddMovementInput。第 20 课的鼠标回调已预留，当前没有对应行也能走。

**为什么还要等 BeginPlay？** 实测手放角色在开始游戏前收到了两次设置输入的调用。过早绑定时，映射仍然有效，最后接收按键的组件上却没有回调。现在先记住输入组件，等 Hero 已开始游戏、玩家和数据都就绪再绑定。若 UE 换了输入组件，就给新组件绑定一次。重复传入同一个组件时直接返回。

日志里的 Mappings 是 Hero 数组长度，Bindings 是当前输入组件实际绑定的动作数量。第 18 课应为 1，第 20 课加上视角后为 2。即使 Mappings 显示 1，也要展开确认这一格选中了 IMC_Default。

| 卡点 | 第一件事 |
| --- | --- |
| 没有 PawnData 日志 | 选关卡里的 `PracticeHero`，在「细节」搜 `Practice` 检查资产 |
| expected LyraInputComponent | 检查默认输入组件类，保存设置并重启 |
| 有 PawnData，没有 Hero 日志 | 检查子蓝图里的 Hero、关卡实例的「自动控制玩家 → 玩家0」、游戏实例类、Input Config，以及两份组件实现里的 `TryToChangeInitState` |
| Mappings=0 或按键没反应 | 选子蓝图中的 Hero，检查 Default Input Mappings 第 0 项的 Input Mapping，再看映射和标签是否引用同一个 `IA_Move` |
| W 向右 | 查 W 这一行的「修改器 → 拌合输入轴值 → 排序」，应为 YXZ |

本课为单机、一次接管的教学实现。S01 没有实现联网重生、换身体后的解绑或完整的 Game Feature 生命周期。

## 本课代码清单

[本课增量源码包](配套/18_源码.zip) · [统一编译方法](00_明天从这里开始.md#build)

- [Source/Myra/Input/LyraInputComponent.h](../../Source/Myra/Input/LyraInputComponent.h.md#s18)
- [Source/Myra/GameFeatures/GameFeatureAction_AddInputContextMapping.h](../../Source/Myra/GameFeatures/GameFeatureAction_AddInputContextMapping.h.md#s18)
- [Source/Myra/Character/LyraHeroComponent.h](../../Source/Myra/Character/LyraHeroComponent.h.md#s18)
- [Source/Myra/Character/LyraHeroComponent.cpp](../../Source/Myra/Character/LyraHeroComponent.cpp.md#s18)
- [Source/Myra/Character/LyraCharacter.h](../../Source/Myra/Character/LyraCharacter.h.md#s18)
- [Source/Myra/Character/LyraCharacter.cpp](../../Source/Myra/Character/LyraCharacter.cpp.md#s18)

包内路径从 Myra 根目录算起。只新增缺少的文件，已有文件对照本课版本合并。相同文件只用进度对应的版本。

## 配置片段

在 `Config/DefaultInput.ini` 中按节名合并。已有同名节就在原节内修改这几项。保留其他行，不要复制出两份同名键。

```ini
[/Script/Engine.InputSettings]
DefaultPlayerInputClass=/Script/EnhancedInput.EnhancedPlayerInput
DefaultInputComponentClass=/Script/Myra.LyraInputComponent
```

[直接进入第 19 课](19_补齐WASD并碰墙.md)

