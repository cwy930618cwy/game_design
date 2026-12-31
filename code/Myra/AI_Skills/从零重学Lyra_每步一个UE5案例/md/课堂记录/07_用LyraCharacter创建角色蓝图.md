# 第 07 课 · C++ 写的 90，蓝图里在哪？

[上一课 · 手写角色](06_写出第一个C++角色类.md) · [课堂目录](00_课堂目录.md) · [学习进度](../07_上课模板与进度.md) · [下一课 · 方块外形](08_给角色加上方块外形.md)

**目标**　创建 `Character_Default`，找到从 C++ 继承来的胶囊和移动组件。把半高从 90 改成 110，再恢复。全程不必重新编译 C++。

**起点**　在新建蓝图的「所有类」里能用 `Lyra` 找到 `LyraCharacter`。如果还搜不到，先回[第 06 课的编译检查](06_写出第一个C++角色类.md)。选错父类会让后面的数值对不上。

## 1　创建蓝图资产

1. 在 Myra 中按 **Ctrl + 空格**，左侧选项目「内容」根目录。右键空白处 → **新建文件夹**，输入 `Characters`。已经有这个文件夹就直接打开。
2. 在文件夹内右键空白处 → **蓝图类（Blueprint Class）**。展开下面的 **所有类（All Classes）**，搜索 `Lyra`，查看 `LyraCharacter` 或 `Lyra Character` 这一项。
3. 选中你写的 **LyraCharacter**，点「选择」。把新资产命名为 **Character_Default**，按回车，双击打开。若同名蓝图已存在，先核对父类，不要再建一个带数字后缀的版本。
4. 点击蓝图编辑器的「类设置」，在右侧「细节」里看「父类（Parent Class）」。应为 `LyraCharacter`。如果看到的只有数据面板，点「打开完整蓝图编辑器」。

留意两个目录。C++ 在 `Source/Myra/Character`，蓝图在 `Content/Characters`，后者有一个 **s**。

## 2　认出从父类继承来的组件

切到蓝图的「视口」，看左侧「组件」面板。第一列照你发的 `Character_Default` 截图写。括号里是对象名，C++ 类型放在最后一列，找组件时先看第一列。

| 组件树里的那一行 | 选中后到右侧「细节」看什么 | C++ 类型 |
| --- | --- | --- |
| **胶囊体组件 (CollisionCylinder)** | 「形状」下的「胶囊体半径」应为 40，「胶囊体半高」应为 90 | `UCapsuleComponent` |
| **角色移动 (CharMoveComp)** | 搜「最大行走速度」（Max Walk Speed）。这课只看数值 | `UCharacterMovementComponent`，第 09 课起替换为 `ULyraCharacterMovementComponent` |
| **网格体 (CharacterMesh0)** | 「骨骼网格体资产」（Skeletal Mesh Asset）可以为空，保留原值 | `USkeletalMeshComponent` |

**这三个组件为什么会自己出现？** 上一课的构造函数先调用了 `Super(ObjectInitializer)`。继承链会走到引擎的 [ACharacter 构造函数](<D:/ue5/Epic Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L76>)。它负责创建胶囊和[角色移动组件](<D:/ue5/Epic Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L110>)。你写的那行取得已经存在的胶囊，设置它的默认尺寸。

## 3　只改一次半高

1. 选 **胶囊体组件 (CollisionCylinder)**，在「细节 → 形状」找到 **胶囊体半高（Capsule Half Height）** 和 **胶囊体半径（Capsule Radius）**。鼠标移到预览视口按 **F** 聚焦。
2. 将半高从 `90` 改为 `110`，回车。观察胶囊上下伸长，半径保持 `40`。这个蓝图现在覆盖了继承的半高默认值。
3. 点击这一行旁的回转箭头，重置为默认值，确认回到 `90`。如果没看见箭头，可以先手动改回 90 再检查。
4. 点左上角 **编译**，成功后按 **Ctrl + S** 保存蓝图。此处编译的是蓝图，上一课的 Build.bat 编译 C++。

| 半径 | 半高 | 全高 |
| ---: | ---: | ---: |
| 40 | 90 | 180 厘米 |
| 40 | 110 | 220 厘米 |

如果初始半高和半径对不上，先看「类设置 → 父类」，再核对第 06 课的 `InitCapsuleSize(40.0f, 90.0f)` 是否已经编译。不要靠手动把数值填成 40、90 来掩盖父类选错的问题。

## 4　看一眼本次验证结果

临时工程里，UE 用这份原生类创建了 `Character_Default`。我读回的胶囊半径为 40、半高为 90，移动组件类型为 `CharacterMovementComponent`。这是独立验证工程的结果，你的项目以刚才蓝图里的数值为准。

**完成标志**　`Content/Characters/Character_Default.uasset` 已保存，父类正确，半高恢复为 90。角色不用放进地图，保留蓝图编辑器，直接继续 [第 08 课 · 加上看得见的身体](08_给角色加上方块外形.md)。

[查看角色蓝图的资产说明](../Content/Characters/Character_Default.uasset.md)
