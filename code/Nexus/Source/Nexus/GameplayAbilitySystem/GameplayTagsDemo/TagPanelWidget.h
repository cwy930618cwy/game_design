#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "TagPanelWidget.generated.h"

// 标签面板：三个方法暴露给蓝图，由蓝图按钮的 OnClicked 调用
UCLASS()
class NEXUS_API UTagPanelWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// 这个面板自己的标签背包
	FGameplayTagContainer OwnedTags;

	// 按钮 1：打印系统里所有标签（蓝图可调用）
	UFUNCTION(BlueprintCallable, Category="Tags")
	void OnPrintAllClicked();

	// 按钮 2：加一个标签（蓝图可调用）
	UFUNCTION(BlueprintCallable, Category="Tags")
	void OnAddTagClicked();

	// 按钮 3：减一个标签（蓝图可调用）
	UFUNCTION(BlueprintCallable, Category="Tags")
	void OnRemoveTagClicked();
};
