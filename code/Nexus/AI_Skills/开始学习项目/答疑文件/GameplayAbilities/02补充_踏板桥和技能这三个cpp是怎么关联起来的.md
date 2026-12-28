# 第 2 课补充 · 手把手把踏板、木桥和显现技能连起来

这次只做一件事。**玩家走进一个触发框，前面原本隐藏的木桥就出现。** 不需要写 C++，也不用在蓝图里连节点。

**已经有桥和踏板摆在场景里了？** 直接跳到 [第 5 步，选中踏板](#select-pad)。如果连“木桥”这个名字都找不到，从第 1 步开始。**“木桥”是待会儿我们自己取的名字。**

## 第 1 步 · 打开能控制玩家走动的关卡

1. 在 Nexus 里打开平时点「播放」后能控制角色移动的关卡。先保持在编辑状态，如果正在播放，按 `Esc` 停止。
2. 看右侧有没有「世界大纲」（Outliner）和「详情」（Details）。如果没看到，在顶部「窗口」菜单里打开它们。
3. 按 `Ctrl + Space` 打开「内容侧滑菜单」（Content Drawer）。在项目的 `Content` 下找一个存放练习蓝图的文件夹。

**接下来只需建两个蓝图。** 名字按下表填写，父类一定要选对。

| 你要新建的蓝图 | 在「所有类」里搜索的 C++ 父类 | 拖进关卡后改叫什么 |
| --- | --- | --- |
| `BP_HiddenBridge` | `InterfaceHelloDemo` | 木桥 |
| `BP_Pad` | `DemoAbilityTrigger` | 踏板 |

第三个类 `GA_DemoReveal` 已经写好了，到第 7 步从下拉框里选它就行。

## 第 2 步 · 做出桥的蓝图

### 2.1 选父类

1. 在内容浏览器的空白处**右键 → 蓝图类**（Blueprint Class）。
2. 弹出「选择父类」后，展开下面的 **所有类**（All Classes）。
3. 在搜索框粘贴 `InterfaceHelloDemo`。找不到时搜 `InterfaceHello` 或 `Interface Hello`。
4. 选中 **InterfaceHelloDemo**，点「选择」。不要选上方普通的 `Actor`。
5. 新资产取名 `BP_HiddenBridge`，按回车，再双击打开。

如果「所有类」里搜不到这个 C++ 父类，先看[文末第一条](#stuck)。不要用普通 Actor 代替，否则后面找不到接口。

### 2.2 给桥加技能组件

1. 在蓝图窗口左上方找到「组件」（Components）面板。
2. 点 **＋添加**（Add），搜索 `Ability System`。
3. 选择 **Ability System Component**。某些界面会把它简写成 **Ability System**。
4. 看左边的组件列表，确认多了一项技能组件。保留一份就够，名字可以不改。

### 2.3 给桥加一个能看见的模型

1. 仍在左上角「组件」面板，点 **＋添加**，搜索并选择 **Static Mesh**（静态网格体）。
2. 在左边点中刚添加的静态网格体组件。
3. 在右边「详情」里找到 **Static Mesh** 资源框。点 `None` 旁的下拉箭头，搜索 `Cube`，选引擎自带的立方体。已有桥模型也可以直接选它。
4. 如果用的是立方体，找到「变换 → 缩放」（Scale）。解除比例锁定，把 `X` 设为 `4`、`Y` 设为 `2`、`Z` 设为 `0.2`。现在应该能看到一块扁长的板。
5. 在「碰撞 → 碰撞预设」（Collision Presets）里选择 `BlockAll`。
6. 点蓝图窗口上方的「编译」，再点「保存」。切回关卡窗口。

**这一步完成的标志**是蓝图里既有负责显示的静态网格体，又有负责技能的 Ability System Component。只放一个普通 Cube 到地图里，会缺少桥的接口和技能组件。

## 第 3 步 · 把桥拖进关卡，命名为“木桥”

1. 打开内容浏览器，找到刚才保存的 `BP_HiddenBridge`。
2. 按住它，拖到关卡视口的一块空地上，松开鼠标。第一次先放在平地上，便于观察。
3. 在右侧「世界大纲」里点中刚放进去的那一行，按 `F2`，输入 **木桥**，回车。
4. 保持选中木桥，在右侧「详情」搜索 `Start Hidden`，确认它已勾选。清空搜索框。

**此时编辑器里看得见桥是正常的。** 开始播放时，桥的 C++ 代码才会把它隐藏。

> 内容浏览器里的 `BP_HiddenBridge` 是蓝图资产。世界大纲里的 **木桥** 是你放进这个关卡的一个对象。第 6 步要选的是世界大纲里的这个对象。

## 第 4 步 · 做一个踏板触发框，放在桥前面

1. 回到内容浏览器。空白处**右键 → 蓝图类 → 所有类**。
2. 搜索 `DemoAbilityTrigger`，选中它，点「选择」。要选项目里的这个类，普通 `TriggerBox` 没有本课的两个字段。
3. 命名为 `BP_Pad`，双击打开。这个父类已经带有盒形触发区域，不用再添加碰撞盒或技能组件。点「编译」和「保存」，回到关卡。
4. 把 `BP_Pad` 从内容浏览器拖到木桥前面的地面上。选中它，在「世界大纲」按 `F2`，命名为 **踏板**。
5. 保持选中踏板，按 `W` 移动它，让盒子下沿接近地面。按 `R` 适当放大盒子，让角色走过去时身体能进到框内。玩家出生点要放在框外。

```text
从上往下看，三个位置这样摆

    玩家出生点          踏板触发框            木桥
        ●   ──走过去──→  [      ]        [══════════]
                         走进这里          前面的桥就出现
```

本课的“踏板”就是这个触发框。选中时能看到盒子轮廓，播放时一般看不到它。先记住它在地面上的位置。

<a id="select-pad"></a>

## 第 5 步 · 选中踏板，找到要填的两个框

**先回到摆放场景的关卡窗口。** 如果屏幕上看到「事件图表」或者「类默认值」，说明还在蓝图编辑器，点回上方的关卡标签页。

1. 在关卡右侧的「世界大纲」里找到 **踏板**，用鼠标左键**单击一次**。
2. 看「详情」面板顶端，确认当前选中的是**踏板**。如果下方还选中了某个组件，点回最上面的 Actor 本身。
3. 清空「详情」的搜索框，展开 **Ability Demo** 分类。也可以直接在「详情」搜索 `Target Actor`。

下面是面板示意图。第一次设置时，前两栏通常都是 `None`。

```text
世界大纲                  详情
  木桥                     当前对象  踏板
▶ 踏板  ← 单击这一行         ▼ Ability Demo
                              Target Actor          [ None ▾ ]  吸管
                              Ability Class         [ None ▾ ]
                              Ability Level         [ 1 ]
                              Activate On Overlap   [✓]
```

**为什么双击 `BP_Pad` 打开蓝图后填不了 `Target Actor`？** 因为 [DemoAbilityTrigger.h 第 24～25 行](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/DemoAbilityTrigger.h) 把它声明成了 `EditInstanceOnly`。只能给已经放进关卡的那一块踏板指定目标。[UE 属性说明](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-uproperties)中也列出了这个限制。

## 第 6 步 · 把 Target Actor 填成木桥

这一栏问的是**踏板要控制场景里的哪一个东西**。

1. 保持「世界大纲」里的 **踏板** 被选中。
2. 在「详情 → Target Actor」这一行，点 `None` 右边的**吸管图标**。
3. 鼠标进入拾取状态后，把鼠标移到中间的关卡视口，指向第 3 步放好的那块桥板，**左键点一下桥板**。
4. 回头看「详情 → Target Actor」，它应该从 `None` 变成 **木桥**。有些界面会显示对象的实例名，可用旁边的定位按钮确认指向的是刚才放的桥。

**不用吸管也行。** 点 `Target Actor` 右边的下拉箭头，搜索 **木桥**，选中对应的关卡对象。两种方式选一种就可以。

如果点完后「详情」标题变成了木桥，你只是普通选中了桥。重新单击踏板，先点吸管，再点桥板。

## 第 7 步 · 把 Ability Class 填成 GA_DemoReveal

这一栏问的是**踏板要让木桥执行哪一个技能**。

1. 继续选中关卡里的 **踏板**。如果刚才搜索了 `Target Actor`，先清空「详情」搜索框。
2. 找到 **Ability Class**，点击这一行 `None` 右边的**下拉箭头**。
3. 在弹出的类列表里输入 `Reveal`。选中 `GA_DemoReveal`，界面也可能显示成 `GA Demo Reveal`。
4. 保持 **Ability Level = 1**，勾选 **Activate On Overlap**。
5. 按 `Ctrl + S` 保存当前关卡。

**到这里，三个文件就关联好了。** 对照下面四行看你的踏板详情面板。

| 踏板上的字段 | 填完应该显示 | 关联到哪里 |
| --- | --- | --- |
| Target Actor | 木桥 | [InterfaceHelloDemo.cpp](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/InterfaceHelloDemo.cpp) 里的桥，负责提供技能组件 |
| Ability Class | GA_DemoReveal | [GA_DemoReveal.cpp](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/GA_DemoReveal.cpp) 里的显现技能 |
| Ability Level | 1 | 这次临时授予的技能等级 |
| Activate On Overlap | 已勾选 | [DemoAbilityTrigger.cpp](../../../../Source/Nexus/demo/GameplayAbilitiesWithInterfaceDemo/DemoAbilityTrigger.cpp) 在玩家进入盒子时执行触发逻辑 |

## 第 8 步 · 点播放，走进框里

1. 选择正常的单人「播放」（Play），让你能控制玩家移动。别选只观察场景的「模拟」（Simulate）。
2. 刚开始，桥板应该消失。控制角色往刚才摆放踏板的位置走。
3. 身体走进触发框，桥板应该出现。继续往前走，可以站上桥面。走出触发框后桥仍然留着。
4. 按 `Esc` 停止播放。想再体验一次，重新播放即可。

<a id="stuck"></a>

## 操作到哪一步卡住了？

| 你看到的情况 | 下一步点哪里 |
| --- | --- |
| 第 2、4 步，父类列表里搜不到两个 Demo 类 | 先确认打开的是 Nexus，并且展开了「所有类」。若新增的 C++ 还没编进编辑器，保存并关闭 UE，在 Visual Studio 选 `Development Editor / Win64`，生成 Nexus 后再打开项目。编译有错误时先处理第一条错误。 |
| 第 2 步，找不到 Cube | 在资源选择器「设置」里勾选「显示引擎内容」，再搜 `Cube`。引擎自带资源路径是 `/Engine/BasicShapes/Cube`。 |
| 第 5 步，看不到 Ability Demo 或 Target Actor | 回到关卡，在世界大纲单击踏板，清空详情搜索，选中 Actor 本身。若还是没有，打开 `BP_Pad` 的「类设置」，检查父类是不是 `DemoAbilityTrigger`。 |
| 第 6 步，列表里没有木桥 | 看世界大纲中是否真的有木桥。只在内容浏览器里创建了蓝图，还需要把它拖进当前关卡。 |
| 第 7 步，搜不到 Reveal | 确认点的是 `Ability Class` 的类选择器。它查找技能类，吸管只会找场景里的对象。 |
| 一播放桥就出现 | 看玩家出生点是否已经在触发框内，再选中木桥检查 `Start Hidden`。 |
| 桥消失了，踩上去却不出现 | 先检查踏板前两栏有没有 `None`，再打开 `BP_HiddenBridge` 查看是否添加了技能组件。最后确认触发盒与玩家胶囊体都开启「生成重叠事件」，且触发盒对 `Pawn` 的碰撞响应为「重叠」。 |

**只记住两个动作就行。选中踏板，用吸管选场景里的桥，再用下拉框选显现技能。** 想继续看源码时，再读 [第 2 课的调用过程](./02_把AbilitySystemInterface和GameplayAbilities连起来.md)。
