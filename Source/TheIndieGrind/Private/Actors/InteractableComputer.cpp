#include "Actors/InteractableComputer.h"
#include "Components/StaticMeshComponent.h"
#include "UI/DevMenuWidget.h"
#include "Characters/IndieGrindCharacter.h"
#include "Data/TaskLibrary.h"
#include "UI/BurndownWidget.h"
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
	UE_LOG(LogTemp, Warning, TEXT("Task selected: %s minigame would start here"), *SelectedTask.TaskDisplayName.ToString());
	// Next step: launch the actual minigame for this task
}