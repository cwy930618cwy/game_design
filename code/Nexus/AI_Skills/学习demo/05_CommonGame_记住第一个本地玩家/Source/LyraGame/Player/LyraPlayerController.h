#pragma once

#include "GameFramework/PlayerController.h"
#include "LyraPlayerController.generated.h"

// UE 为每个本地玩家创建一个 ULocalPlayer 对象。
class ULocalPlayer;

// 单机双人分屏教学版。玩家 A 按 J 邀请 B，再按 J 让 B 离开。
UCLASS()
class LYRAGAME_API ALyraPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	// UE 初始化控制器输入时调用，给第一个玩家绑定 J 键。无参数、无返回值。
	virtual void SetupInputComponent() override;

private:
	// 每次按下 J 时调用。根据 B 是否存在，选择加入或离开。无参数、无返回值。
	void ToggleSecondPlayer();

	// 只记住本例创建的 B，第二次按 J 时用它找到要移除的人。
	TWeakObjectPtr<ULocalPlayer> SecondPlayer;
};
