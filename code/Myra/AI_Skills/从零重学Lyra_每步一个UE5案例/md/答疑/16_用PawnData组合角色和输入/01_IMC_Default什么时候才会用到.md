# 第 16 课答疑 · 之前配的 IMC_Default 什么时候才会用到？

[回到第 16 课](../../课堂记录/S01_从空白到角色移动/16_用PawnData组合角色和输入.md) · [本课答疑](00_本课答疑.md) · [回看两张表的关系图](../15_用标签找到输入动作/03_W和InputTag.Move怎么找到同一个IA_Move.md)

**你没漏步骤。** [第 14 课](../../课堂记录/S01_从空白到角色移动/14_把W映射到前进.md)写好了「按 W 就给 `IA_Move` 送值」这条规则。到[第 18 课第 3 步](../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md)，才轮到你给角色选用这份规则。

## 为什么在 PawnData 里找不到 IMC_Default？

两份配置选在不同的地方。你现在只需要看懂上半部分。

```text
第 16 课 · 打开 SimplePawnData              ← 你在这里
├─ Pawn Class   = B_SimpleHeroPawn
└─ Input Config = InputData_Hero
                  └─ InputTag.Move → IA_Move

第 18 课 · 打开 B_SimpleHeroPawn
└─ Lyra Hero 组件
   └─ Default Input Mappings [0]
      ├─ Input Mapping = IMC_Default
      │                  └─ W → IA_Move
      └─ Priority      = 0
```

我在你的 Myra 工程里核对过，`SimplePawnData` 的两项已经选对了。两张表也确实指向同一个 `/Game/Input/Actions/IA_Move`。**保留现在的 Input Config，不用给 PawnData 加字段。**

[第 17 课](../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md)先让关卡里的 `PracticeHero` 在游戏开始时拿到 `SimplePawnData`。这一课看日志就行，按 W 能走是第 18 课的目标。

## 到了第 18 课，什么时候生效？

1. **编辑蓝图时**，给 `B_SimpleHeroPawn` 添加并选中 `Lyra Hero` 组件。在「细节」搜 `Mappings`，点 ＋，照上图填第 0 项，编译并保存。
2. **运行游戏，初始化本地玩家输入时**，Hero 调用 `AddMappingContext`，让这个玩家用上 `IMC_Default`。同一次初始化里，Hero 还通过 `InputData_Hero` 用 `InputTag.Move` 查到 `IA_Move`，把它的触发事件绑定到移动函数 `Input_Move`。
3. **按下 W 时**，前面配好的两部分一起工作。

```text
       IMC_Default 的按键映射       Hero 已绑定的回调
按 W ──────────────────────→ IA_Move ──────────────→ Input_Move
```

**到时可以试一下**　停止游戏，只在 `IMC_Default` 里把 W 改成 P，保留原来的修改器，保存后重新运行。预期 P 能前进，W 不再前进。`InputData_Hero` 一行都不用改，因为移动函数监听的还是 `IA_Move`。试完记得停下来改回 W 并保存。

## 想看源码时，从这几行读

- **Myra 第 18 课讲义**　[InitializePlayerInput](../../Source/Myra/Character/LyraHeroComponent.cpp.md#s18) 里搜 `Subsystem->AddMappingContext(IMC, Entry.Priority)`。这是后面要加的代码。
- **原版 Lyra 5.6.1**　[Hero 声明 DefaultInputMappings](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.h#L95) → [读取 PawnData 的 InputConfig 和组件自己的映射数组](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L250) → [为本地玩家添加映射](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L266) → [绑定移动](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285)。原版这条路径还检查 [bRegisterWithSettings](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L256)，该项[默认开启](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameFeatures/GameFeatureAction_AddInputContextMapping.h#L29)。
- **UE 5.6**　[AddMappingContext 的实现](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Private/EnhancedInputSubsystemInterface.cpp#L233)。
