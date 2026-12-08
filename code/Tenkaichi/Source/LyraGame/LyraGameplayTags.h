// 版权声明：Epic Games 保留所有权利
// 英文版权行按铁律译成中文，但它本身是法律文本，不改动内容含义

// 只编译一次；防止同一编译单元重复 include 导致标签重复声明
#pragma once

// 引入原生游戏标签头文件；4 个宏（UE_DECLARE_GAMEPLAY_TAG_EXTERN 等）和 FNativeGameplayTag 都在这里
#include "NativeGameplayTags.h"

// 全部标签塞进这个命名空间，避免污染全局，也方便用「命名空间::标签名」一眼看出是标签
namespace LyraGameplayTags
{
	// 按字符串查标签；bMatchPartialString 为 true 时允许「部分匹配」兜底
	// 实现放在 .cpp（第 12 轮）
	LYRAGAME_API	FGameplayTag FindTagByString(const FString& TagString, bool bMatchPartialString = false);

	// 下面这一整组是「技能激活失败」的原因标签，GAS 用它们告诉调用方「为什么没放出来」

	// 技能没放出来，因为拥有者已经死了
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_IsDead);
	// 技能没放出来，因为还在冷却中
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_Cooldown);
	// 技能没放出来，因为花费（蓝量/耐力）检查没过
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_Cost);
	// 技能没放出来，因为有 BlockTags 挡住了
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_TagsBlocked);
	// 技能没放出来，因为缺少必需的 Tags
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_TagsMissing);
	// 技能没放出来，因为网络检查没过
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_Networking);
	// 技能没放出来，因为它的激活组（ActivationGroup）冲突
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ActivateFail_ActivationGroup);

	// 行为标签：带这个标签的技能，角色死亡时**不会**被取消
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Behavior_SurvivesDeath);

	// 下面这一组是增强输入（Enhanced Input）的输入 ID，InputAction 用它区分是哪个操作

	// 移动输入
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);
	// 视角输入（鼠标）
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look_Mouse);
	// 视角输入（手柄摇杆）
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look_Stick);
	// 蹲下输入
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Crouch);
	// 自动奔跑输入
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_AutoRun);

	// 下面这一组是「初始化状态」的 4 个阶段，按 1→2→3→4 顺序推进
	// 组件初始化系统（S07 的 LyraGameplayTagStack / S08 的 Experience）靠它判定走到哪一步

	// 第 1 阶段：Actor / 组件刚生成，可以开始扩展
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_Spawned);
	// 第 2 阶段：必需的数据已经加载/同步完毕，可以初始化
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataAvailable);
	// 第 3 阶段：数据已经初始化好，但还不能完整跑玩法
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataInitialized);
	// 第 4 阶段：完全就绪，可以正式进入 gameplay
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_GameplayReady);

	// 下面这一组是 GAS 的玩法事件（GameplayEvent）

	// 死亡事件；只在服务端触发
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayEvent_Death);
	// 重置事件；玩家重置执行后触发一次
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayEvent_Reset);
	// 请求重置事件；请求把玩家 Pawn 立刻换成新的、并放到合法出生点
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayEvent_RequestReset);

	// 下面这两个是 SetByCaller 通道，GameplayEffect 用它携带数值

	// 伤害数值通道
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Damage);
	// 治疗数值通道
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Heal);

	// 下面这两个是作弊开关标签

	// 无敌模式已在该拥有者身上激活
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cheat_GodMode);
	// 无限血量已在该拥有者身上激活
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cheat_UnlimitedHealth);

	// 下面这一组是角色状态标签

	// 目标正在蹲下
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Crouching);
	// 目标正在自动奔跑
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_AutoRunning);
	// 目标处于死亡状态（父标签，包含下面两个子状态）
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Death);
	// 目标进入死亡流程中（倒下 / 播死亡动画）
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Death_Dying);
	// 目标死亡流程已结束（可以重生）
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Death_Dead);

	// 下面这两个 TMap 把「移动模式枚举」映射成「移动模式标签」
	// 定义在 .cpp（第 12 轮），这里只声明；Key 用 uint8 是因为 TMap 要求可哈希，直接拿 UENUM 当 Key 会牵扯 UHT
	LYRAGAME_API	extern const TMap<uint8, FGameplayTag> MovementModeTagMap;
	// 自定义移动模式映射；Lyra 留空，给扩展者自己填
	LYRAGAME_API	extern const TMap<uint8, FGameplayTag> CustomMovementModeTagMap;

	// 下面这一组是移动模式标签，和上面 TMap 一一对应

	// 走路（默认角色的移动标签）
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Movement_Mode_Walking);
	// 导航网格走路
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Movement_Mode_NavWalking);
	// 下落
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Movement_Mode_Falling);
	// 游泳
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Movement_Mode_Swimming);
	// 飞行
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Movement_Mode_Flying);

	// 自定义移动模式；这个标签本身是「无效占位」，真正的自定义标签要自己加到 CustomMovementModeTagMap
	LYRAGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Movement_Mode_Custom);
};