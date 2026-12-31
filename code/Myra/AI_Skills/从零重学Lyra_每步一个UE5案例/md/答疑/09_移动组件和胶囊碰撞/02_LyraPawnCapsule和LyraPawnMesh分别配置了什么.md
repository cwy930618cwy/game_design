# 第 09 课答疑 · LyraPawnCapsule 和 LyraPawnMesh 分别配置了什么？

[本课答疑](00_本课答疑.md) · [上一问 · 这个名字从哪来](01_LyraPawnCapsule是给谁取的名字.md) · [回到第 09 课](../../课堂记录/S01_从空白到角色移动/09_移动组件和胶囊碰撞.md)

**对，就是你找到的两条 `+Profiles`。** 第一条让胶囊负责挡墙，同时忽略两种射线检测。第二条关闭骨骼网格体的碰撞。这样，角色的手臂即使摆到胶囊外面，也不会因为手先碰到墙就把整个人卡住。

## 1　先把配置和角色身上的组件对上

[DefaultEngine.ini 第 96～98 行](../../../../../Config/DefaultEngine.ini) 定义了两套规则。[LyraCharacter.cpp 第 14～15 行](../../../../../Source/Myra/Character/LyraCharacter.cpp) 再按名字把规则交给对应的组件。

```cpp
GetCapsuleComponent()->SetCollisionProfileName(TEXT("LyraPawnCapsule"));
GetMesh()->SetCollisionProfileName(TEXT("LyraPawnMesh"));
```

| 蓝图左侧的组件 | 谁选的预设 | 右侧「碰撞预设」 | 撞墙时谁挡路 |
| --- | --- | --- | --- |
| 胶囊体组件 `CollisionCylinder` | 第一行 `GetCapsuleComponent()` | `LyraPawnCapsule` | 胶囊 |
| 骨骼网格体 `CharacterMesh0` | 第二行 `GetMesh()` | `LyraPawnMesh` | 不参与 |
| 第 08 课加的方块 `BodyMarker` | 你在蓝图里手动选择 | `NoCollision` | 不参与 |

**为什么有三个组件，却只写了两条配置？** `GetMesh()` 拿到的是角色自带的骨骼网格体。你后来加的方块是另一个静态网格体组件，它直接用了 UE 自带的 `NoCollision`，所以不用再写第三条。

## 2　看懂这三行配置

下面是 Myra 项目里已经有的原文，无需重复添加。

```ini
[/Script/Engine.CollisionProfile]
+Profiles=(Name="LyraPawnCapsule",CollisionEnabled=QueryAndPhysics,ObjectTypeName="Pawn",CustomResponses=((Channel="Visibility",Response=ECR_Ignore),(Channel="Camera",Response=ECR_Ignore)),HelpMessage="Myra character capsule",bCanModify=True)
+Profiles=(Name="LyraPawnMesh",CollisionEnabled=NoCollision,ObjectTypeName="Pawn",CustomResponses=(),HelpMessage="Myra visual mesh",bCanModify=True)
```

- `[/Script/Engine.CollisionProfile]` 是配置节的标题，告诉 UE 下面的设置归引擎的碰撞预设系统管理。
- `Profiles` 是预设列表。行首的 `+` 表示往列表里追加一项，已有完全相同的值时会跳过。这里两条的内容不同，所以两条都保留。

读每条预设时，先看 **`CollisionEnabled` 有没有开启碰撞**，再看 **`ObjectTypeName` 别人把我当成哪类物体**，最后看 **`CustomResponses` 我对哪些检测有特殊反应**。

| 字段 | 第一条 · 胶囊 | 第二条 · 骨骼网格体 | 这个字段管什么 |
| --- | --- | --- | --- |
| `Name` | `LyraPawnCapsule` | `LyraPawnMesh` | 预设名，供 C++ 和蓝图选择 |
| `CollisionEnabled` | `QueryAndPhysics` | `NoCollision` | 胶囊可以参与碰撞查询和物理碰撞。骨骼网格体两者都关闭 |
| `ObjectTypeName` | `Pawn` | `Pawn` | 两者的碰撞对象类型都是 Pawn。墙可以据此决定要不要挡住它们 |
| `CustomResponses` | 忽略 `Visibility` 和 `Camera` | `()` | 在默认响应上额外改哪些项。空括号表示没有额外修改 |
| `HelpMessage` | `Myra character capsule` | `Myra visual mesh` | 编辑器里的说明文字，分别指角色胶囊和外观网格体，不改变碰撞 |
| `bCanModify` | `True` | `True` | 允许在项目设置里编辑这套预设，不控制角色能否移动 |

### 第一条的两层括号怎么读？

`CustomResponses` 外层括号装着一个列表，里面每一对括号是一条规则。`Channel` 表示检测走哪个通道，`Response` 表示胶囊怎么回应它。

| 配置中的一条规则 | 实际例子 |
| --- | --- |
| `(Channel="Visibility",Response=ECR_Ignore)` | 用 `Visibility` 通道发射一条检测线时，它会穿过胶囊。角色在画面中仍然可见 |
| `(Channel="Camera",Response=ECR_Ignore)` | 如果相机用 `Camera` 通道探测身后的障碍物，胶囊不会被当成障碍物。墙仍然可以挡住这条检测线 |

`Query` 可以理解成问场景一个问题，例如「胶囊向前移动 10 厘米，路上会撞到什么？」`Physics` 表示它也能参与物理碰撞。选择 `QueryAndPhysics` 不会自动勾选组件的「模拟物理」。

### 第二条已经写了 Pawn，为什么还碰不到？

`Pawn` 只说明对象类别。真正关闭碰撞的是 **`CollisionEnabled=NoCollision`**。装上这套预设后，骨骼网格体仍能显示和播放动画，普通碰撞查询和物理碰撞都不会命中它。

可以做个假设。把胶囊的 `CustomResponses` 改成 `()`，同时保留 `QueryAndPhysics`，胶囊仍会碰墙，只是 `Visibility` 和 `Camera` 会恢复默认响应。可见，**空括号和关闭碰撞是两件事**。理解这个差别即可，不用改项目。

## 3　为什么配置没写墙，角色还是会停下？

假设练习地图里有一面足够高的静态墙，碰撞预设是 `BlockAll`。角色站在它前面。

1. **按 W 往墙走。** 墙属于 `WorldStatic`。Myra 的胶囊没有单独改这一项，沿用默认的 `Block`。墙也阻挡 `Pawn`，所以双方互相阻挡，角色走到墙前就停下。
2. **从角色背后朝墙发一条 `Visibility` 检测线。** 胶囊明确忽略这条线，骨骼网格体和方块又都关闭了碰撞。路径上没有其他物体时，检测线会穿过角色，命中后面的墙。

这里用的是 Myra 教学版配置。UE 会先读取各通道的默认响应，再应用预设写出的例外。遇到别的项目或新的通道，要看那个项目的默认值。

## 4　在编辑器里核对，不用改代码

1. 到「编辑 → 项目设置 → 引擎 → 碰撞 → 预设」查看两套预设。打开 `LyraPawnCapsule`，找 `WorldStatic` 的「阻挡」以及 `Visibility`、`Camera` 的「忽略」。再打开 `LyraPawnMesh`，看「启用碰撞」是否为「无碰撞」。
2. 打开 `Character_Default`，依次点左侧的胶囊、骨骼网格体和 `BodyMarker`。对照第 1 节的表格查看「细节 → 碰撞 → 碰撞预设」。蓝图单独改过的值可能会覆盖 C++ 默认值。

UE 5.6 的[配置文件说明](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/configuration-files-in-unreal-engine?application_version=5.6)解释了 `+` 和括号的写法，[碰撞响应参考](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/collision-response-reference-in-unreal-engine?application_version=5.6)可以查各个碰撞选项的含义。
