# LyraCharacter.cpp · 一个角色如何组装起来

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Character/LyraCharacter.cpp](../../../../../../../Source/LyraGame/Character/LyraCharacter.cpp)。Lyra 对照路径为 `Source/LyraGame/Character/LyraCharacter.cpp`。

## 它在角色中负责什么

父类构造前先用 SetDefaultSubobjectClass 指定移动组件类型。接着配置胶囊、模型朝向和移动参数，最后创建角色扩展组件和相机。

## 数据从哪里来

CharacterMovementComponentName 由 ACharacter 提供。InitCapsuleSize 的 40、90 分别是半径和半高，单位厘米。相机位于角色后方 300、上方 75 厘米。

## 第一次看构造函数，先读这三行

下面摘自同一个构造函数，省略了中间的参数设置。

```cpp
// 第一步，父类创建角色时，用 Lyra 的类型创建原有的移动组件。
: Super(ObjectInitializer.SetDefaultSubobjectClass<ULyraCharacterMovementComponent>(ACharacter::CharacterMovementComponentName))

// 第二步，为当前角色创建一个扩展组件，保存返回的组件指针。
PawnExtComponent = CreateDefaultSubobject<ULyraPawnExtensionComponent>(TEXT("PawnExtensionComponent"));

// 第三步，为同一个角色创建相机，保存返回的相机指针。
CameraComponent = CreateDefaultSubobject<ULyraCameraComponent>(TEXT("CameraComponent"));
```

| 看到的名字 | 它从哪里来 | 在蓝图里需要填吗 |
| --- | --- | --- |
| `ObjectInitializer` | UE 创建对象时把它传进构造函数 | 无需填写 |
| `ACharacter::CharacterMovementComponentName` | UE 父类给默认移动组件取的名字 | 无需填写，原来的移动组件位置会使用新类型 |
| `ULyraPawnExtensionComponent` | [扩展组件头文件](LyraPawnExtensionComponent.h.md) 声明的 C++ 类 | 无需填写，尖括号里已经指定类型 |
| `TEXT("PawnExtensionComponent")` | 这是当前角色内部的组件名，供引擎识别同一个默认子对象 | 无需填写，它与模型路径无关 |
| `PawnExtComponent` | [角色头文件](LyraCharacter.h.md) 里声明的成员，指向刚创建的组件 | 选中组件可以看到它的 Pawn Data 设置 |

**创建第二个角色时会发生什么？** 两个角色执行同一份构造代码，各有一个自己的移动组件、一台相机和一个扩展组件。修改其中一个实例的位置，不会移动另一个实例。模型和输入配置可以通过父蓝图共用。

## 从这里接着看

在蓝图组件树里找胶囊体、网格、移动、PawnExtensionComponent 和 CameraComponent。接管通知都转发给 PawnExtComponent。

[LyraCharacterMovementComponent.h](LyraCharacterMovementComponent.h.md) · [LyraCameraComponent.h](../Camera/LyraCameraComponent.h.md) · [LyraCharacter.h](LyraCharacter.h.md) · [LyraPawnExtensionComponent.cpp](LyraPawnExtensionComponent.cpp.md) · [Character_Default.uasset](../../../Content/Characters/Character_Default.uasset.md)

