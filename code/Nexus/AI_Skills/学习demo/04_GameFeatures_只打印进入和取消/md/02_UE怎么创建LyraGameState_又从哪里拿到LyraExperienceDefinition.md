# UE 怎么创建 LyraGameState？LyraExperienceDefinition 又在哪？

只看 Demo 04 的单机开局。假设你在关卡的「世界设置 → 游戏模式覆盖」里选了 `LyraGameMode`。

| 你在找什么 | 从哪里来 | 代码从哪里拿到它 |
| --- | --- | --- |
| 本局的 `LyraGameState` | UE 开局时创建一个游戏状态对象 | `GameMode` 继承来的成员变量 `GameState` |
| 本局用的 `LyraExperienceDefinition` | 这个 C++ 类自带的默认配置 | `GetDefault<ULyraExperienceDefinition>()` |

## 一、我没给 InitGameState 传参数，里面怎么能直接用 GameState？

打开 [LyraGameMode.cpp 第 20 行](../Source/LyraGame/GameModes/LyraGameMode.cpp#L20)。先盯住最左边的 `GameState`。

```cpp
// 从本局的游戏状态对象上，找到玩法管理组件。
GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
```

这个变量藏在父类里。[LyraGameMode.h 第 8 行](../Source/LyraGame/GameModes/LyraGameMode.h#L8) 写了 `ALyraGameMode : public AGameModeBase`。所以 UE 在 [AGameModeBase 第 92 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/GameModeBase.h#L92) 和 [第 133 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/GameModeBase.h#L133) 声明的两个成员，我们都可以直接用。

```cpp
// GameStateClass 记录“这局要创建哪种游戏状态”。
TSubclassOf<AGameStateBase> GameStateClass;

// GameState 保存“这局已经创建出来的那个对象”。
TObjectPtr<AGameStateBase> GameState;
```

### 第 1 步 · 我们在构造函数里指定类型

[LyraGameMode.cpp 第 10 行](../Source/LyraGame/GameModes/LyraGameMode.cpp#L10)

```cpp
// 告诉 UE，这一局要创建 ALyraGameState。此时只填了类型。
GameStateClass = ALyraGameState::StaticClass();
```

### 第 2 步 · UE 真正创建对象，并把它存起来

在 UE 5.6 的 [GameModeBase.cpp 第 132 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L132)，父类的 `PreInitializeComponents()` 执行了这句。**这就是你在 Demo 里找不到的那次赋值。**

```cpp
// 右边按 GameStateClass 创建对象，左边 GameState 接住返回的对象指针。
GameState = World->SpawnActor<AGameStateBase>(GameStateClass, SpawnInfo);
```

从右往左读。括号里的 `GameStateClass` 已经填了 `ALyraGameState`，所以 UE 实际创建的是 [ALyraGameState](../Source/LyraGame/GameModes/LyraGameState.h#L10)。尖括号里的 `AGameStateBase` 是返回指针的基类类型。`SpawnInfo` 是 UE 准备的生成参数。

创建过程中还会执行 [LyraGameState.cpp 第 8 行](../Source/LyraGame/GameModes/LyraGameState.cpp#L8)，把玩法管理组件装在这个对象上。

### 第 3 步 · UE 才调用我们写的 InitGameState()

```text
引擎 GameModeBase.cpp
  第 132 行   GameState = ...      对象已经存进成员变量
  第 143 行   InitGameState()      调用我们重写的方法
                    ↓
示例 LyraGameMode.cpp
  第  20 行   GameState->...       直接使用同一个成员变量
```

所以 [引擎第 143 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L143) 调用 [我们的 InitGameState()](../Source/LyraGame/GameModes/LyraGameMode.cpp#L14) 时，括号里什么都不用传。你也可以把方法里的 `GameState` 读成 `this->GameState`。

## 二、LyraExperienceDefinition 在哪？我怎么没看到有人创建它？

**你要找的插件名单就在 [LyraExperienceDefinition.h 第 15 行](../Source/LyraGame/GameModes/LyraExperienceDefinition.h#L15)。** 这份 Demo 只有这个头文件，没有单独的玩法蓝图或数据资产。

```cpp
// 这份玩法的默认名单只有一个插件。
TArray<FString> GameFeaturesToEnable = { TEXT("ShooterTests") };
```

这个类的默认对象由 UE 管理，叫 **类默认对象（CDO）**。可以把它理解成 UE 为这个类保存的一份默认值。换一局游戏会有新的游戏状态，仍然可以读取同一份默认配置。

[LyraGameMode.cpp 第 23 行](../Source/LyraGame/GameModes/LyraGameMode.cpp#L23) 把取配置和传配置写在了一起。拆开就是下面两句。

```cpp
// ① 从 UE 取出这个类的默认对象，临时给它起名 Experience。
const ULyraExperienceDefinition* Experience = GetDefault<ULyraExperienceDefinition>();

// ② 把拿到的配置交给刚才从 GameState 上找到的管理组件。
ExperienceComponent->SetCurrentExperience(Experience);
```

到了 [管理组件第 6 行](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L6)，参数名换成了 `CurrentExperience`，指向的还是同一个对象。于是 [第 12 行](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L12) 读 `CurrentExperience->GameFeaturesToEnable` 就能拿到 `ShooterTests`。

<details>
<summary>想追到引擎里，默认对象到底放在哪个变量里？</summary>

[GetDefault 的实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/UObject/UObjectGlobals.h#L2104) 先通过 `StaticClass()` 找到这个类，再调用 [GetDefaultObject()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/UObject/Class.h#L3509)。UE 会在需要时创建默认对象，并用 [UClass 的 ClassDefaultObject 成员](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/UObject/Class.h#L3103) 保存它。本例只读取这份默认值。

</details>

## 把两条线合起来

```text
GameState 身上找到的组件       从默认配置读到的玩法
           ↓                           ↓
  ExperienceComponent->SetCurrentExperience(Experience);
           谁来执行                    传给它什么
```

[看第 23 行的放大图](04_第23行的组件和玩法从哪来.png) · [接着看谁调用谁，最后打印「进入了」](00_点运行进入_点停止取消.md)
