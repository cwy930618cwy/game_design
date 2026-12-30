# 第 27 课实操 · 在 UE 里怎么配移动输入？从空白配置开始填一行

这次只配下面两个格子。打开 **Nexus.uproject**，用项目里现成的移动动作和标签。

    Input Action   [ IA_Move       ▾ ]
    Input Tag      [ InputTag.Move ▾ ]

## 1. 新建一份空白配置

1. 在 UE 里按 **Ctrl + 空格**，打开内容浏览器，进入 **内容（Content）→ Input**。
2. 在右侧文件列表的**空白处右键**，搜索并点击 **数据资产（Data Asset）**。
3. 弹出「选择数据资产类」窗口后，搜 `Lyra`，选 **Lyra Input Config**（`LyraInputConfig`），点「选择」。这就是你写的 `LyraInputConfig.h` 在这里提供的类型。
4. 给新资产取个练习名 `InputData_Hero_Practice`，按回车，再双击打开。旁边原有的 `InputData_Hero` 留着对照。

## 2. 点一次加号

在详情里找到 **Native Input Actions**，点它右边的 **＋**。展开刚出现的第 0 项左边的小三角。

    ▼ Native Input Actions     1 个元素   [＋]
        ▼ 0
            Input Action      [ None  ▾ ]
            Input Tag         [ 空    ▾ ]

**只点一次加号。** 一个动作和一个标签填在同一项里。

## 3. 第一格选动作，第二格选标签

1. **Input Action** → 点右边的下拉箭头 → 搜 `IA_Move` → 选 `Content/Input/Actions` 下的 **IA_Move**。
2. **Input Tag** → 点右边的选择框 → 搜 `Move` → 勾选 **InputTag** 下面的 **Move**。收起选择框，确认显示 `InputTag.Move`。
3. 按 **Ctrl + S** 保存。现在展开这一项，应该能看到下面的结果。

    ▼ Native Input Actions
        ▼ IA_Move
            Input Action      [ IA_Move       ▾ ]
            Input Tag         [ InputTag.Move ▾ ]

**配好这一行就完成了。** 两个格子都不用填 `W`。项目里把 `W` 配给 `IA_Move` 的地方是 `Content/Input/IMC_Default`。

---

**角色在哪里选这份配置？** 在内容浏览器打开 `Content → Characters → Heroes → SimplePawnData → SimplePawnData`，找到 **Input Config**。这里就是选择整份配置的地方。

    Input Config    [ InputData_Hero ▾ ]

你项目里的角色已经选好了 `InputData_Hero`。这次保留原值，练习文件只有移动一行，换上去会少掉原来两行视角配置。
