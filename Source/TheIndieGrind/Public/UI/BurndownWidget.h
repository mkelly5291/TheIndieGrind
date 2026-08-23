#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/TaskDefinition.h"
#include "BurndownWidget.generated.h"

class UScrollBox;
class UTaskEntryWidget;

UCLASS()
class THEINDIEGRIND_API UBurndownWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBurndownTaskSelected, FTaskDefinition, SelectedTask);

	UPROPERTY(BlueprintAssignable, Category = "Task")
	FOnBurndownTaskSelected OnBurndownTaskSelected;

	void PopulateTasks(const TArray<FTaskDefinition>& Tasks);

protected:
	UPROPERTY(meta = (BindWidget))
	UScrollBox* TaskListContainer;

	UPROPERTY(EditDefaultsOnly, Category = "Task")
	TSubclassOf<UTaskEntryWidget> TaskEntryWidgetClass;

	UFUNCTION()
	void HandleTaskEntrySelected(FTaskDefinition SelectedTask);
};