#include "LyraCharacter.h"
#include "Components/CapsuleComponent.h"

// 先让父类创建胶囊等组件，再设置这个角色的默认尺寸。
ALyraCharacter::ALyraCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// 两个参数分别是半径、半高，单位为厘米。全高为 180 厘米。
	GetCapsuleComponent()->InitCapsuleSize(40.0f, 90.0f);
}