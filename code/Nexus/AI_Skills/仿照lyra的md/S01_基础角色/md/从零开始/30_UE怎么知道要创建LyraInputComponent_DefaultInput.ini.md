# 第 30 课 · UE 怎么知道要创建 LyraInputComponent？

[上一课 · 绑定移动动作](29_怎么把IA_Move绑定到Input_Move_LyraInputComponent.h.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Config/DefaultInput.ini.md)

上次你给 `ULyraInputComponent` 写了 [BindNativeAction](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputComponent.h#L26)。现在假设本地玩家接管一个角色，UE 要给它创建输入组件。**UE 怎么知道该用你写的这个类？**

在 `DefaultInput.ini` 里，把 **Default Input Component Class** 设为 **LyraInputComponent**。这节课只写这个配置文件。

## 1. 第一次在 Source 外面新建目录

在 Rider 里找到 [学习仿照lyra项目](../../../../学习仿照lyra项目/)。看到 `Plugins` 和 `Source` 就找对了。

1. 右键 **学习仿照lyra项目** → 新建目录 → 输入 `Config`。
2. 右键刚建的 **Config** → 新建文件 → 输入 `DefaultInput.ini`。

    AI_Skills/学习仿照lyra项目/
    ├── Config/                   ← 和 Source 同级
    │   └── DefaultInput.ini      ← 今天只写这个
    ├── Plugins/
    └── Source/
        └── LyraGame/
            └── Input/
                └── LyraInputComponent.h   ← 上次写好的，保持原样

完整工程 `Nexus/Config/DefaultInput.ini` 已经有设置了。这次只写上面手写目录里的新文件。

## 2. 只写下面三行配置

**从第 1 列开始写，尤其是第 2 行的 `[` 前面不能有空格或 Tab。** 以 `;` 开头的行是中文注释。配置值两边不用加引号，行尾不用加分号。

```ini
; 这两项都属于 UE 的项目输入设置。
[/Script/Engine.InputSettings]

; 玩家控制器用增强输入系统处理玩家输入。
DefaultPlayerInputClass=/Script/EnhancedInput.EnhancedPlayerInput

; 角色需要创建输入组件、且没有单独指定类型时，默认用你上节课写的类。
DefaultInputComponentClass=/Script/LyraGame.LyraInputComponent
```

如果这几行都缩进了 4 个空格，在 Rider 中打开[手写项目的 DefaultInput.ini](../../../../学习仿照lyra项目/Config/DefaultInput.ini#L2)，按 `Ctrl+A` 全选，再按一次 `Shift+Tab`。看第 2 行，确保 `[` 已经贴着最左边。

为什么要看这一行？[UE 5.6 的 ConfigCacheIni.cpp 第 1551 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Private/Misc/ConfigCacheIni.cpp#L1551) 用首字符 `[` 和末字符 `]` 识别配置段。这里是整个文件唯一的段名。段名没被识别时，[第 1589 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Private/Misc/ConfigCacheIni.cpp#L1589) 就会跳过后面的两个设置，即使两个类名都写对了也不会生效。

**按 Ctrl + S 保存，今天的手写部分就完成了。** 对照 [S01 工程第 82～83 行](../../../../../Config/DefaultInput.ini#L82)，可以看到同样的两个设置。

## 3. 最后一行怎么对应到你写的头文件？

打开你写的 [LyraInputComponent.h 第 16～17 行](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputComponent.h#L16)，看类名 `ULyraInputComponent`。再把配置值拆开看。

    /Script/  LyraGame  .  LyraInputComponent
                ↑                  ↑
             模块名          UE 里登记的类名

- `LyraGame` 来自你的 [LyraGame.Build.cs](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs)。这里写模块名，工程名 `Nexus` 和子目录 `Input` 都不用填。
- `LyraInputComponent` 对应 C++ 类 `ULyraInputComponent`。写这个原生类路径时，省略类名开头的 `U`，也不用写 `.h`。

你在第 16 行写的 `UCLASS(Config=Input)` 指定这个类使用哪一组配置。**选它当默认输入组件**，靠的是今天写在 `[/Script/Engine.InputSettings]` 下面的 `DefaultInputComponentClass`。

## 4. 以按 W 移动为例，谁创建，谁使用？

假设角色没有单独指定输入组件类型，本地玩家接管它时，角色还没有输入组件。

    UE 给角色准备输入组件
        ↓
    读取 DefaultInputComponentClass，选中 LyraInputComponent
        ↓
    UE 创建一个 ULyraInputComponent，保存在 Pawn->InputComponent
        ↓
    Lyra 的英雄组件初始化输入时，拿到这个对象，叫它 LyraIC
        ↓
    LyraIC->BindNativeAction(...)   ← 上节课写的方法
        ↓
    查到 IA_Move，把它的触发事件绑到 Input_Move

所以不用在角色构造函数里再手动创建一个输入组件。**这份配置负责选类。** 后面还要写英雄组件，让它调用 `BindNativeAction`，移动绑定才会建立。

想在完整的 Nexus 工程里看这两项，打开 **编辑 → 项目设置 → 引擎 → 输入 → 默认类（Default Classes）**。展开后看第二项就能对上这节课。

    Default Player Input Class       [ Enhanced Player Input ]
    Default Input Component Class    [ Lyra Input Component  ]  ← 上节课写的类

<details>
<summary>对照原版 Lyra，为什么第一项用了不同的类？</summary>

原版 [DefaultInput.ini 第 32～33 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultInput.ini#L32) 的第一项选了 `LyraPlayerInput`。它在 [LyraPlayerInput.h 第 17 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraPlayerInput.h#L17) 继承了 UE 的 [UEnhancedPlayerInput](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedPlayerInput.h#L94)，增加了按键延迟跟踪。手写项目还没有这个子类，所以第一项沿用 S01 的引擎父类。第二项 `LyraInputComponent` 与原版相同。

两项各自决定创建哪个对象。默认情况下，[玩家控制器第 725 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/PlayerController.cpp#L725) 用第一项创建 `PlayerInput`，[Pawn 第 780 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L780) 用第二项创建角色的 `InputComponent`。

</details>

<details>
<summary>想看真实源码，按哪几行追？</summary>

1. [UE 的 Pawn.cpp 第 489～495 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L489) 在本地角色还没有输入组件时调用 `CreatePlayerInputComponent()`，接着把结果交给 `SetupPlayerInputComponent`。
2. [同一文件第 776～780 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L776) 优先使用角色的 `OverrideInputComponentClass`。没有指定时，调用 [GetDefaultInputComponentClass](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/UserInterface/InputSettings.cpp#L525) 获取今天配置的默认类，再交给 `NewObject` 创建实例。
3. [原版 LyraHeroComponent.cpp 第 171 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L171) 把 `Pawn->InputComponent` 传给 `InitializePlayerInput`。[第 274 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L274) 用 `Cast<ULyraInputComponent>` 取得同一个对象的具体类型指针，[第 285 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285) 用它绑定移动动作。

</details>

[下一课 · 角色用哪份输入配置？](31_角色用哪份输入配置_LyraPawnData.h.md)
