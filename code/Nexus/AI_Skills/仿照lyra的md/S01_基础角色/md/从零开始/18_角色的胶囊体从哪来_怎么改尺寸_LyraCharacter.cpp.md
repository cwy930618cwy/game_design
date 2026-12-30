# 第 18 课 · 角色的胶囊体从哪来，怎么改尺寸？

[上一课 · 组装移动组件和相机](17_怎么把移动组件和相机装到角色上_LyraCharacter.cpp.md) · [学习目录](../../../00_学习目录.md) · [完整 S01 文件速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

上一课你学会了两种写法。今天看原版 Lyra 的第三种。

| 角色身上的组件 | 父类已经做了什么 | Lyra 接着做什么 |
| --- | --- | --- |
| 移动组件 | 父类会创建它 | 提前用 `SetDefaultSubobjectClass` 指定 Lyra 的派生类 |
| 相机 | 父类没有创建这台相机 | 用 `CreateDefaultSubobject` 创建一台 |
| **胶囊体** | **父类已创建好，类型也合适** | **用 `GetCapsuleComponent()` 取出来，改尺寸** |

胶囊体是包住角色的碰撞形状。角色走向一堵会阻挡它的墙时，移动组件用这个形状判断还能往前走多远。今天就改这个形状的宽度和高度。

## 1. 继续写昨天的文件，只加三行

在 Rider 按 `Ctrl+P` 搜 `LyraCharacter.cpp`，打开[你手写的这份](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)。看清路径里有 `AI_Skills/学习仿照lyra项目`。这次不用新建 C++ 文件，也不用改 `LyraCharacter.h`。

**第一处，加一个头文件。** 在原来[第 7 行的相机头文件](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L7)下方、移动组件头文件上方插入。

    // 引入胶囊体组件的完整定义，下面要调用它的尺寸初始化方法。
    #include "Components/CapsuleComponent.h"

**第二处，在构造函数的左大括号 `{` 之后、创建相机之前加两行。** 找到 `CameraComponent = CreateDefaultSubobject`，在它和它上方的注释之前插入下面这一段。

    // 取出父类为当前角色创建的胶囊体。无入参，返回现有组件的指针。
    UCapsuleComponent* CapsuleComp = GetCapsuleComponent();

    // 按原版 Lyra 的尺寸初始化。第一个参数是半径，第二个是半高，单位厘米。无返回值。
    CapsuleComp->InitCapsuleSize(40.0f, 90.0f);

写完的顺序如下。第 17 课的 `Super(...)` 和相机代码都保留。

    ALyraCharacter 的构造函数
    │
    ├── : Super(...)                     上节课，交给父类构造
    {
        ① GetCapsuleComponent()          今天加，取出已有的胶囊体
        ② InitCapsuleSize(...)           今天加，改这个胶囊体的尺寸

        ③ CreateDefaultSubobject(...)    原来就有，创建相机
        ④ SetRelativeLocation(...)       原来就有，设置相机位置
    }

**到这里就写完了。** 下面只读源码，不用继续抄。

## 2. 没有给胶囊体写成员变量，怎么就能拿到它？

打开 UE 的 [Character.cpp 第 76～77 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L76)。在你进入构造函数的大括号前，`ACharacter` 已经执行过这两句。

    // 父类创建胶囊体，把指针保存在自己的成员 CapsuleComponent 里。
    CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(ACharacter::CapsuleComponentName);

    // UE 先给它设置默认半径 34 厘米、半高 88 厘米。
    CapsuleComponent->InitCapsuleSize(34.0f, 88.0f);

接着看 [Character.h 第 407 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L407)。你调用的 `GetCapsuleComponent()` 的实现只有一句 `return`。

    // 无须传入角色。这个成员函数直接返回当前角色保存的胶囊体指针。
    FORCEINLINE class UCapsuleComponent* GetCapsuleComponent() const { return CapsuleComponent; }

再回头看你写的第一行。

    UCapsuleComponent*   CapsuleComp   =   GetCapsuleComponent();
    └─ 返回的指针类型     └─ 你取的局部变量名   └─ 从当前角色取出来

    父类成员 CapsuleComponent ───→ 同一个胶囊体 ←─── 你的局部变量 CapsuleComp
                                       ↑
                          移动组件也用它来移动角色

[UE 第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L84)把它设为根组件，[第 113 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L113)又把它交给移动组件。你通过 `CapsuleComp` 改了尺寸，移动组件用的就是改完后的那个胶囊体。构造函数结束后，局部变量消失，角色依然保存着它。

## 3. 为什么传 40 和 90，得到的却是宽 80、高 180？

看原版 [LyraCharacter.cpp 第 39～41 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L39)。这两个数字就是 Lyra 写在角色构造函数里的初始值。`InitCapsuleSize` 接收的是**半径**和**半高**。半高从中心量到顶端，已经算进上面的半球。

                  顶端
                ╭──────╮       ↑
               ╱        ╲      │
              │          │     │ 半高 90 厘米
              │          │     │
              │     ●───→│     ↓ 从中心到右侧是半径 40 厘米
              │          │
              │          │
               ╲        ╱
                ╰──────╯
                  底端

| 同一个胶囊体，按未缩放的尺寸算 | 半径 | 半高 | 总宽度 | 总高度 |
| --- | ---: | ---: | ---: | ---: |
| UE 父类初始化后 | 34 | 88 | 68 | 176 |
| Lyra 重新设置后 | 40 | 90 | 80 | 180 |

表里单位都是厘米。`90 × 2 = 180`，上下两个圆头已经包含在内。这里量的是碰撞形状，角色模型的身高不会跟着改变。

## 4. 对照原版时，为什么还有一行没写？

原版 [第 41 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L41)设置**碰撞形状有多大**，[第 42 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L42)指定**它与哪些对象发生碰撞**。第二句使用的 `LyraPawnCapsule` 来自原版 [DefaultEngine.ini 第 208 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultEngine.ini#L208)。手写项目目前只有 `Source` 和 `Plugins`，这条配置留到讲碰撞规则时再接入。

本课按 [S01 第 25～26 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L25)提取尺寸设置。原版第 40 行还有一句检查，本课沿用 S01 的简化写法。[UE 的 InitCapsuleSize 定义](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Components/CapsuleComponent.h#L181)也说明了它适合在构造函数里初始化尺寸。

**保存 `LyraCharacter.cpp` 即可，不用打开蓝图或编译。** 想再对照上节课的两种写法，可以回看[第 17 课答疑](../答疑/17_为什么相机用CreateDefaultSubobject而移动用SetDefaultSubobjectClass.md)。

[下一课 · 为什么要把角色模型转 −90°？](19_为什么要把角色模型转负90度_LyraCharacter.cpp.md)
