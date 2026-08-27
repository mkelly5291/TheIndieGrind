#include "UI/TaskEntryWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

void UTaskEntryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (SelectTaskButton)
	{
		SelectTaskButton->OnClicked.AddDynamic(this, &UTaskEntryWidget::OnSelectClicked);
	}
}

void UTaskEntryWidget::SetupTask(const FTaskDefinition& InTaskDefinition)
{
	TaskDefinition = InTaskDefinition;

	if (TaskNameText)
	{
		TaskNameText->SetText(TaskDefinition.TaskDisplayName);
	}
}

void UTaskEntryWidget::OnSelectClicked()
{
	OnTaskSelected.Broadcast(TaskDefinition);
}

void UTaskEntryWidget::SetCompleted(bool bCompleted)
{
	if (SelectTaskButton)
	{
		SelectTaskButton->SetVisibility(bCompleted ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	}
}