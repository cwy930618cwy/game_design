# 第 09 课答疑 · LyraPawnCapsule 是给谁取的名字？

[本课答疑](00_本课答疑.md) · [回到第 09 课](../../课堂记录/S01_从空白到角色移动/09_移动组件和胶囊碰撞.md)

```cpp
GetCapsuleComponent()->SetCollisionProfileName(TEXT("LyraPawnCapsule"));
```

**给一套碰撞规则取的名字。** 整句可以读成「拿到角色身上的胶囊，让它使用名叫 `LyraPawnCapsule` 的碰撞预设」。

回想第 08 课，你点了 `BodyMarker`，在「碰撞预设」里选了 `NoCollision`。组件依然叫 `BodyMarker`。这句 C++ 做的是同一类操作，换成了给胶囊选预设。

| 你在左侧点哪个组件 | 右侧「碰撞预设」选哪一项 | 在本课里有什么用 |
| --- | --- | --- |
| 胶囊体组件 `CollisionCylinder` | **`LyraPawnCapsule`** | 角色走到墙边时，由胶囊挡住 |
| 骨骼网格体 `CharacterMesh0` | `LyraPawnMesh` | 本课关闭它的碰撞 |
| 方块 `BodyMarker` | `NoCollision` | 只显示身体，避免多一层碰撞 |

所以执行完这句代码，左边的胶囊仍叫 `CollisionCylinder`。要看变化，去右边找「碰撞预设」。

## 这个名字是谁起的？为什么这样叫？

Lyra 示例的开发者给这套预设取了名字，Myra 课程沿用了这个名称。把它拆成三个词就好读了。

| 单词 | 表达的意思 |
| --- | --- |
| `Lyra` | 这套命名来自 Lyra 示例 |
| `Pawn` | 用在可由玩家或 AI 控制的角色上 |
| `Capsule` | 用在角色的胶囊体上 |

连起来就是「Lyra 角色胶囊用的碰撞预设」。这些词方便人读。UE 用完整名称查配置，具体行为由配置决定。

## 在哪里起名，在哪里使用？

1. **定义规则。** 打开 [Myra 的 DefaultEngine.ini](../../../../../Config/DefaultEngine.ini)，搜 `Name="LyraPawnCapsule"`。当前第 97 行的 `+Profiles` 把这个名称和一组碰撞规则写在一起。项目里已经有了，只需查看。
2. **选用规则。** 打开 [Myra 的 LyraCharacter.cpp](../../../../../Source/Myra/Character/LyraCharacter.cpp)，看构造函数第 14 行。传进去的名称与配置里的名称相同，UE 就能找到那组规则。

| 代码 | 这部分在做什么 |
| --- | --- |
| `GetCapsuleComponent()` | 拿到当前角色已有的胶囊组件指针 |
| `->` | 通过这个指针调用胶囊组件的函数 |
| `SetCollisionProfileName(...)` | 按名称选择并应用一套碰撞规则 |
| `TEXT("LyraPawnCapsule")` | 按 UE 的字符格式写出这段文字，传给函数作为预设名（`FName`） |

**我能改成 `MyraPawnCapsule` 吗？** 自己做项目时可以这样取名。先在项目里定义这个预设，再让代码和使用它的蓝图引用同一个名称。只改 C++ 引号里的字，UE 找不到对应的规则，也不会自动创建一套新规则。跟课时保留原名即可。

## 举个例子，为什么人会撞墙，检测线却能穿过胶囊？

假设角色站在一堵设为 `BlockAll` 的普通静态墙前。用 Myra 第 09 课的配置看三种情况。

| 做什么 | 会发生什么 | 原因 |
| --- | --- | --- |
| 角色朝墙走 | 角色在墙前停下 | 胶囊的对象类型是 `Pawn`，墙和胶囊互相阻挡 |
| 用 `Camera` 通道从角色背后向墙做检测 | 检测线会穿过胶囊，可以继续检测后面的墙 | 胶囊对 `Camera` 设为 `Ignore` |
| 用 `Visibility` 通道做一次射线检测 | 这条射线也会忽略胶囊 | 胶囊对 `Visibility` 设为 `Ignore`。这个设置不影响角色在画面中是否可见 |

把这些选择保存为一个预设，多个角色就可以共用这套规则。Myra 教学版用的是 `QueryAndPhysics`，Lyra 5.6 原版同名预设用的是 `QueryOnly`，还配置了武器检测通道。看行为时，以当前项目的配置为准。

## 在 UE 里自己核对

- **看预设里写了什么。** 打开「编辑 → 项目设置 → 引擎 → 碰撞 → 预设」，找到 `LyraPawnCapsule`，查看对象类型和各通道的响应。
- **看谁在用它。** 打开 `Character_Default`，点左侧「胶囊体组件 (CollisionCylinder)」，在右侧「细节 → 碰撞 → 碰撞预设」查看当前值。若与 C++ 默认值不同，检查蓝图是否单独改过该项。

想查 `Block`、`Ignore` 和 `QueryAndPhysics` 的含义，可以看 [UE 5.6 中文文档《碰撞响应参考》](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/collision-response-reference-in-unreal-engine?application_version=5.6)。
