# 第 34 课 · 英雄组件怎么找到角色身上的扩展组件？

[上一课 · 把组件装到角色上](33_怎么把PawnExtensionComponent装到角色上_LyraCharacter.md) · [学习目录](../../../00_学习目录.md) · [扩展组件速查](../Source/LyraGame/Character/LyraPawnExtensionComponent.h.md)

上次你在 [LyraCharacter.cpp 第 82 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L82) 创建了扩展组件。现在英雄组件手里只有一个 `Pawn`。**把这个角色传给 `FindPawnExtensionComponent`，就能拿到它身上已经创建好的扩展组件。**

假设场上有两个角色，英雄组件在角色 A 身上运行。

```text
角色 A
├── HeroComponent           拿到自己的主人 A
│       ↓
│   FindPawnExtensionComponent(A)
│       ↓
└── PawnExtensionComponent  返回 A 身上这一个

角色 B
└── PawnExtensionComponent  这次不会查到 B 身上
```

## 1. 今天只加一个方法

打开 [手写的 LyraPawnExtensionComponent.h 第 25 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L25)。找到 `public:`，在它正下方、原来 `GetPawnData` 的注释上方，插入这一段。保留原来的 `template<class T>` 和它下面的方法。

```cpp
    // 英雄组件传入要查找的角色 Actor。无出参。
    // 返回这个角色已有的扩展组件指针。传入空指针或找不到组件时返回 nullptr。
    UFUNCTION(BlueprintPure, Category = "Lyra|Pawn")
    static ULyraPawnExtensionComponent* FindPawnExtensionComponent(const AActor* Actor)
    {
        // Actor 有值时，只在它拥有的组件中按类型查找。
        return (Actor ? Actor->FindComponentByClass<ULyraPawnExtensionComponent>() : nullptr);
    }
```

**保存头文件，手写部分就完成了。** 和 [原版 LyraPawnExtensionComponent.h 第 46～52 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L46) 一样，两个方法上下相邻。

```text
public:
    FindPawnExtensionComponent(...)   第 34 课   给我角色，我找组件
    GetPawnData<T>()                  第 32 课   有了组件，我读数据
protected:
    PawnData                          第 32 课   存着数据资产的引用
```

## 2. 为什么能直接用类名调用？

你在 [LyraCharacter.h 第 37～40 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h#L37) 把 `PawnExtComponent` 放在了 `private:` 下。英雄组件无法直接读这个私有成员。Lyra 给它提供了一个 `static` 静态方法，手里只要有角色，就可以通过类名调用。

看原版 [LyraHeroComponent.cpp 第 229 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L229) 和 [第 246～250 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L246)。下面只摘出取值过程，假设角色、组件和数据都已就绪。**这段只读，不用抄。**

```cpp
// ① 在英雄组件里拿到它所属的角色。这里假设是角色 A。
const APawn* Pawn = GetPawn<APawn>();

// ② 把 A 传给今天写的静态方法，返回 A 身上的扩展组件。
const ULyraPawnExtensionComponent* PawnExtComp =
    ULyraPawnExtensionComponent::FindPawnExtensionComponent(Pawn);

// ③ 用这个组件调用第 32 课的方法，取出它保存的角色数据。
const ULyraPawnData* PawnData = PawnExtComp->GetPawnData<ULyraPawnData>();
```

第 ② 行的 `PawnExtComp` 和上一课角色里的 `PawnExtComponent` 名字不同，但在这个例子中，**两个变量指向同一个组件**。第 ③ 行读到的才是你在 Nexus 里见过的 `SimplePawnData`。

## 3. 把 return 这一行拆开看

| 代码 | 传入角色 A 时发生什么 |
| --- | --- |
| `Actor ?` | 看传进来的指针是否为空。这里有角色 A，执行问号后面的查找。 |
| `Actor->FindComponentByClass` | 遍历 A 自己拥有的组件。 |
| `<ULyraPawnExtensionComponent>` | 按类型找，遇到第一个匹配的扩展组件就返回，找不到返回 `nullptr`。 |
| `: nullptr` | 如果一开始传入的就是空指针，直接返回空指针，跳过查找。 |

这里不用传上次的 `TEXT("PawnExtensionComponent")`。那是创建时用的对象名，今天查找用的是尖括号里的组件类型。

<details>
<summary>对照 UE 5.6 源码，为什么只会查角色 A？</summary>

- [PawnComponent.h 第 27～30 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/PawnComponent.h#L27) 的 `GetPawn` 从 `GetOwner()` 取得组件所属的角色。`APawn` 继承 `AActor`，所以这个角色指针可以传给 `const AActor* Actor`。
- [Actor.h 第 3782～3786 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Actor.h#L3782) 把尖括号里的类型交给查找方法。[Actor.cpp 第 3973～3989 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Actor.cpp#L3973) 遍历当前对象的 `OwnedComponents`，找到第一个匹配项就结束。
- [原版 Lyra 第 48～50 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L48) 检查同一个 Pawn 身上只有一个扩展组件。因此本课复用上节课建好的组件，无需再创建一次。
- 本课直接照原版把方法体写在 `.h`。完整 Nexus 的 S01 将同一方法分成 [头文件声明](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h#L31) 和 [实现文件定义](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L94)。手写时保留上面的头文件写法即可，后面新建 `.cpp` 时不用重复定义。

</details>

[下一课 · 创建扩展组件时，谁调用构造函数？](35_创建扩展组件时谁调用构造函数_LyraPawnExtensionComponent.cpp.md)
