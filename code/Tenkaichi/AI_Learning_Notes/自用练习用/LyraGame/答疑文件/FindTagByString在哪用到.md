# `FindTagByString` 在哪用到

> 这个函数和前面那一堆标签声明不一样——它不是"标签本身"，是一个**工具函数**：按字符串查标签，还支持模糊匹配兜底。
> 一句话：**它是给作弊命令用的——控制台输入 `"god"` 这种字符串，靠它转成真正的 `FGameplayTag` 再加到角色身上。** 全项目只有 2 处调用，都在 CheatManager。

---

## 一、它是谁（声明 + 定义）

还原工程 `LyraGameplayTags.h:13-15`（声明）：

```cpp
// 按字符串查标签；bMatchPartialString 为 true 时允许「部分匹配」兜底
// 实现放在 .cpp（第 12 轮）
LYRAGAME_API	FGameplayTag FindTagByString(const FString& TagString, bool bMatchPartialString = false);
```

还原工程 `LyraGameplayTags.cpp:128-161`（实现）：

```cpp
FGameplayTag FindTagByString(const FString& TagString, bool bMatchPartialString)
{
    const UGameplayTagsManager& Manager = UGameplayTagsManager::Get();
    FGameplayTag Tag = Manager.RequestGameplayTag(FName(*TagString), false);   // ① 精确查

    if (!Tag.IsValid() && bMatchPartialString)                                 // ② 精确没中且允许模糊
    {
        FGameplayTagContainer AllTags;
        Manager.RequestAllGameplayTags(AllTags, true);                         // 取全部已注册标签

        for (const FGameplayTag& TestTag : AllTags)
        {
            if (TestTag.ToString().Contains(TagString))                        // 子串包含
            {
                UE_LOG(LogLyra, Display, TEXT("Could not find exact match ... partial match ..."));
                Tag = TestTag;                                                  // 用第一个模糊命中的
                break;
            }
        }
    }

    return Tag;   // ③ 可能有效，也可能空
}
```

两步查找：

1. **精确查**：`RequestGameplayTag(FName(*TagString), false)`——第二个参数 `false` = 找不到不报错。
2. **模糊兜底**：仅当精确没中且 `bMatchPartialString == true` 时，遍历所有标签找第一个 `Contains(TagString)` 的子串匹配，并打日志提示"这是模糊匹配"。

---

## 二、哪里用（权威源 5.6 共 2 处，都在 CheatManager）

### ① `AddTagToSelf`（`LyraCheatManager.cpp:241-255`）

```cpp
void ULyraCheatManager::AddTagToSelf(FString TagName)
{
    FGameplayTag Tag = LyraGameplayTags::FindTagByString(TagName, true);   // ← 注意传了 true
    if (Tag.IsValid())
    {
        if (ULyraAbilitySystemComponent* LyraASC = GetPlayerAbilitySystemComponent())
        {
            LyraASC->AddDynamicTagGameplayEffect(Tag);   // 给角色挂上这个标签
        }
    }
    else
    {
        UE_LOG(LogLyraCheat, Display, TEXT("AddTagToSelf: Could not find any tag matching [%s]."), *TagName);
    }
}
```

**逐行拆解**：

| 行 | 代码 | 解释 |
|---|---|---|
| `:60` | `FindTagByString(TagName, true)` | 把玩家输入的字符串转成标签。第二个参数 `true` = 允许模糊匹配（作弊命令要容错） |
| `:61` | `if (Tag.IsValid())` | 转换成功才往下走；字符串没匹配到任何标签时 `Tag` 是空的 |
| `:63` | `GetPlayerAbilitySystemComponent()` | 拿到玩家的 ASC（技能系统组件），标签要挂在它上面 |
| `:65` | `AddDynamicTagGameplayEffect(Tag)` | 真正干活：用一个动态 GE 把这个标签挂到角色身上，标签会一直存在直到被移除 |
| `:70` | `UE_LOG(...)` | 找不到标签时打日志告诉玩家"你输入的字符串没匹配到标签" |

**一句话**：输入字符串 → 转标签 → 挂到 ASC 上；`true` 是关键，让玩家打 `Death` 也能匹配到 `Status.Death`。

### ② `RemoveTagFromSelf`（`LyraCheatManager.cpp:257-271`）

```cpp
void ULyraCheatManager::RemoveTagFromSelf(FString TagName)
{
    FGameplayTag Tag = LyraGameplayTags::FindTagByString(TagName, true);
    if (Tag.IsValid())
    {
        if (ULyraAbilitySystemComponent* LyraASC = GetPlayerAbilitySystemComponent())
        {
            LyraASC->RemoveDynamicTagGameplayEffect(Tag);   // 移除这个标签
        }
    }
    else
    {
        UE_LOG(LogLyraCheat, Display, TEXT("RemoveTagFromSelf: Could not find any tag matching [%s]."), *TagName);
    }
}
```

**逐行拆解**：这一段和 `AddTagToSelf` 几乎一模一样，只有两处不同：

| 行 | 代码 | 解释 |
|---|---|---|
| `:92` | `FindTagByString(TagName, true)` | 同样传 `true` 允许模糊匹配 |
| `:97` | `RemoveDynamicTagGameplayEffect(Tag)` | **唯一的核心区别**：这里是"移除"标签，上面是"挂载"。把一个动态 GE 从这个 ASC 上卸掉，标签随之消失 |
| `:102` | `UE_LOG(...)` | 找不到标签时打日志 |

剩下的 `if (Tag.IsValid())`、`GetPlayerAbilitySystemComponent()` 判断和上面完全一样——**先确认标签有效、再拿到 ASC**，这是两处共用的固定套路。

**一句话**：输入字符串 → 转标签 → 从 ASC 上卸掉这个标签；和 `AddTagToSelf` 是"挂/卸"一对。

两处都是**作弊命令**：控制台输入字符串 → 转标签 → `AddDynamicTagGameplayEffect` / `RemoveDynamicTagGameplayEffect` 挂/卸动态标签 GE。

---

## 三、为什么需要它（作弊命令的痛点）

作弊命令从控制台收的是**字符串**（玩家手打），但 GAS 里操作标签要的是 `FGameplayTag` 对象。中间需要一次转换。而且玩家手打很容易打不全：

- 打 `Status.Death` → 精确命中，直接返回
- 打 `Death`（不完整）→ 精确查失败 → **模糊兜底**遍历所有标签，找到 `Status.Death`，打日志提示

所以这两处调用都传了 `bMatchPartialString = true`——**作弊命令要容错**，玩家打个大概就行。

而函数默认值是 `false`——普通代码里查标签要精确，避免误匹配。这是刻意的设计：**默认严格，作弊场景才放宽**。

---

## 四、完整的作弊链路

```
控制台输入 "AddTagToSelf Status.Death"
  → ULyraCheatManager::AddTagToSelf("Status.Death")
  → FindTagByString("Status.Death", true)
      → RequestGameplayTag 精确查 → 命中 FGameplayTag("Status.Death")
  → ASC.AddDynamicTagGameplayEffect(Tag)
  → 角色身上挂上 Status.Death 标签（通过动态 GE）
```

如果打的是 `AddTagToSelf Death`（不完整）：

```
  → FindTagByString("Death", true)
      → 精确查失败
      → RequestAllGameplayTags 取全部
      → 遍历，Contains("Death") 命中第一个（如 "Status.Death"）
      → 打 Display 日志提示模糊匹配
  → 后面同上
```

---

## 五、和那些 `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 标签的区别

| | `FindTagByString` | `Ability_ActivateFail_*` 等标签变量 |
|---|---|---|
| 是什么 | 工具函数（查标签） | 标签对象本身 |
| 输入 | 运行时字符串 | 无（编译期就定好的变量） |
| 用途 | 作弊命令、字符串转标签 | 代码里直接引用 `LyraGameplayTags::XXX` |
| 谁用 | 只有 CheatManager 两处 | 遍布游戏逻辑 |

**为什么作弊不直接用标签变量**：作弊命令的输入是玩家临时打的字符串，编译期不可能知道，只能运行时查。

---

## 六、一句话记住

> `FindTagByString` = **字符串转标签的转换器，带模糊兜底**。
> 精确查用 `RequestGameplayTag`；查不到且传了 `true` 就遍历所有标签找子串包含。
> **全项目只有 `LyraCheatManager` 的 `AddTagToSelf` / `RemoveTagFromSelf` 两处用**——因为只有作弊命令的输入是玩家手打的字符串，需要容错。

---

## 依据清单

- 还原工程 `LyraGameplayTags.h:13-15` —— 声明
- 还原工程 `LyraGameplayTags.cpp:128-161` —— 实现（精确查 + 模糊兜底 + 日志）
- 权威源 5.6 `Player\LyraCheatManager.cpp:241-255` —— `AddTagToSelf` 调用
- 权威源 5.6 `Player\LyraCheatManager.cpp:257-271` —— `RemoveTagFromSelf` 调用
- 权威源 5.6 `LyraGameplayTags.cpp:75-90` —— 引擎版实现（同款逻辑）

**相关**：`LyraGameplayTags三个tag举例.md`（标签变量的三大类用法）、`怎么查谁配置了属性.md`（怎么找标签在哪配）、`LyraLogChannels在哪用到.md`（`UE_LOG(LogLyra, ...)` 频道）
