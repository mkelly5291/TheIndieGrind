#include "Actors/InteractableComputer.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "UI/DevMenuWidget.h"
#include "UI/BurndownWidget.h"
#include "UI/MinigameWidget.h"
#include "UI/ReactionMinigameWidget.h"
#include "UI/TaskProgressWidget.h"
#include "Data/TaskLibrary.h"
#include "Characters/IndieGrindCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

AInteractableComputer::AInteractableComputer()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;

	ProgressWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("ProgressWidgetComponent"));
	ProgressWidgetComponent->SetupAttachment(RootComponent);
	ProgressWidgetComponent->SetWidgetSpace(EWidgetSpace::World);
	ProgressWidgetComponent->SetDrawSize(FVector2D(300.f, 80.f));
	ProgressWidgetComponent->SetTwoSided(true);
	ProgressWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
}

void AInteractableComputer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!ProgressWidgetComponent)
	{
		return;
	}

	APlayerCameraManager* CameraManager = UGameplayStatics::GetPlayerCameraManager(this, 0);
	if (!CameraManager)
	{
		return;
	}

	FVector CameraLocation = CameraManager->GetCameraLocation();
	FVector WidgetLocation = ProgressWidgetComponent->GetComponentLocation();

	FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(WidgetLocation, CameraLocation);
	ProgressWidgetComponent->SetWorldRotation(LookAtRotation);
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
	CompletedTaskCount = 0;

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
	CurrentTaskScore = Score;

	if (ActiveMinigameWidget)
	{
		ActiveMinigameWidget->RemoveFromParent();
		ActiveMinigameWidget = nullptr;
	}

	if (TaskProgressWidgetClass && ProgressWidgetComponent)
	{
		ProgressWidgetComponent->SetWidgetClass(TaskProgressWidgetClass);
		ProgressWidgetComponent->SetVisibility(true);
		ProgressWidgetComponent->InitWidget();

		TaskProgressWidgetInstance = Cast<UTaskProgressWidget>(ProgressWidgetComponent->GetUserWidgetObject());
		if (TaskProgressWidgetInstance)
		{
			TaskProgressWidgetInstance->OnTaskProgressCompleted.AddDynamic(this, &AInteractableComputer::HandleTaskProgressCompleted);
			TaskProgressWidgetInstance->StartProgress(CurrentTask.TaskDisplayName, CurrentTask.BaseTaskTime);
		}
	}

	if (APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		PC->SetShowMouseCursor(false);
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
	}
}

void AInteractableComputer::HandleTaskProgressCompleted()
{
	if (ProgressWidgetComponent)
	{
		ProgressWidgetComponent->SetVisibility(false);
	}

	float PreviousTotal = CurrentProject.QualityScore * CompletedTaskCount;
	CompletedTaskCount++;
	CurrentProject.QualityScore = (PreviousTotal + CurrentTaskScore) / CompletedTaskCount;

	UE_LOG(LogTemp, Warning, TEXT("Task '%s' complete. Project quality now: %.2f"), *CurrentTask.TaskDisplayName.ToString(), CurrentProject.QualityScore);

	if (APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		if (AIndieGrindCharacter* Character = Cast<AIndieGrindCharacter>(PC->GetPawn()))
		{
			Character->SetInteractionEnabled(true);
		}
	}
}