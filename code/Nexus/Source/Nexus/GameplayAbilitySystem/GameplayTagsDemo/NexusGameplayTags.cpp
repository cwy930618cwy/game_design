#include "NexusGameplayTags.h"

// 真正注册标签（模块加载时自动执行，不继承任何类）
namespace NexusGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Alive, "State.Alive", "存活状态");
}
