#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "KeyInputWidget.generated.h"

// 数字键监听面板：按 1/2/3 分别打印所有标签、加标签、减标签
UCLASS()
class NEXUS_API UKeyInputWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// 创建时绑定按键，销毁时解绑
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	// 这个面板自己的标签背包
	FGameplayTagContainer OwnedTags;

	// 按 1：打印系统里所有标签
	UFUNCTION()
	void OnPrintAllClicked();

	// 按 2：加一个标签
	UFUNCTION()
	void OnAddTagClicked();

	// 按 3：减一个标签
	UFUNCTION()
	void OnRemoveTagClicked();
};
