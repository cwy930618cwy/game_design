# 第 52 课 · 胶囊和模型的碰撞名在哪里配？

[上一课 · 51](./51_角色构造函数还差什么_Tick和网络距离.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 53](./53_一行映射存什么_FInputMappingContextAndPriority.md)

**打开手写文件**　[LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)

想象角色走向一面墙。挡住角色身体的主要是胶囊，角色网格有自己的一套查询规则。本课把两个名字从配置接到组件上，顺便接好第 11 课已经写过的游戏实例。

## 1. 手写项目先准备配置

在[手写项目的 Config 文件夹](../../../../学习仿照lyra项目/Config/)里新建 `DefaultEngine.ini`。如果已经有同名文件，就在原来的两个节里补缺项，保留原有地图和游戏模式。以下摘自[主工程第 4～5 行](../../../../../Config/DefaultEngine.ini#L4)和[第 15～20 行](../../../../../Config/DefaultEngine.ini#L15)，只抄这两段。长行保持为一整行。

```ini
[/Script/EngineSettings.GameMapsSettings]
GameInstanceClass=/Script/LyraGame.LyraGameInstance
```

```ini
[/Script/Engine.CollisionProfile]
+DefaultChannelResponses=(Channel=ECC_GameTraceChannel2,DefaultResponse=ECR_Ignore,bTraceType=True,bStaticObject=False,Name="Lyra_TraceChannel_Weapon")
+DefaultChannelResponses=(Channel=ECC_GameTraceChannel3,DefaultResponse=ECR_Ignore,bTraceType=True,bStaticObject=False,Name="Lyra_TraceChannel_Weapon_Capsule")
+DefaultChannelResponses=(Channel=ECC_GameTraceChannel4,DefaultResponse=ECR_Ignore,bTraceType=True,bStaticObject=False,Name="Lyra_TraceChannel_Weapon_Multi")
+Profiles=(Name="LyraPawnMesh",CollisionEnabled=QueryOnly,bCanModify=True,ObjectTypeName="Pawn",CustomResponses=((Channel="WorldStatic",Response=ECR_Ignore),(Channel="Pawn",Response=ECR_Ignore),(Channel="Camera",Response=ECR_Ignore),(Channel="PhysicsBody",Response=ECR_Ignore),(Channel="Vehicle",Response=ECR_Ignore),(Channel="Destructible",Response=ECR_Ignore),(Channel="Lyra_TraceChannel_Weapon_Multi",Response=ECR_Overlap),(Channel="Lyra_TraceChannel_Weapon")),HelpMessage="角色骨骼网格碰撞")
+Profiles=(Name="LyraPawnCapsule",CollisionEnabled=QueryOnly,bCanModify=True,ObjectTypeName="Pawn",CustomResponses=((Channel="Camera",Response=ECR_Ignore),(Channel="Destructible",Response=ECR_Ignore),(Channel="Lyra_TraceChannel_Weapon_Capsule"),(Channel="Lyra_TraceChannel_Weapon_Multi",Response=ECR_Overlap)),HelpMessage="角色胶囊体碰撞")
```

- `GameInstanceClass` 让引擎选用 `ULyraGameInstance`，它的 [Init](../../../../../Source/LyraGame/System/LyraGameInstance.cpp#L8) 登记四个阶段的先后顺序。原版[通过蓝图子类指定游戏实例](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultEngine.ini#L67)，S01 直接指向原生类。
- 三个 `+DefaultChannelResponses` 登记下面预设要引用的检测通道。这是 Nexus 使用的通道编号。已有项目占用了同一编号时要先核对，不能把两组定义叠加。
- 两个 `+Profiles` 是胶囊和网格的碰撞预设。`QueryOnly` 允许射线、扫掠等查询，具体通道是否忽略还要看每项响应。可对照[原版碰撞配置](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultEngine.ini#L207)。

## 2. 在角色 .cpp 顶部保存两个名字

所有 `#include` 之后、构造函数之前写。两行常量供这个文件使用。

```cpp
// 胶囊体负责角色与场景的移动碰撞，名称来自 DefaultEngine.ini。
static const FName NAME_LyraCharacterCollisionProfile_Capsule(TEXT("LyraPawnCapsule"));
// 骨骼网格使用独立的查询规则，避免与胶囊体重复阻挡。
static const FName NAME_LyraCharacterCollisionProfile_Mesh(TEXT("LyraPawnMesh"));
```

## 3. 在构造函数的两个位置分别加一行

紧跟 `CapsuleComp->InitCapsuleSize(...)`。

```cpp
// 传入胶囊碰撞预设名，让胶囊使用该预设。
CapsuleComp->SetCollisionProfileName(NAME_LyraCharacterCollisionProfile_Capsule);
```

紧跟 `MeshComp->SetRelativeRotation(...)`。

```cpp
// 传入网格碰撞预设名，让模型使用另一份预设。
MeshComp->SetCollisionProfileName(NAME_LyraCharacterCollisionProfile_Mesh);
```

```text
胶囊 CapsuleComp → 常量值 LyraPawnCapsule → 配置里的同名 Profiles
模型 MeshComp    → 常量值 LyraPawnMesh    → 配置里的同名 Profiles
```

两个调用都只显式传入一个 `FName`，无出参和返回值。对应的是配置中 `Name` 的值，不需要把整段碰撞参数传进构造函数。

到这里，旧角色文件的功能差异已经补完。手写目录仍是练习用的源码和配置，后面的编辑器课会打开包含资产的完整 Nexus。

**对照源码**　[Nexus · LyraCharacter.cpp 第 11 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L11) · [Lyra 原版第 30 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L30) · [按文件查说明](../Source/LyraGame/Character/LyraCharacter.cpp.md)

---

[下一课 · 53　一份按键映射要填哪三个值？](./53_一行映射存什么_FInputMappingContextAndPriority.md)
