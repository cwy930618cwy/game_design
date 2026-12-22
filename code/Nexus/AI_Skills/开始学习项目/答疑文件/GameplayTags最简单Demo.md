# GameplayTags 最简单 Demo（独立文件版）

> 记录时间：2026-12-22
> 目标：用一对全新的独立文件跑通 GameplayTags 的「定义 → 添加 → 检查 → 层级匹配 → 移除」全流程。
> 原则：**不修改任何现有文件**，`NexusCharacterBase` 保持原样，demo 代码全部隔离在新文件里。
> 前提：`Nexus.Build.cs:13` 已包含 `"GameplayTags"` 依赖（你已加好）。

## 一、这次的方案

上一版教程要你改 `NexusCharacterBase.cpp`，侵入了现有代码。这一版改成：

- **新建两个文件**，建一个独立的 Actor 类 `AGameplayTagsDemoActor`
- **完全不动** `NexusCharacterBase` 及任何已有文件
- UBT 会自动编译 `Source` 下的新 `.cpp`，**不需要改 `Build.cs`**（依赖你已加好）
- 跑起来只需把新 Actor 拖进关卡

新增文件位置：

```text
Source/Nexus/GameplayAbilitySystem/GameplayTagsDemo/
├─ GameplayTagsDemoActor.h
└─ GameplayTagsDemoActor.cpp
```

## 二、完整代码

### 2.1 `GameplayTagsDemoActor.h`

```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagsDemoActor.generated.h"

// 独立的 GameplayTags 学习用 Actor，不修改任何现有角色代码
UCLASS()
class NEXUS_API AGameplayTagsDemoActor : public AActor
{
	GENERATED_BODY()

public:
	// 构造函数
	AGameplayTagsDemoActor();

protected:
	// 游戏开始时调用，demo 逻辑都写在这里
	virtual void BeginPlay() override;
};
```

结构说明：

- 继承 `AActor`（不是 `ACharacter`），因为 demo 不需要角色移动/输入
- `UCLASS()` + `GENERATED_BODY()`：让 UE 反射系统识别它
- `NEXUS_API`：模块导出宏
- 只重写 `BeginPlay()`，游戏开始时执行一次

### 2.2 `GameplayTagsDemoActor.cpp`

```cpp
#include "GameplayTagsDemoActor.h"

#include "NativeGameplayTags.h"

// 定义四个标签，STATIC 表示只在本 cpp 内使用
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_State_Alive, "State.Alive");
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_State_Dead, "State.Dead");
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Ability_Fire, "Ability.Fire");
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Ability_Fire_Enhanced, "Ability.Fire.Enhanced");

AGameplayTagsDemoActor::AGameplayTagsDemoActor()
{
	// 本 demo 不需要每帧更新
	PrimaryActorTick.bCanEverTick = false;
}

void AGameplayTagsDemoActor::BeginPlay()
{
	Super::BeginPlay();

	// 1. 创建标签容器，相当于一个「标签背包」
	FGameplayTagContainer MyTags;

	// 2. 往背包里塞两个标签
	MyTags.AddTag(TAG_State_Alive);
	MyTags.AddTag(TAG_Ability_Fire_Enhanced);

	// 3. 检查：背包里有没有 State.Alive
	UE_LOG(LogTemp, Warning, TEXT("【1】有 State.Alive 吗？%s"),
		MyTags.HasTag(TAG_State_Alive) ? TEXT("有") : TEXT("无"));

	// 4. 层级匹配：Enhanced 是 Fire 的子标签，HasTag 会认它是 Fire
	UE_LOG(LogTemp, Warning, TEXT("【2】有 Ability.Fire 吗（层级匹配）？%s"),
		MyTags.HasTag(TAG_Ability_Fire) ? TEXT("有") : TEXT("无"));

	// 5. 精确匹配：Enhanced 不等于 Fire，HasTagExact 就不认了
	UE_LOG(LogTemp, Warning, TEXT("【3】精确有 Ability.Fire 吗？%s"),
		MyTags.HasTagExact(TAG_Ability_Fire) ? TEXT("有") : TEXT("无"));

	// 6. 移除标签
	MyTags.RemoveTag(TAG_State_Alive);
	UE_LOG(LogTemp, Warning, TEXT("【4】移除后还有 State.Alive 吗？%s"),
		MyTags.HasTag(TAG_State_Alive) ? TEXT("有") : TEXT("无"));
}
```

这两个文件已经按上面的内容创建好了，你直接编译就能用。

## 三、逐段讲解

| 代码 | 在干什么 |
| --- | --- |
| `#include "NativeGameplayTags.h"` | 引入原生标签宏和标签容器类型 |
| `UE_DEFINE_GAMEPLAY_TAG_STATIC(变量名, "标签名")` | 在 cpp 里注册一个标签，生成一个 `FNativeGameplayTag` 变量。`STATIC` 表示只在本 cpp 可见，最省事 |
| `FGameplayTagContainer MyTags;` | 建一个空容器，用来装一堆标签 |
| `MyTags.AddTag(TAG_State_Alive);` | 把一个标签放进去 |
| `MyTags.HasTag(TAG_State_Alive)` | 检查有没有这个标签。**注意**：`HasTag` 会连父标签一起认 |
| `MyTags.HasTagExact(TAG_Ability_Fire)` | 精确检查，只认一模一样的标签，不认父子关系 |
| `MyTags.RemoveTag(TAG_State_Alive);` | 移除一个标签 |

**关键点——层级匹配**：

我们塞进去的是 `Ability.Fire.Enhanced`，但 `HasTag(Ability.Fire)` 返回「有」，因为 `Ability.Fire.Enhanced` 是 `Ability.Fire` 的子标签。

而 `HasTagExact(Ability.Fire)` 返回「无」，因为精确匹配不认父子关系。

这就是 GameplayTags 最核心的特性：**点分标签天然有层级语义**，查询父标签时能自动匹配所有子标签。

## 四、怎么看到效果

1. **编译项目**（VS 里 Build，或 UE 里 Live Coding）。新 `.cpp` 在 `Source` 下会被 UBT 自动编译，无需改 `Build.cs`
2. 编译成功后，在内容浏览器的 **C++ Classes** 里找到 `GameplayTagsDemoActor`
3. 右键它 → **创建蓝图子类**（或直接拖）：
   - 拖进 `Lvl_ThirdPerson` 关卡
4. 运行游戏（Play）
5. 打开 **Output Log**（窗口 → 开发者工具 → 输出日志），过滤 `LogTemp`，就能看到 4 行结果

## 五、预期输出

```text
LogTemp: Warning: 【1】有 State.Alive 吗？有
LogTemp: Warning: 【2】有 Ability.Fire 吗（层级匹配）？有
LogTemp: Warning: 【3】精确有 Ability.Fire 吗？无
LogTemp: Warning: 【4】移除后还有 State.Alive 吗？无
```

如果这 4 行都和你预想的一样，说明你已经掌握了 GameplayTags 的基本用法。

## 六、常见错误

| 错误 | 原因 | 解决 |
| --- | --- | --- |
| 编译报 `unresolved external symbol` 或找不到头文件 | `Build.cs` 没加 `GameplayTags` 依赖 | 确认第 13 行有 `"GameplayTags"` |
| 编译报 `UE_DEFINE_GAMEPLAY_TAG 只能在 cpp 里用` | 把定义写进 `.h` 了 | 定义必须放 `.cpp`，`.h` 里只能用 `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 声明 |
| 运行时没日志 | Actor 没被拖进关卡，`BeginPlay` 没执行 | 按第四节把 `GameplayTagsDemoActor` 拖进关卡 |
| 内容浏览器里找不到类 | 没编译成功 | 先编译，再找 C++ Classes |

## 七、下一步可以试什么

- 换成 `UE_DECLARE_GAMEPLAY_TAG_EXTERN` + `UE_DEFINE_GAMEPLAY_TAG`，把标签共享给其他类用
- 用 `Config/DefaultGameplayTags.ini` 配置标签，不写 C++ 定义
- 在 Actor 里加一个 `FGameplayTagContainer` 成员变量（而不是局部变量），做成真正的「状态容器」
- 结合 `IGameplayTagAssetInterface`，让外部能查询对象身上的标签

---

*本文件记录的是 2026-12-22 的学习 demo。*
