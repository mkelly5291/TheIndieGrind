#include "UI/BurndownWidget.h"
#include "UI/TaskEntryWidget.h"
#include "Components/ScrollBox.h"
#include "Components/Button.h"

void UBurndownWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (ReleaseGameButton)
	{
		ReleaseGameButton->OnClicked.AddDynamic(this, &UBurndownWidget::OnReleaseClicked);
	}
}

void UBurndownWidget::PopulateTasks(const TArray<FTaskDefinition>& ToDoTasks, const TArray<FTaskDefinition>& CompletedTasks, bool bAllRequiredComplete)
{
	if (ToDoListContainer && TaskEntryWidgetClass)
	{
		ToDoListContainer->ClearChildren();

		for (const FTaskDefinition& Task : ToDoTasks)
		{
			UTaskEntryWidget* Entry = CreateWidget<UTaskEntryWidget>(this, TaskEntryWidgetClass);
			if (Entry)
			{
				Entry->SetupTask(Task);
				Entry->SetCompleted(false);
				Entry->OnTaskSelected.AddDynamic(this, &UBurndownWidget::HandleTaskEntrySelected);
				ToDoListContainer->AddChild(Entry);
			}
		}
	}

	if (CompletedListContainer && TaskEntryWidgetClass)
	{
		CompletedListContainer->ClearChildren();

		for (const FTaskDefinition& Task : CompletedTasks)
		{
			UTaskEntryWidget* Entry = CreateWidget<UTaskEntryWidget>(this, TaskEntryWidgetClass);
			if (Entry)
			{
				Entry->SetupTask(Task);
				// Completed entries are display-only — no click handler bound, and disable the button
				Entry->SetCompleted(true);
				CompletedListContainer->AddChild(Entry);
			}
		}
	}

	if (ReleaseGameButton)
	{
		ReleaseGameButton->SetVisibility(bAllRequiredComplete ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UBurndownWidget::HandleTaskEntrySelected(FTaskDefinition SelectedTask)
{
	OnBurndownTaskSelected.Broadcast(SelectedTask);
}

void UBurndownWidget::OnReleaseClicked()
{
	OnReleaseGameClicked.Broadcast();
}