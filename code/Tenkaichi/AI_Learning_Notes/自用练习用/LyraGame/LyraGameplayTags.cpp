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