#include "TagPanelWidget.h"

#include "GameplayTagsManager.h"
#include "NexusGameplayTags.h"

void UTagPanelWidget::OnPrintAllClicked()
{
	// 读取系统里所有已注册的标签
	FGameplayTagContainer AllTags;
	UGameplayTagsManager::Get().RequestAllGameplayTags(AllTags, true);

	UE_LOG(LogTemp, Warning, TEXT("【系统标签总数】%d"), AllTags.Num());
	for (const FGameplayTag& Tag : AllTags)
	{
		UE_LOG(LogTemp, Warning, TEXT("  %s"), *Tag.ToString());
	}
}

void UTagPanelWidget::OnAddTagClicked()
{
	OwnedTags.AddTag(NexusGameplayTags::State_Alive);
	UE_LOG(LogTemp, Warning, TEXT("【加标签】当前背包数量：%d"), OwnedTags.Num());
}

void UTagPanelWidget::OnRemoveTagClicked()
{
	OwnedTags.RemoveTag(NexusGameplayTags::State_Alive);
	UE_LOG(LogTemp, Warning, TEXT("【减标签】当前背包数量：%d"), OwnedTags.Num());
}
