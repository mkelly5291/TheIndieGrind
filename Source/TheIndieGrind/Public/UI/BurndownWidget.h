#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/TaskDefinition.h"
#include "BurndownWidget.generated.h"

class UScrollBox;
class UTaskEntryWidget;
class UButton;

UCLASS()
class THEINDIEGRIND_API UBurndownWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBurndownTaskSelected, FTaskDefinition, SelectedTask);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReleaseGameClicked);

	UPROPERTY(BlueprintAssignable, Category = "Task")
	FOnBurndownTaskSelected OnBurndownTaskSelected;

	UPROPERTY(BlueprintAssignable, Category = "Task")
	FOnReleaseGameClicked OnReleaseGameClicked;

	void PopulateTasks(const TArray<FTaskDefinition>& ToDoTasks, const TArray<FTaskDefinition>& CompletedTasks, bool bAllRequiredComplete);

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UScrollBox* ToDoListContainer;

	UPROPERTY(meta = (BindWidget))
	UScrollBox* CompletedListContainer;

	UPROPERTY(meta = (BindWidget))
	UButton* ReleaseGameButton;

	UPROPERTY(EditDefaultsOnly, Category = "Task")
	TSubclassOf<UTaskEntryWidget> TaskEntryWidgetClass;

	UFUNCTION()
	void HandleTaskEntrySelected(FTaskDefinition SelectedTask);

	UFUNCTION()
	void OnReleaseClicked();
};