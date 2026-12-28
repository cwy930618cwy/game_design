# 只用 NexusCharacterBase，让玩家动起来

**目标**　点击「播放」后，你能用 WASD 控制自己放进关卡的角色。全程不用写代码，不用连蓝图节点。

## 第 1 步　复制项目里能走路的角色

1. 在 UE 中按 `Ctrl + Space` 打开内容浏览器。
2. 进入 **Content → ThirdPerson → Blueprints**。
3. 右键点击 **BP_ThirdPersonCharacter**，选 **Duplicate（创建副本）**。
4. 把副本命名为 **BP_NexusPlayer**，双击打开它。后面只操作这个副本。

## 第 2 步　让副本继承你写的角色类

1. 在蓝图窗口左上角点 **文件 → 重新指定蓝图父类（Reparent Blueprint）**。
2. 搜索 `NexusCharacterBase`，选中它。若弹出确认窗口，确认更换父类。
3. 点击左上角的 **编译**，再点 **保存**。

看左侧「组件」列表，应该已经有一个继承来的 **AbilitySystemComponent**。不用再手动添加。

> **搜不到 NexusCharacterBase？** 先确认打开的是 Nexus 项目，搜索时不要加开头的 `A`。如果仍然没有，先停在这里。当前 C++ 源码有几处可能阻止编译，编辑器需要成功加载这个类才能选它。

## 第 3 步　把角色放进关卡

1. 回到内容浏览器，双击打开 **Content → ThirdPerson → Lvl_ThirdPerson**。
2. 找到刚才的 **BP_NexusPlayer**，把它拖到关卡里一块平地上。选个离出生点远一点、容易认出来的位置。
3. 在右边「世界大纲」里，单击刚拖进去的 **BP_NexusPlayer**。

## 第 4 步　让键盘控制这个角色

1. 保持选中关卡里的角色，在右侧「详情」搜索 `Auto Possess Player`。
2. 把下拉框从 **Disabled** 改成 **Player 0**。
3. 如果关卡里还有其他角色也设成了 Player 0，只保留刚放进去的这个。

## 第 5 步　点播放

点顶部的 **播放（Play）**，点击一下游戏画面，再按 **WASD**。

**从刚才摆放的位置开始，角色能跟着按键移动，就完成了。** 按 `Esc` 停止播放。想保留这次摆放和设置，再保存关卡。

你当前的 `NexusCharacterBase` 已经给角色配好了技能组件，但还没有授予技能或绑定技能键。所以这一步能控制角色就够了，按键不会自动放技能。
