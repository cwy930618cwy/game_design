# 第 15 课答疑 · InputData_Hero 在原版 Lyra 哪里用？

[回到第 15 课](../../课堂记录/S01_从空白到角色移动/15_用标签找到输入动作.md) · [上一问的关系图](03_W和InputTag.Move怎么找到同一个IA_Move.md) · [本课答疑](00_本课答疑.md)

**`InputData_Hero` 是给代码查动作的。** 这名角色要移动，代码该监听哪个输入动作？答案就写在你刚填的那一行里。

代码拿着 `InputTag.Move` 去这名角色的 `InputData_Hero` 里查，得到 `IA_Move`。接着，代码才把这个动作和移动函数 `Input_Move` 绑在一起。

## 你说的「判断」，具体发生在哪儿？

| 什么时候 | 代码关心什么 | 这次的答案 |
| --- | --- | --- |
| 配置按键时 | 玩家按 W，给哪个动作送值？ | `IMC_Default` 里选了 `IA_Move` |
| 初始化输入时 | 哪一行的标签等于 `InputTag.Move`，而且动作有效？ | 你在 `InputData_Hero` 填的第 0 行，取出 `IA_Move` |
| 动作触发时 | 这次向前走还是向右走？ | `Input_Move` 读二维数值。Y 管前后，X 管左右 |

`IMC_Default` 和 `InputData_Hero` 都**引用**了 `IA_Move`。真正把动作和函数**绑定**起来的是后面的 C++。所以按 W 时，角色不用再把配置表翻一遍。

## 先在原版 Lyra 里找这份资产

以射击玩法的淘汰赛为例。从这局的默认角色数据，一直找到你熟悉的移动标签。

```text
B_ShooterGame_Elimination          这局用哪套默认角色数据？
└─ Default Pawn Data  →  HeroData_ShooterGame
                         └─ Input Config  →  InputData_Hero
                                            └─ Native Input Actions
                                               InputTag.Move  →  IA_Move
```

在本机 [LyraStarterGame](C:/ue5/LyraStarterGame5.6/LyraStarterGame/LyraStarterGame.uproject) 的内容浏览器里按资产名搜索。前两份在 ShooterCore 插件里，搜不到时先显示插件内容。

| 打开哪份 | 在哪里找 | 看哪一格 |
| --- | --- | --- |
| `B_ShooterGame_Elimination` | `/ShooterCore/Experiences/` | 打开蓝图的「类默认值」，看 **Default Pawn Data** |
| `HeroData_ShooterGame` | `/ShooterCore/Game/` | **Input Config** 选的是 `InputData_Hero` |
| `InputData_Hero` | `/Game/Input/` | 展开 **Native Input Actions**，按 `InputTag.Move` 找到移动动作 |

**为什么在 C++ 搜不到 `InputData_Hero` 这个文件名？** Lyra 在 [LyraPawnData.h 第 49 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnData.h#L49) 声明了 `TObjectPtr<ULyraInputConfig> InputConfig`，这个字段可以指向任意一份 `ULyraInputConfig` 资产。具体选哪份资产，由上面的角色数据决定。代码只要读这个字段，就能拿到当前角色的配置。

原版还有一个很好的对照。打开 `/Game/Characters/Heroes/SimplePawnData/SimplePawnData`，它的 **Input Config** 选的是 `InputData_SimplePawn`。两名角色可以各自选配置，移动代码依然用同一个标签去查。

## 在 Rider 里看 Hero 怎样使用你填的那一行

**只想看最关键的一行，就看 [LyraHeroComponent.cpp 第 285 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285)。** 下面把原版同一条调用分行，方便对照参数。

```cpp
// 初始化输入时，把“移动”对应的动作绑定到当前 Hero 的移动函数。
LyraIC->BindNativeAction(
    InputConfig,                     // 上面那份配置，这里是 InputData_Hero
    LyraGameplayTags::InputTag_Move, // 去表里找 InputTag.Move
    ETriggerEvent::Triggered,        // 动作触发时执行
    this,                            // 由当前 Hero 组件接收
    &ThisClass::Input_Move,          // 要执行的移动函数
    /*bLogIfNotFound=*/ false);      // 查不到时，这次查找不打印错误
```

特别留意第 2 个和第 5 个参数。**标签用来找动作，函数由 Hero 指定。** 你没有在数据资产里填过 `Input_Move`，因为这里已经把它传进来了。

| 顺序 | 跳到本机 Lyra 5.6.1 源码 | 只跟一个值 |
| --- | --- | --- |
| ① 拿配置 | [LyraHeroComponent.cpp 第 246～250 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L246) | `ULyraHeroComponent::InitializePlayerInput` 从 PawnExtension 取得 PawnData，再读 `PawnData->InputConfig` |
| ② 用标签查表 | [LyraInputComponent.h 第 46 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L46) → [LyraInputConfig.cpp 第 14～29 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.cpp#L14) | `BindNativeAction` 调用 `FindNativeInputActionForTag`。标签相等且动作有效，就返回这个动作的指针 |
| ③ 把动作和函数绑在一起 | [LyraInputComponent.h 第 48 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L48) | `BindAction(IA, TriggerEvent, Object, Func)`。这里的 `IA` 已经是 `IA_Move`，`Func` 指向 `Input_Move` |
| ④ 等玩家操作 | [LyraHeroComponent.cpp 第 374～399 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L374) | 动作触发后，`ULyraHeroComponent::Input_Move` 读取 X、Y，调用 `AddMovementInput`。到这里才处理方向 |

想继续追到 UE 5.6.1，可以对照 [EnhancedInputComponent.h 第 448～457 行](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h#L448)保存绑定的位置，以及[第 325～327 行](C:/ue5/epic/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h#L325)把动作值交给回调的位置。初始化时保存绑定，动作触发时才传入本次的数值。

### 如果少填了那一行，会怎样？

假设按键映射仍然有效，但在**下一次初始化之前**，配置表里已经没有任何一行匹配 `InputTag.Move`。第 ② 步返回 `nullptr`，第 ③ 步就会跳过。W 仍能给 `IA_Move` 提供输入，但这条绑定没有建立，Hero 的 `Input_Move` 收不到它。想通这点就行，保留你现有的配置。

## 回到你的 Myra

- **第 15 课**已经写好[查找函数](../../../../../Source/Myra/Input/LyraInputConfig.cpp#L4)，也填好了 `/Game/InputData_Hero`。你现在有表、有查表方法，调用它的 Hero 还在后面。
- **[第 16 课](../../课堂记录/S01_从空白到角色移动/16_用PawnData组合角色和输入.md)** 在自己的 `SimplePawnData → Input Config` 中选现有的 `InputData_Hero`。这是 Myra 的练习安排，原版同名的 SimplePawnData 用的是另一份配置。
- **[第 17 课](../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md)** 让角色读到这份 PawnData。**[第 18 课](../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md)** 再由 Hero 启用映射、查表和绑定。[教学版的移动绑定](../../Source/Myra/Character/LyraHeroComponent.cpp.md#s18)把最后一个参数设为 `true`，方便在缺少这一行时看到警告。

原版还用同一份配置的 [AbilityInputActions](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.h#L60) 处理技能输入，入口在 [LyraHeroComponent.cpp 第 283 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L283)。[技能绑定](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L57)遍历的是另一张表。第 15 课只需要看懂第 285 行的移动绑定。

本次核对了本机 Lyra 的资产引用与 C++，以及 Myra 的当前源码和后续讲义。上面按淘汰赛默认角色数据追踪，实际对局可优先采用[玩家已有的 PawnData](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L45)。未启动对局，也未改动资产。
