# 第 20 课 · 已经有移动组件了，为什么还要 CastChecked？

[上一课 · 调整模型朝向](19_为什么要把角色模型转负90度_LyraCharacter.cpp.md) · [学习目录](../../../00_学习目录.md) · [完整 S01 文件速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

第 17 课你在 `Super(...)` 里告诉 UE，创建移动组件时用 `ULyraCharacterMovementComponent`。今天要给**同一个组件**设置重力和加速度。

先看原版 [LyraCharacter.cpp 第 49～51 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L49)。第一行最容易让人疑惑，明明已经选好了 Lyra 的移动组件，为什么又写了一遍类名？

**因为实际创建的是 Lyra 的子类，`GetCharacterMovement()` 的返回类型仍是 UE 的父类指针。** `CastChecked` 让你把同一个对象当作 Lyra 移动组件来使用。

## 1. 今天只加三行

在 Rider 里按 `Ctrl+P` 搜 `LyraCharacter.cpp`，打开[你手写的这一份](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)。第 16 行已经引入 `LyraCharacterMovementComponent.h`，不用再加头文件。

找到[第 34 行的 SetRelativeRotation](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L34)。在它下面、创建相机的注释之前插入以下代码。

    // 取回当前角色已有的移动组件。传入父类指针，返回指向同一个组件的 Lyra 子类指针。
    ULyraCharacterMovementComponent* LyraMoveComp = CastChecked<ULyraCharacterMovementComponent>(GetCharacterMovement());

    // 重力倍率设为 1，沿用基础重力。
    LyraMoveComp->GravityScale = 1.0f;

    // 最大加速度设为 2400 厘米/秒²，使用原版 Lyra 的数值。
    LyraMoveComp->MaxAcceleration = 2400.0f;

写完后，构造函数里面依次是 **胶囊体尺寸 → 网格朝向 → 移动参数 → 创建相机**。下面只读，不用再抄。

## 2. 从最里面的括号开始读

先回到[你第 21～22 行写的 Super](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L21)。这几步发生在同一个角色身上。

    ① 你指定要创建的类      ULyraCharacterMovementComponent
                                  ↓
    ② UE 父类创建组件       父类成员 CharacterMovement 保存它
                                  ↓
    ③ GetCharacterMovement() 取回它，返回类型是 UCharacterMovementComponent*
                                  ↓
    ④ CastChecked<...>      按 ULyraCharacterMovementComponent* 使用它
                                  ↓
    ⑤ LyraMoveComp          用这个局部变量改重力和加速度

**第 ③ 步为什么会变成父类指针？** 点开 UE 的 [Character.h 第 401 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L401)，看方法名前面的返回类型。

    // 无入参，直接返回当前角色保存的移动组件指针。
    FORCEINLINE UCharacterMovementComponent* GetCharacterMovement() const { return CharacterMovement; }

`ACharacter` 给所有继承它的角色用，所以这个方法用通用的 `UCharacterMovementComponent*` 接住不同的移动组件。你在[第 12 课第 14 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacterMovementComponent.h#L14)写过，Lyra 的移动组件正是这个类的子类。

    父类的成员 CharacterMovement ────┐
                                     ├──→ 同一个 ULyraCharacterMovementComponent 对象
    今天的局部变量 LyraMoveComp ─────┘

把今天的长句从右向左拆开看。

| 写法 | 具体含义 |
| --- | --- |
| `GetCharacterMovement()` | 括号里不传参数，取当前角色的移动组件 |
| `CastChecked<ULyraCharacterMovementComponent>(...)` | 圆括号里传刚取回的指针，尖括号里指定希望使用的类型。要求对象是这个类型或其子类 |
| `ULyraCharacterMovementComponent* LyraMoveComp` | 把返回的指针存入局部变量，接下来用 `->` 访问这个组件的属性 |

如果把第 17 课的类型指定去掉，父类默认创建的是普通 UE 移动组件。`CastChecked` 无法把它变成 Lyra 的组件。在启用检查的构建中，传入空指针或类型不匹配会报错。可以对照 [UE 的 Casts.h 第 202～218 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/Templates/Casts.h#L202)。

## 3. 那昨天的 GetMesh() 怎么不用转换？

| 取组件的方法 | 方法返回什么类型 | 局部变量要什么类型 |
| --- | --- | --- |
| [GetCapsuleComponent()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L407) | `UCapsuleComponent*` | `UCapsuleComponent*` |
| [GetMesh()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L390) | `USkeletalMeshComponent*` | `USkeletalMeshComponent*` |
| [GetCharacterMovement()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L401) | `UCharacterMovementComponent*` | `ULyraCharacterMovementComponent*` |

前两行的类型本来就对得上。第三行想用子类指针，所以原版 Lyra 写了 `CastChecked`。

**只设置今天这两个属性，必须转换吗？** 可以直接用父类指针，因为 [GravityScale](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/CharacterMovementComponent.h#L155) 和 [MaxAcceleration](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/CharacterMovementComponent.h#L284) 都定义在 UE 父类里。练习沿用原版构造函数的写法，同时明确这里预期拿到 Lyra 的移动组件。

## 4. 这两个数影响什么？

- **`GravityScale = 1.0f`**。看 [UE 的 GetGravityZ()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3478)，它用基础重力乘这个倍率。乘 1 就保持原值。UE [默认也是 1](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L669)，所以这一行不会让角色掉得更快。
- **`MaxAcceleration = 2400.0f`**。UE [默认值为 2048](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L725)，Lyra 把它提高到 2400 厘米/秒²。看 [ScaleInputAcceleration()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L7937)，它用这个上限和输入向量计算加速度。只看这一步，输入向量长度为 1 时得到 2400，长度为 0.5 时得到 1200。

`2400` 表示速度可以改变得多快。地面行走的最高速度由另一个参数 [MaxWalkSpeed](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/CharacterMovementComponent.h#L264) 控制，今天没有修改它。

**保存 `LyraCharacter.cpp` 就完成了。** 这三行对应 [S01 第 35～37 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L35)。原版随后还有摩擦和制动参数，留到后面再写。今天不用打开蓝图或编译。

[下一课 · 松开 W 后，角色怎么停下来？](21_松开W后角色怎么停下来_LyraCharacter.cpp.md)
