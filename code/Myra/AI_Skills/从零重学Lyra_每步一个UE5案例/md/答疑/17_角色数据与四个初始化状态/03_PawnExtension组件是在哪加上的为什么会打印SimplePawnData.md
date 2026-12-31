# 第 17 课答疑 · 我只选了 SimplePawnData，PawnExtension 组件是哪来的？

[回到第 17 课](../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md) · [本课答疑](00_本课答疑.md) · [有日志就代表初始化完成了吗？](01_读到PawnData为什么还没就绪.md)

**角色自己带着这个组件。** 第 17 课第 2 步合并 C++ 时，你已经在 [LyraCharacter.cpp 第 30 行](../../../../../Source/Myra/Character/LyraCharacter.cpp#L30)给角色加了它。第 4 步在「细节」里选 `SimplePawnData`，决定的是这个角色开局要把哪份数据交给组件。

## 先看你地图里的 PracticeHero

我在你的 `L_Practice` 里查到，下面两项同时存在。它们都属于同一个角色。

```text
PracticeHero（关卡里的角色）
├─ PawnExtComponent ──→ PawnExtensionComponent  ← C++ 创建的组件
└─ PracticePawnData ──→ SimplePawnData          ← 你在「细节」里选的资产
```

第 12 课把角色拖进地图时，还没写这个组件。为什么现在不需要重新拖一遍？

```text
ALyraCharacter           第 17 课在这个 C++ 类里加了组件
  └─ Character_Default   父蓝图继承了它
      └─ B_SimpleHeroPawn   第 11 课创建的子蓝图也继承了它
```

`PracticeHero` 就是放在地图里的一个 `B_SimpleHeroPawn`。这次编译并重开工程后，原来放好的角色也有了这个组件。**不用再点「＋ 添加」。**

## 在 Rider 里按 30 → 39 → 46 看一遍

### ① 第 30 行，角色给自己创建组件

打开 [Source/Myra/Character/LyraCharacter.cpp](../../../../../Source/Myra/Character/LyraCharacter.cpp#L30)，找到构造函数 `ALyraCharacter::ALyraCharacter`。

```cpp
PawnExtComponent = CreateDefaultSubobject<ULyraPawnExtensionComponent>(TEXT("PawnExtensionComponent"));
```

一行里三个名字很像，分别读就清楚了。

| 代码 | 在这个角色身上代表什么 |
| --- | --- |
| `ULyraPawnExtensionComponent` | 要创建哪种组件。这是 C++ 类名 |
| `"PawnExtensionComponent"` | 给创建出来的这个组件起的名字 |
| `PawnExtComponent` | 角色用这个成员变量记住组件，稍后通过它调用函数 |

想在编辑器里看它，按 **Ctrl + 空格**，双击「内容 → Characters → Heroes → **B_SimpleHeroPawn**」。在完整蓝图编辑器左上角的「组件」里找 `PawnExtensionComponent`。这里只看一眼就行。

### ② 第 39 行，点击「运行」后，角色把数据交给组件

还在 [LyraCharacter.cpp](../../../../../Source/Myra/Character/LyraCharacter.cpp#L34)。UE 初始化关卡里这个角色的各个组件后，会调用角色的 `PostInitializeComponents()`。

```cpp
if (GetWorld()->IsGameWorld() && PracticePawnData)
{
    PawnExtComponent->SetPawnData(PracticePawnData);
}
```

把第 39 行读成一句话就行。**请我身上的这个组件，收下我在关卡里选的那份数据。**

- 箭头左边的 `PawnExtComponent` 就是第 30 行创建的组件。
- 括号里的 [`PracticePawnData`](../../../../../Source/Myra/Character/LyraCharacter.h#L25) 就是「细节 → Practice Pawn Data」那一格。你选了 `SimplePawnData`。

### ③ 第 46 行，组件收下数据，打印资产名

现在换文件。打开 [LyraPawnExtensionComponent.cpp 的 SetPawnData](../../../../../Source/Myra/Character/LyraPawnExtensionComponent.cpp#L42)。

```cpp
if (!InPawnData || PawnData) return;
PawnData = InPawnData;
UE_LOG(LogTemp, Display, TEXT("S01 PawnData=%s"), *GetNameSafe(InPawnData));
CheckDefaultInitialization();
```

`InPawnData` 是刚传进来的参数，`PawnData` 是组件保存它的成员变量。三个名字指向的都是**同一份资产**。

```text
角色的 PracticePawnData  →  函数参数 InPawnData  →  组件的 PawnData
       SimplePawnData          SimplePawnData          SimplePawnData
```

第 46 行的 `S01 PawnData=` 是我们写在代码里的固定文字。`GetNameSafe(InPawnData)` 取出资产名 `SimplePawnData`，填进 `%s` 的位置。所以你看到了这行日志。

```text
LogTemp: Display: S01 PawnData=SimplePawnData
```

打印之后，第 47 行才调用 `CheckDefaultInitialization()` 继续检查状态。看到这行就能确认组件收到了数据，四个状态的进度可以看[第 1 问](01_读到PawnData为什么还没就绪.md)。

## 想知道自己有没有捋顺？

**如果把 Practice Pawn Data 清空，组件还在吗？** 还在。第 30 行照样创建它。空的是角色选的资产，所以第 37 行的条件不成立，第 39 行不会传数据，这次运行也就没有新的第 46 行日志。做完第 5 步的对照实验，记得停下游戏，选回 `SimplePawnData`，保存地图。

## 和原版 Lyra 对照

- **谁创建组件**　[Lyra 5.6.1 的 ALyraCharacter 构造函数第 64 行](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L64)和 Myra 的第 30 行写法相同。[UE 5.6 的 CreateDefaultSubobject](C:/ue5/epic/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/UObject/Object.h#L144) 说明了每个实例都会有自己的默认子对象。
- **为什么没像相机那样挂到胶囊上**　[这个扩展组件](../../../../../Source/Myra/Character/LyraPawnExtensionComponent.h#L9)继承 [UPawnComponent](C:/ue5/epic/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/PawnComponent.h#L17)，经 [UGameFrameworkComponent](C:/ue5/epic/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkComponent.h#L14) 继承 `UActorComponent`。它没有独立空间位置。[相机用到的 SetupAttachment](C:/ue5/epic/UE_5.6/Engine/Source/Runtime/Engine/Classes/Components/SceneComponent.h#L716) 用于有空间层级的场景组件。
- **谁传数据**　Myra 手放角色的练习借用 [UE 的 ULevel::RouteActorInitialize](C:/ue5/epic/UE_5.6/Engine/Source/Runtime/Engine/Private/Level.cpp#L3827) 调用的 `PostInitializeComponents`。原版自动生成玩家角色时，由 [ALyraGameMode::SpawnDefaultPawnAtTransform_Implementation](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L345) 找到组件，再调用 [SetPawnData](C:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L360)。`PracticePawnData` 和这条 S01 日志是本课为了看清传值过程加的。
- **谁打印名字**　[UE 的 GetNameSafe](C:/ue5/epic/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/UObject/UObjectBaseUtility.h#L878) 取出名字，Myra 的 [UE_LOG](../../../../../Source/Myra/Character/LyraPawnExtensionComponent.cpp#L46) 输出整行。
