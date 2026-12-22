#include "KeyInputWidget.h"

#include "Components/InputComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "GameplayTagsManager.h"
#include "NexusGameplayTags.h"

void UKeyInputWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 拿到玩家的 InputComponent 来绑定数字键
	APlayerController* PC = GetOwningPlayer();
	if (PC && PC->InputComponent)
	{
		PC->InputComponent->BindKey(EKeys::One, IE_Pressed, this, &UKeyInputWidget::OnPrintAllClicked);
		PC->InputComponent->BindKey(EKeys::Two, IE_Pressed, this, &UKeyInputWidget::OnAddTagClicked);
		PC->InputComponent->BindKey(EKeys::Three, IE_Pressed, this, &UKeyInputWidget::OnRemoveTagClicked);
	}

	// 屏幕自带提示
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 10.f, FColor::Cyan, TEXT("按 1 打印所有标签 / 2 加标签 / 3 减标签"));
	}
}

void UKeyInputWidget::NativeDestruct()
{
	// 面板销毁时解绑，避免悬空回调
	APlayerController* PC = GetOwningPlayer();
	if (PC && PC->InputComponent)
	{
		PC->InputComponent->ClearBindingsForObject(this);
	}

	Super::NativeDestruct();
}

void UKeyInputWidget::OnPrintAllClicked()
{
	FGameplayTagContainer AllTags;
	UGameplayTagsManager::Get().RequestAllGameplayTags(AllTags, true);

	UE_LOG(LogTemp, Warning, TEXT("【按1 · 系统标签总数】%d"), AllTags.Num());
	FString Msg = FString::Printf(TEXT("【按1 · 系统标签总数】%d"), AllTags.Num());
	for (const FGameplayTag& Tag : AllTags)
	{
		UE_LOG(LogTemp, Warning, TEXT("  %s"), *Tag.ToString());
		Msg += TEXT("\n  ") + Tag.ToString();
	}
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 10.f, FColor::Green, Msg);
	}
}

void UKeyInputWidget::OnAddTagClicked()
{
	OwnedTags.AddTag(NexusGameplayTags::State_Alive);
	UE_LOG(LogTemp, Warning, TEXT("【按2 · 加标签】当前背包数量：%d"), OwnedTags.Num());
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 5.f, FColor::Yellow,
			FString::Printf(TEXT("【按2 · 加标签】当前背包数量：%d"), OwnedTags.Num()));
	}
}

void UKeyInputWidget::OnRemoveTagClicked()
{
	OwnedTags.RemoveTag(NexusGameplayTags::State_Alive);
	UE_LOG(LogTemp, Warning, TEXT("【按3 · 减标签】当前背包数量：%d"), OwnedTags.Num());
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 5.f, FColor::Yellow,
			FString::Printf(TEXT("【按3 · 减标签】当前背包数量：%d"), OwnedTags.Num()));
	}
}
