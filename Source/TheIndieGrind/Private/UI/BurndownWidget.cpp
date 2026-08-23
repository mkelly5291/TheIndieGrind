#include "UI/BurndownWidget.h"
#include "UI/TaskEntryWidget.h"
#include "Components/ScrollBox.h"

void UBurndownWidget::PopulateTasks(const TArray<FTaskDefinition>& Tasks)
{
	if (!TaskListContainer || !TaskEntryWidgetClass)
	{
		return;
	}

	TaskListContainer->ClearChildren();

	for (const FTaskDefinition& Task : Tasks)
	{
		UTaskEntryWidget* Entry = CreateWidget<UTaskEntryWidget>(this, TaskEntryWidgetClass);
		if (Entry)
		{
			Entry->SetupTask(Task);
			Entry->OnTaskSelected.AddDynamic(this, &UBurndownWidget::HandleTaskEntrySelected);
			TaskListContainer->AddChild(Entry);
		}
	}
}

void UBurndownWidget::HandleTaskEntrySelected(FTaskDefinition SelectedTask)
{
	OnBurndownTaskSelected.Broadcast(SelectedTask);
}