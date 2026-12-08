# 12 — `LyraGameplayTags.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp`（**99 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraGameplayTags.cpp`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 注释都不要抄**。
> ⚠️ `UE_DEFINE_GAMEPLAY_TAG_COMMENT` 第 3 个参数是**英文说明文本，属于字符串字面量，不许翻译**（它会在编辑器标签列表里显示）。

---

## 完整代码

```cpp
// 版权声明：Epic Games 保留所有权利
// 英文版权行按铁律译成中文，法律文本本身不改含义

// 引入自己的头文件；35 个 extern 标签声明和 2 个 extern TMap 声明都在里面
#include "LyraGameplayTags.h"

// 引入引擎类型头文件；EMovementMode 枚举和 MOVE_Walking 等枚举值在这里（下面映射表要用）
#include "Engine/EngineTypes.h"
// 引入标签管理器头文件；FindTagByString 里的 UGameplayTagsManager 从这来
#include "GameplayTagsManager.h"
// 引入日志频道头文件；部分匹配成功时要打 LogLyra 日志
#include "LyraLogChannels.h"

// 命名空间必须和头文件里的完全一致，否则 extern 声明和定义对不上
namespace LyraGameplayTags
{
	// 下面是 35 个标签定义；第 1 个参数 = C++ 变量名，第 2 个 = 标签路径字符串，第 3 个 = 英文说明（不翻译）
	// 每一条都会在模块加载时向 UGameplayTagsManager 注册，模块卸载时自动注销

	// Ability.ActivateFail.IsDead 技能没放出来，因为拥有者已经死了
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_IsDead, "Ability.ActivateFail.IsDead", "Ability failed to activate because its owner is dead.");
	// Ability.ActivateFail.Cooldown 技能没放出来，因为还在冷却中
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_Cooldown, "Ability.ActivateFail.Cooldown", "Ability failed to activate because it is on cool down.");
	// Ability.ActivateFail.Cost 技能没放出来，因为花费检查没过
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_Cost, "Ability.ActivateFail.Cost", "Ability failed to activate because it did not pass the cost checks.");
	// Ability.ActivateFail.TagsBlocked 技能没放出来，因为有 BlockTags 挡住了
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_TagsBlocked, "Ability.ActivateFail.TagsBlocked", "Ability failed to activate because tags are blocking it.");
	// Ability.ActivateFail.TagsMissing 技能没放出来，因为缺少必需的 Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_TagsMissing, "Ability.ActivateFail.TagsMissing", "Ability failed to activate because tags are missing.");
	// Ability.ActivateFail.Networking 技能没放出来，因为网络检查没过
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_Networking, "Ability.ActivateFail.Networking", "Ability failed to activate because it did not pass the network checks.");
	// Ability.ActivateFail.ActivationGroup 技能没放出来，因为激活组冲突
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_ActivationGroup, "Ability.ActivateFail.ActivationGroup", "Ability failed to activate because of its activation group.");

	// Ability.Behavior.SurvivesDeath 带这个标签的技能，角色死亡时不会被取消
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Behavior_SurvivesDeath, "Ability.Behavior.SurvivesDeath", "An ability with this type tag should not be canceled due to death.");

	// InputTag.Move 移动输入
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Move, "InputTag.Move", "Move input.");
	// InputTag.Look.Mouse 视角输入（鼠标）
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look_Mouse, "InputTag.Look.Mouse", "Look (mouse) input.");
	// InputTag.Look.Stick 视角输入（手柄摇杆）
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look_Stick, "InputTag.Look.Stick", "Look (stick) input.");
	// InputTag.Crouch 蹲下输入
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Crouch, "InputTag.Crouch", "Crouch input.");
	// InputTag.AutoRun 自动奔跑输入
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_AutoRun, "InputTag.AutoRun", "Auto-run input.");

	// InitState.Spawned 第 1 阶段：Actor/组件刚生成，可以开始扩展
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_Spawned, "InitState.Spawned", "1: Actor/component has initially spawned and can be extended");
	// InitState.DataAvailable 第 2 阶段：必需数据已加载/同步完成，可以初始化
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataAvailable, "InitState.DataAvailable", "2: All required data has been loaded/replicated and is ready for initialization");
	// InitState.DataInitialized 第 3 阶段：数据已初始化，但还不能完整跑玩法
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataInitialized, "InitState.DataInitialized", "3: The available data has been initialized for this actor/component, but it is not ready for full gameplay");
	// InitState.GameplayReady 第 4 阶段：完全就绪，可以正式进入 gameplay
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_GameplayReady, "InitState.GameplayReady", "4: The actor/component is fully ready for active gameplay");

	// GameplayEvent.Death 死亡事件；只在服务端触发
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayEvent_Death, "GameplayEvent.Death", "Event that fires on death. This event only fires on the server.");
	// GameplayEvent.Reset 重置事件；玩家重置执行后触发一次
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayEvent_Reset, "GameplayEvent.Reset", "Event that fires once a player reset is executed.");
	// GameplayEvent.RequestReset 请求重置事件；请求把 Pawn 立刻换成新的并放到合法出生点
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayEvent_RequestReset, "GameplayEvent.RequestReset", "Event to request a player's pawn to be instantly replaced with a new one at a valid spawn location.");

	// SetByCaller.Damage 伤害数值通道，伤害类 GE 用它携带数值
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_Damage, "SetByCaller.Damage", "SetByCaller tag used by damage gameplay effects.");
	// SetByCaller.Heal 治疗数值通道，治疗类 GE 用它携带数值
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_Heal, "SetByCaller.Heal", "SetByCaller tag used by healing gameplay effects.");

	// Cheat.GodMode 无敌模式已在拥有者身上激活
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cheat_GodMode, "Cheat.GodMode", "GodMode cheat is active on the owner.");
	// Cheat.UnlimitedHealth 无限血量已在拥有者身上激活
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cheat_UnlimitedHealth, "Cheat.UnlimitedHealth", "UnlimitedHealth cheat is active on the owner.");

	// Status.Crouching 目标正在蹲下
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Crouching, "Status.Crouching", "Target is crouching.");
	// Status.AutoRunning 目标正在自动奔跑
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_AutoRunning, "Status.AutoRunning", "Target is auto-running.");
	// Status.Death 目标处于死亡状态（父标签）
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Death, "Status.Death", "Target has the death status.");
	// Status.Death.Dying 目标进入死亡流程中
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Death_Dying, "Status.Death.Dying", "Target has begun the death process.");
	// Status.Death.Dead 目标死亡流程已结束
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Death_Dead, "Status.Death.Dead", "Target has finished the death process.");

	// 下面这 6 个移动模式标签会被映射到下面的 MovementModeTagMap 里

	// Movement.Mode.Walking 走路（默认角色移动标签）
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Movement_Mode_Walking, "Movement.Mode.Walking", "Default Character movement tag");
	// Movement.Mode.NavWalking 导航网格走路
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Movement_Mode_NavWalking, "Movement.Mode.NavWalking", "Default Character movement tag");
	// Movement.Mode.Falling 下落
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Movement_Mode_Falling, "Movement.Mode.Falling", "Default Character movement tag");
	// Movement.Mode.Swimming 游泳
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Movement_Mode_Swimming, "Movement.Mode.Swimming", "Default Character movement tag");
	// Movement.Mode.Flying 飞行
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Movement_Mode_Flying, "Movement.Mode.Flying", "Default Character movement tag");

	// 扩展 Lyra 时可以自己加移动模式，但必须同步更新 CustomMovementModeTagMap
	// Movement.Mode.Custom 自定义移动模式占位标签；这个标签本身无效，真正的自定义标签要自己填进 CustomMovementModeTagMap
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Movement_Mode_Custom, "Movement.Mode.Custom", "This is invalid and should be replaced with custom tags.  See LyraGameplayTags::CustomMovementModeTagMap.");

	// 引擎内置移动模式 → 标签 的映射表
	// Key 是 EMovementMode 的底层 uint8 值，Value 是上一行组里的标签变量
	const TMap<uint8, FGameplayTag> MovementModeTagMap =
	{
		// 走路
		{ MOVE_Walking, Movement_Mode_Walking },
		// 导航网格走路
		{ MOVE_NavWalking, Movement_Mode_NavWalking },
		// 下落
		{ MOVE_Falling, Movement_Mode_Falling },
		// 游泳
		{ MOVE_Swimming, Movement_Mode_Swimming },
		// 飞行
		{ MOVE_Flying, Movement_Mode_Flying },
		// 自定义移动模式（占位）
		{ MOVE_Custom, Movement_Mode_Custom }
	};

	// 自定义移动模式 → 标签 的映射表
	const TMap<uint8, FGameplayTag> CustomMovementModeTagMap =
	{
		// 把自己的自定义移动模式填在这里
	};

	// 按字符串查标签；bMatchPartialString 为 true 时允许「部分匹配」兜底
	FGameplayTag FindTagByString(const FString& TagString, bool bMatchPartialString)
	{
		// 取全局标签管理器单例
		const UGameplayTagsManager& Manager = UGameplayTagsManager::Get();
		// 先按精确名字查；第二个参数 false 表示「找不到不要报错，直接返回空标签」
		FGameplayTag Tag = Manager.RequestGameplayTag(FName(*TagString), false);

		// 精确没查到，且调用方允许部分匹配，才进兜底分支
		if (!Tag.IsValid() && bMatchPartialString)
		{
			// 用来装全部已注册标签
			FGameplayTagContainer AllTags;
			// 第二个参数 true 表示连「只存在于 ini、还没加载的标签」也一并取出来
			Manager.RequestAllGameplayTags(AllTags, true);

			// 遍历所有标签，找第一个「名字里包含输入字符串」的
			for (const FGameplayTag& TestTag : AllTags)
			{
				// Contains 是子串匹配，不是前缀匹配
				if (TestTag.ToString().Contains(TagString))
				{
					// 打一条 Display 级日志，告诉调用方「我做的是模糊匹配」
					UE_LOG(LogLyra, Display, TEXT("Could not find exact match for tag [%s] but found partial match on tag [%s]."), *TagString, *TestTag.ToString());
					// 用模糊匹配到的标签作为结果
					Tag = TestTag;
					// 只取第一个，立刻跳出循环
					break;
				}
			}
		}

		// 返回结果；可能是有效标签，也可能是空标签
		return Tag;
	}
}
```

---

## 本段新元素（只列首次出现）

- `UE_DEFINE_GAMEPLAY_TAG_COMMENT` —— 定义并注册一个原生标签，参数 `(变量名, 标签路径, 英文说明)`
- `UE_PLUGIN_NAME` / `UE_MODULE_NAME` —— 宏内部用的编译期宏，标识「哪个插件 / 哪个模块注册的」
- `ENativeGameplayTagToken::PRIVATE_USE_MACRO_INSTEAD` —— 防误用的「钥匙」参数，只有宏能传
- `EMovementMode` / `MOVE_Walking` 等 —— 引擎移动模式枚举，来自 `Engine/EngineTypes.h`
- `UGameplayTagsManager::Get()` —— 全局标签管理器单例
- `RequestGameplayTag(FName, bool)` —— 精确查标签；第二个参数控制「查不到是否报错」
- `RequestAllGameplayTags(FGameplayTagContainer&, bool)` —— 取全部已注册标签
- `FGameplayTagContainer` —— 标签容器，本轮只用来装遍历结果
- `FGameplayTag::IsValid()` —— 判断标签是否有效（空标签返回 false）
- `FGameplayTag::ToString()` —— 标签转字符串
- `FString::Contains()` —— 子串匹配
- `LogLyra` —— 第 09 轮定义的日志频道，本轮首次实际使用

---

## 敲完自查

| 检查项 | 通过标准 |
|---|---|
| 文件路径 | `Source\LyraGame\LyraGameplayTags.cpp` |
| include 顺序 | `LyraGameplayTags.h` → 空行 → `Engine/EngineTypes.h` / `GameplayTagsManager.h` / `LyraLogChannels.h` 三个连续 |
| 命名空间 | `namespace LyraGameplayTags { ... }`，末尾**不带分号**（`.cpp` 里是定义，不是声明） |
| 标签定义数 | **35 个** `UE_DEFINE_GAMEPLAY_TAG_COMMENT` |
| 标签路径字符串 | 点号分层，且与第 11 轮 `.h` 里的变量名一一对应（如 `Status_Death` ↔ `"Status.Death"`） |
| 第 3 个参数 | **英文原样**，一个字都不能译 |
| `MovementModeTagMap` | 6 条映射，顺序：Walking / NavWalking / Falling / Swimming / Flying / Custom |
| `CustomMovementModeTagMap` | **空表**，只有一条注释 `// Fill these in with your custom modes` |
| `FindTagByString` 签名 | `FGameplayTag FindTagByString(const FString& TagString, bool bMatchPartialString)` —— **没有默认值**（默认值只在 `.h` 声明里写一次） |
| `find` 里两个 `false` / `true` | `RequestGameplayTag(FName(*TagString), false)`、`RequestAllGameplayTags(AllTags, true)` |
| 注释 | 所有 `//` 开头的行**全部删掉** |
| 代码行 | 剔注释后 **74 行**（99 行原文 − 25 行注释/空行） |

> ⚠️ **`.cpp` 里 `namespace` 结尾是 `}`，不带分号**；`.h` 里才写 `};`。
> ⚠️ **`FindTagByString` 的默认参数 `= false` 只能在 `.h` 写一次**，`.cpp` 里再写一次 = 编译报错「重定义默认参数」。
> ⚠️ **`(*TagString)` 的星号不能省** —— `FName` 要用 `*FString` 构造。

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp:1-99`（源全文 99 行）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp:3-7`（4 个 include）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp:11-56`（35 个 `UE_DEFINE_GAMEPLAY_TAG_COMMENT`）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp:59-67`（`MovementModeTagMap` 6 条）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp:70-73`（`CustomMovementModeTagMap` 空表）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp:75-97`（`FindTagByString` 实现）
- `E:\ue5\LyraStarterGame\Source\LyraGame\LyraGameplayTags.cpp:47`（Tab + 空格 的空白行，留空即可）
- `D:\ue5\Epic Games\UE_5.4\Engine\Source\Runtime\GameplayTags\Public\NativeGameplayTags.h:36`（`UE_DEFINE_GAMEPLAY_TAG_COMMENT` 展开，含 `static_assert` 只许 `.cpp` 用）
- `E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\LyraGameplayTags.h:12-59`（第 11 轮写的 35 个声明）