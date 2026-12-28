#include "LyraPlayerController.h"
#include "CommonGameInstance.h"
#include "Components/InputComponent.h"
#include "Engine/LocalPlayer.h"
#include "GenericPlatform/GenericPlatformMisc.h"
#include "InputCoreTypes.h"

// UE 初始化输入。无参数、无返回值。
void ALyraPlayerController::SetupInputComponent()
{
	// 先让 UE 创建 InputComponent。
	Super::SetupInputComponent();

	// 只给第一位玩家绑定按键，B 的控制器无需再绑定。
	if (IsPrimaryPlayer())
	{
		// 每按下 J 一次，调用当前控制器的 ToggleSecondPlayer。
		InputComponent->BindKey(EKeys::J, IE_Pressed, this, &ThisClass::ToggleSecondPlayer);
	}
}

// A 按 J 后从这里开始读。教学版省去了 Lyra 的账号登录步骤，无参数、无返回值。
void ALyraPlayerController::ToggleSecondPlayer()
{
	// 获取 UE 已创建的游戏实例。S01 的 ULyraGameInstance 继承自 UCommonGameInstance。
	UCommonGameInstance* GameInstance = GetGameInstance<UCommonGameInstance>();
	if (!GameInstance)
	{
		return;
	}

	// 第二次按 J，取回上次创建的 B。只移除这个对象，不会误删 A。
	if (ULocalPlayer* ExistingPlayer = SecondPlayer.Get())
	{
		// 直接调用上一课 CommonGameInstance.cpp 里的 RemoveLocalPlayer。
		GameInstance->RemoveLocalPlayer(ExistingPlayer);
		SecondPlayer.Reset();
		return;
	}

	// 第一次按 J，单机双人示例约定 A 用平台用户索引 0，B 用索引 1。
	const FPlatformUserId UserId = FGenericPlatformMisc::GetPlatformUserForUserIndex(1);

	// 输出参数。创建失败时 UE 把原因写在这里。
	FString ErrorString;

	// 请求 UE 创建 B，并立即生成控制器。UE 内部会调用上一课的 AddLocalPlayer。
	// 创建成功返回 B，失败返回空指针。下一次按键用 SecondPlayer 找回 B。
	SecondPlayer = GameInstance->CreateLocalPlayer(UserId, ErrorString, true);
}
