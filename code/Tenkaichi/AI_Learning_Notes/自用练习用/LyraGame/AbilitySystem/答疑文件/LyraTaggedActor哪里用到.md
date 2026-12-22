# `LyraTaggedActor.h` 哪里用到

> 对应源码：`E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\`
> 这个文件是一个**带玩法标签的 Actor 基类**：`ALyraTaggedActor : AActor, IGameplayTagAssetInterface`，多了一个 `StaticGameplayTags` 容器，并实现了接口的 `GetOwnedGameplayTags`（把静态标签吐出去）；`CanEditChange` 用来禁掉 `AActor` 自带的 `Tags` 字段。
> 一句话：**C++ 里没有任何代码直接引用 `ALyraTaggedActor`**；它是给**蓝图当父类**用的（角色外观部件 `B_Manny` / `B_Quinn` / `B_TinplateUE4` 都继承它），它们的 `StaticGameplayTags` 通过 `IGameplayTagAssetInterface::GetOwnedGameplayTags` 被 `LyraPawnComponent_CharacterParts` 收集，用来按标签选身体网格。

---

## 一、全景图：谁用到谁

```text
  蓝图父类继承（资产，不写 C++ 代码）
    B_Manny / B_Quinn / B_TinplateUE4（Content\Characters\Cosmetics\）
      │ 父类 = ALyraTaggedActor
      │ 配 StaticGameplayTags（Details 面板里填）
      ▼
  ALyraTaggedActor（本文件）
      ├─ .h:13   class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface
      ├─ .h:33   StaticGameplayTags 成员（EditAnywhere / BlueprintReadOnly）
      ├─ .cpp:15 GetOwnedGameplayTags → TagContainer.AppendTags(StaticGameplayTags)
      └─ .cpp:19 CanEditChange → 禁掉 AActor::Tags 的编辑
      │  通过 IGameplayTagAssetInterface 接口被调用
      ▼
  FLyraCharacterPartList::CollectCombinedTags（LyraPawnComponent_CharacterParts.cpp:135-151）
      │  :143  Cast<IGameplayTagAssetInterface>(SpawnedComponent->GetChildActor())
      │  :145  TagInterface->GetOwnedGameplayTags(Result)   ← 调到本文件的实现
      ▼
  ULyraPawnComponent_CharacterParts::GetCombinedTags / BroadcastChanged（:319 / :332）
      │  :340  MergedTags = GetCombinedTags(FGameplayTag())
      │  :341  BodyMeshes.SelectBestBodyStyle(MergedTags)  ← 按标签选身体网格
      ▼
  换模型 / 换物理资产
```

---

## 二、用到它的地方就 3 处

| # | 文件 | 行 | 干什么 |
|---|---|---|---|
| 1 | `AbilitySystem\LyraTaggedActor.h` | `:13` / `:22` / `:33-34` | 类声明（继承接口）、接口函数声明、`StaticGameplayTags` 成员 |
| 2 | `AbilitySystem\LyraTaggedActor.cpp` | `:13-16` / `:19-28` | `GetOwnedGameplayTags` 实现、`CanEditChange` 实现 |
| 3 | `Cosmetics\LyraPawnComponent_CharacterParts.cpp` | `:143-145` | 通过接口收集子 Actor 的标签（唯一调用方） |

**蓝图侧**：`Content\Characters\Cosmetics\B_Manny.uasset`、`B_Quinn.uasset`、`B_TinplateUE4.uasset` 三个外观部件蓝图以 `ALyraTaggedActor` 为父类——它们在编辑器里填 `StaticGameplayTags`。

---

## 三、第 1 处：类声明 + 成员（`LyraTaggedActor.h`）

`.h:11-15` 类声明：

```cpp
// An actor that implements the gameplay tag asset interface
UCLASS()
class ALyraTaggedActor : public AActor, public IGameplayTagAssetInterface
{
	GENERATED_BODY()
```

- 第一个继承 `AActor`：它是个 Actor，能放在世界里。
- 第二个继承 `IGameplayTagAssetInterface`：引擎现成的「带标签资产」接口——有了它，别人可以 `Cast<IGameplayTagAssetInterface>` 然后问「你身上有哪些标签」。
- 用 `GENERATED_BODY()`（普通 UCLASS 的宏），不是接口那种 `GENERATED_UINTERFACE_BODY()`——因为这里它是**实现接口的类**，不是定义接口。

`.h:22` 接口函数声明：

```cpp
virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
```

- 接口唯一必须实现的虚函数，形参是非 const 引用——**函数往里填标签**。

`.h:26-28` 编辑器专属：

```cpp
#if WITH_EDITOR
virtual bool CanEditChange(const FProperty* InProperty) const override;
#endif
```

- `FProperty` 和 `CanEditChange` 在打包构建里不存在，所以必须用 `WITH_EDITOR` 包住。

`.h:33-34` 数据成员：

```cpp
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Actor)
	FGameplayTagContainer StaticGameplayTags;
```

- `EditAnywhere`：编辑器 Details 面板能填。
- `BlueprintReadOnly`：蓝图里能读不能改（对比 `BlueprintReadWrite`）。
- 这就是这个 Actor 的「静态标签」列表。

---

## 四、第 2 处：两个实现（`LyraTaggedActor.cpp`）

`.cpp:13-16`：

```cpp
void ALyraTaggedActor::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	TagContainer.AppendTags(StaticGameplayTags);
}
```

- 别人通过 `IGameplayTagAssetInterface` 来问我「你有哪些标签」，我就把 `StaticGameplayTags` 全部追加进它给的容器里。
- `AppendTags` 是追加不是覆盖——调用方可以先收集别人的标签再调我。

`.cpp:19-28`：

```cpp
bool ALyraTaggedActor::CanEditChange(const FProperty* InProperty) const
{
	// Prevent editing of the other tags property
	if (InProperty->GetFName() == GET_MEMBER_NAME_CHECKED(AActor, Tags))
	{
		return false;
	}

	return Super::CanEditChange(InProperty);
}
```

- `AActor` 自己本来就有一个 `Tags` 字段（`FName` 数组，跟玩法标签不是一回事）。
- 这个 Actor 要用的是 `StaticGameplayTags`（`FGameplayTagContainer` 玩法标签），所以把 `AActor::Tags` 在编辑器里禁掉，避免策划填错地方。
- 其它属性都交给父类判断。

---

## 五、第 3 处：唯一调用方（`LyraPawnComponent_CharacterParts.cpp:135-151`）

```cpp
FGameplayTagContainer FLyraCharacterPartList::CollectCombinedTags() const
{
	FGameplayTagContainer Result;

	for (const FLyraAppliedCharacterPartEntry& Entry : Entries)
	{
		if (Entry.SpawnedComponent != nullptr)
		{
			if (IGameplayTagAssetInterface* TagInterface = Cast<IGameplayTagAssetInterface>(Entry.SpawnedComponent->GetChildActor()))
			{
				TagInterface->GetOwnedGameplayTags(/*inout*/ Result);
			}
		}
	}

	return Result;
}
```

- `Entry.SpawnedComponent->GetChildActor()` 拿到的是角色身上挂的一个「外观部件 Actor」（比如一个背包、一顶帽子）——这些部件的蓝图就是 `ALyraTaggedActor` 子类。
- `Cast<IGameplayTagAssetInterface>`：看它有没有实现这个接口；实现类（`ALyraTaggedActor` 及它的蓝图子类）能 Cast 成功。
- `TagInterface->GetOwnedGameplayTags(Result)`：**虚函数调用**，跳进 `ALyraTaggedActor::GetOwnedGameplayTags`（`.cpp:13`），把 `StaticGameplayTags` 追加进 `Result`。
- 结果：所有外观部件的标签合并成一份。

**这些标签拿去哪用**（`LyraPawnComponent_CharacterParts.cpp:332-341`）：

```cpp
		const FGameplayTagContainer MergedTags = GetCombinedTags(FGameplayTag());
		USkeletalMesh* DesiredMesh = BodyMeshes.SelectBestBodyStyle(MergedTags);
```

- `GetCombinedTags`（`:319-330`）内部调 `CollectCombinedTags()`，可按前缀过滤。
- `BroadcastChanged` 把收集到的标签交给 `BodyMeshes.SelectBestBodyStyle(MergedTags)`——**按标签挑身体网格**，然后 `MeshComponent->SetSkeletalMesh(DesiredMesh, ...)` 换模型。

**所以 `StaticGameplayTags` 的实际用途**：给外观部件打标签（比如「这个部件是 XX 体型/有 XX 特征」），角色部件组件收集全部标签后，按标签选对应的身体模型/物理资产。

---

## 六、一句话记住

> `ALyraTaggedActor` = 一个多继承了 `IGameplayTagAssetInterface` 的 `AActor`，多一个 `StaticGameplayTags` 容器；`GetOwnedGameplayTags` 把静态标签吐出去。
> C++ 里没人直接 `#include` 它——它是**给外观部件蓝图当父类**的（`B_Manny` / `B_Quinn` / `B_TinplateUE4`）；
> `LyraPawnComponent_CharacterParts.cpp:143-145` 通过接口把部件的标签收集起来，`:340-341` 拿标签选身体网格。

---

## 依据清单

- `Source\LyraGame\AbilitySystem\LyraTaggedActor.h:13,22,26-28,33-34` —— 类声明 / 接口函数 / `CanEditChange` / `StaticGameplayTags`
- `Source\LyraGame\AbilitySystem\LyraTaggedActor.cpp:13-16,19-28` —— `GetOwnedGameplayTags` / `CanEditChange` 实现
- `Source\LyraGame\Cosmetics\LyraPawnComponent_CharacterParts.cpp:135-151` —— `CollectCombinedTags` 通过接口收集标签（唯一调用方）
- 同文件 `:319-330,332-341` —— `GetCombinedTags` / `BroadcastChanged` 用标签选身体网格
- 资产 `Content\Characters\Cosmetics\B_Manny.uasset` / `B_Quinn.uasset` / `B_TinplateUE4.uasset` —— 以 `LyraTaggedActor` 为父类（.uasset 里可读到 `Default__LyraTaggedActor` / `BlueprintGeneratedClass`）
- 全量扫描：`Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 中 `LyraTaggedActor` / `StaticGameplayTags` 只在上述两个文件出现，无其他 C++ 引用

**相关**：`LyraAbilitySourceInterface哪里用到.md`（另一个接口的用法）、`LyraPawnData在哪里使用.md`
