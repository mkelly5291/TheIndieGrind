#include "UI/TaskProgressWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UTaskProgressWidget::StartProgress(const FText& TaskName, float Duration)
{
	TotalDuration = FMath::Max(Duration, 0.1f);
	ElapsedTime = 0.f;
	bInProgress = true;

	if (TaskNameText)
	{
		TaskNameText->SetText(TaskName);
	}

	if (ProgressBarWidget)
	{
		ProgressBarWidget->SetPercent(0.f);
	}
}

void UTaskProgressWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!bInProgress)
	{
		return;
	}

	ElapsedTime += InDeltaTime;
	float Percent = FMath::Clamp(ElapsedTime / TotalDuration, 0.f, 1.f);

	if (ProgressBarWidget)
	{
		ProgressBarWidget->SetPercent(Percent);
	}

	if (ElapsedTime >= TotalDuration)
	{
		bInProgress = false;
		OnTaskProgressCompleted.Broadcast();
	}
}