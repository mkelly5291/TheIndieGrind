#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/TaskDefinition.h"
#include "TaskEntryWidget.generated.h"

class UTextBlock;
class UButton;

UCLASS()
class THEINDIEGRIND_API UTaskEntryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTaskSelected, FTaskDefinition, SelectedTask);

	UPROPERTY(BlueprintAssignable, Category = "Task")
	FOnTaskSelected OnTaskSelected;

	void SetupTask(const FTaskDefinition& InTaskDefinition);
	void SetCompleted(bool bCompleted);

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TaskNameText;

	UPROPERTY(meta = (BindWidget))
	UButton* SelectTaskButton;

	UFUNCTION()
	void OnSelectClicked();

private:
	FTaskDefinition TaskDefinition;
};