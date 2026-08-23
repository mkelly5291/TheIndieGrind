#include "Actors/InteractableComputer.h"
#include "Components/StaticMeshComponent.h"
#include "UI/DevMenuWidget.h"
#include "Characters/IndieGrindCharacter.h"
#include "Data/TaskLibrary.h"
#include "UI/BurndownWidget.h"
#include "UI/MinigameWidget.h"
#include "UI/ReactionMinigameWidget.h"
#include "Kismet/GameplayStatics.h"


AInteractableComputer::AInteractableComputer()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
}

void AInteractableComputer::Interact_Implementation(AActor* Interactor)
{
	if (!DevMenuWidgetClass)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController());
	if (!PC)
	{
		return;
	}

	DevMenuWidgetInstance = CreateWidget<UDevMenuWidget>(PC, DevMenuWidgetClass);
	if (DevMenuWidgetInstance)
	{
		DevMenuWidgetInstance->AddToViewport();
		DevMenuWidgetInstance->OnDevelopmentStarted.AddDynamic(this, &AInteractableComputer::HandleDevelopmentStarted);

		PC->SetShowMouseCursor(true);
		FInputModeUIOnly InputMode;
		PC->SetInputMode(InputMode);

		if (AIndieGrindCharacter* Character = Cast<AIndieGrindCharacter>(Interactor))
		{
			Character->SetInteractionEnabled(false);
		}
	}
}

FText AInteractableComputer::GetInteractionPrompt_Implementation() const
{
	return FText::FromString(TEXT("Press E to use computer"));
}

void AInteractableComputer::HandleDevelopmentStarted(FGameProject StartedProject)
{
	CurrentProject = StartedProject;

	if (BurndownWidgetClass && TaskDataTable)
	{
		BurndownWidgetInstance = CreateWidget<UBurndownWidget>(GetWorld(), BurndownWidgetClass);
		if (BurndownWidgetInstance)
		{
			TArray<FTaskDefinition> Tasks = UTaskLibrary::GetTasksForGenre(TaskDataTable, StartedProject.Genre);
			BurndownWidgetInstance->PopulateTasks(Tasks);
			BurndownWidgetInstance->OnBurndownTaskSelected.AddDynamic(this, &AInteractableComputer::HandleTaskSelected);
			BurndownWidgetInstance->AddToViewport();
		}
	}
}

void AInteractableComputer::HandleTaskSelected(FTaskDefinition SelectedTask)
{
	CurrentTask = SelectedTask;

	// Close the burndown while the minigame is active
	if (BurndownWidgetInstance)
	{
		BurndownWidgetInstance->RemoveFromParent();
	}

	switch (SelectedTask.MinigameType)
	{
	case EMinigameType::Reaction:
		if (ReactionMinigameWidgetClass)
		{
			UReactionMinigameWidget* ReactionWidget = CreateWidget<UReactionMinigameWidget>(GetWorld(), ReactionMinigameWidgetClass);
			if (ReactionWidget)
			{
				ActiveMinigameWidget = ReactionWidget;
				ActiveMinigameWidget->OnMinigameCompleted.AddDynamic(this, &AInteractableComputer::HandleMinigameCompleted);
				ActiveMinigameWidget->AddToViewport();
				ActiveMinigameWidget->SetKeyboardFocus();
				ReactionWidget->StartMinigame();
			}
		}
		break;

	default:
		UE_LOG(LogTemp, Warning, TEXT("No minigame implemented yet for this type"));
		break;
	}
}

void AInteractableComputer::HandleMinigameCompleted(float Score)
{
	UE_LOG(LogTemp, Warning, TEXT("Minigame completed for task '%s' with score %.2f"), *CurrentTask.TaskDisplayName.ToString(), Score);

	if (ActiveMinigameWidget)
	{
		ActiveMinigameWidget->RemoveFromParent();
		ActiveMinigameWidget = nullptr;
	}

	// Next step: start the progress timer phase using this score
}