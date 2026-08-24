#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TaskProgressWidget.generated.h"

class UProgressBar;
class UTextBlock;

UCLASS()
class THEINDIEGRIND_API UTaskProgressWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTaskProgressCompleted);

	UPROPERTY(BlueprintAssignable, Category = "Task")
	FOnTaskProgressCompleted OnTaskProgressCompleted;

	void StartProgress(const FText& TaskName, float Duration);

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* ProgressBarWidget;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TaskNameText;

private:
	float TotalDuration = 1.f;
	float ElapsedTime = 0.f;
	bool bInProgress = false;
};