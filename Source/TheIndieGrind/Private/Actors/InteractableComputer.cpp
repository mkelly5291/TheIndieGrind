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
#include "Core/IndieGrindGameInstance.h"
#include "UI/ShipResultsWidget.h"
#include "UI/DesktopWidget.h"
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

	ScreenWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("ScreenWidgetComponent"));
	ScreenWidgetComponent->SetupAttachment(RootComponent);
	ScreenWidgetComponent->SetWidgetSpace(EWidgetSpace::World);
	ScreenWidgetComponent->SetDrawSize(FVector2D(1024.f, 768.f));
	ScreenWidgetComponent->SetTwoSided(false); 
	ScreenWidgetComponent->SetVisibility(false);

	ScreenViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ScreenViewCamera"));
	ScreenViewCamera->SetupAttachment(RootComponent);
	ScreenViewCamera->SetRelativeLocation(FVector(-40.f, 0.f, 30.f));
	ScreenViewCamera->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));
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
	APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController());
	if (!PC)
	{
		return;
	}

	if (bProjectActive)
	{
		OpenBurndownForCurrentProject(Interactor);
		return;
	}

	ShowDesktop(Interactor);
}

FText AInteractableComputer::GetInteractionPrompt_Implementation() const
{
	return FText::FromString(TEXT("Press E to use computer"));
}

void AInteractableComputer::HandleDevelopmentStarted(FGameProject StartedProject)
{
	CurrentProject = StartedProject;
	CompletedTaskCount = 0;
	bProjectActive = true;
	CompletedTaskCategories.Empty();

	OpenBurndownForCurrentProject();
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

	ExitMenuInputMode();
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

	CompletedTaskCategories.Add(CurrentTask.TaskCategory);

	UE_LOG(LogTemp, Warning, TEXT("Task '%s' complete. Project quality now: %.2f"), *CurrentTask.TaskDisplayName.ToString(), CurrentProject.QualityScore);

	if (APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		if (AIndieGrindCharacter* Character = Cast<AIndieGrindCharacter>(PC->GetPawn()))
		{
			Character->SetInteractionEnabled(true);
		}
	}
}

void AInteractableComputer::OpenBurndownForCurrentProject(AActor* Interactor)
{
	if (!TaskDataTable)
	{
		return;
	}

	TArray<FTaskDefinition> AllTasks = UTaskLibrary::GetTasksForGenre(TaskDataTable, CurrentProject.Genre);

	TArray<FTaskDefinition> ToDoTasks;
	TArray<FTaskDefinition> CompletedTasks;

	for (const FTaskDefinition& Task : AllTasks)
	{
		if (CompletedTaskCategories.Contains(Task.TaskCategory))
		{
			CompletedTasks.Add(Task);
		}
		else
		{
			ToDoTasks.Add(Task);
		}
	}

	bool bAllRequiredComplete = AreAllRequiredTasksComplete(AllTasks);

	if (BurndownWidgetClass)
	{
		BurndownWidgetInstance = CreateWidget<UBurndownWidget>(GetWorld(), BurndownWidgetClass);
		if (BurndownWidgetInstance)
		{
			BurndownWidgetInstance->PopulateTasks(ToDoTasks, CompletedTasks, bAllRequiredComplete);
			BurndownWidgetInstance->OnBurndownTaskSelected.AddDynamic(this, &AInteractableComputer::HandleTaskSelected);
			BurndownWidgetInstance->OnReleaseGameClicked.AddDynamic(this, &AInteractableComputer::HandleReleaseGameClicked);
			BurndownWidgetInstance->AddToViewport();
			EnterMenuInputMode(Interactor);
		}
	}
}

bool AInteractableComputer::AreAllRequiredTasksComplete(const TArray<FTaskDefinition>& AllTasks) const
{
	for (const FTaskDefinition& Task : AllTasks)
	{
		if (Task.bRequired && !CompletedTaskCategories.Contains(Task.TaskCategory))
		{
			return false;
		}
	}
	return true;
}

void AInteractableComputer::TriggerShip()
{
	bProjectActive = false;

	if (UIndieGrindGameInstance* GI = Cast<UIndieGrindGameInstance>(GetGameInstance()))
	{
		GI->ShipNewGame(CurrentProject);
	}

	if (ShipResultsWidgetClass)
	{
		ShipResultsWidgetInstance = CreateWidget<UShipResultsWidget>(GetWorld(), ShipResultsWidgetClass);
		if (ShipResultsWidgetInstance)
		{
			ShipResultsWidgetInstance->OnResultsClosed.AddDynamic(this, &AInteractableComputer::HandleResultsClosed);
			ShipResultsWidgetInstance->AddToViewport();
			ShipResultsWidgetInstance->ShowResults(CurrentProject.QualityScore, 0.f); // no instant sales figure anymore
			EnterMenuInputMode(nullptr);
		}
	}
}

void AInteractableComputer::HandleResultsClosed()
{
	ExitMenuInputMode();

	if (APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		if (AIndieGrindCharacter* Character = Cast<AIndieGrindCharacter>(PC->GetPawn()))
		{
			Character->SetInteractionEnabled(true);
		}
	}
}

void AInteractableComputer::EnterMenuInputMode(AActor* Interactor)
{
	APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController());
	if (!PC)
	{
		return;
	}

	PC->SetShowMouseCursor(true);
	FInputModeGameAndUI InputMode;
	PC->SetInputMode(InputMode);

	AIndieGrindCharacter* Character = Interactor ? Cast<AIndieGrindCharacter>(Interactor) : Cast<AIndieGrindCharacter>(PC->GetPawn());
	if (Character)
	{
		Character->SetInteractionEnabled(false);
	}
}

void AInteractableComputer::ExitMenuInputMode()
{
	APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController());
	if (!PC)
	{
		return;
	}

	PC->SetShowMouseCursor(false);
	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
}

void AInteractableComputer::HandleReleaseGameClicked()
{
	if (BurndownWidgetInstance)
	{
		BurndownWidgetInstance->RemoveFromParent();
	}

	TriggerShip();
}

void AInteractableComputer::ShowDesktop(AActor* Interactor)
{
	if (!DesktopWidgetClass || !ScreenWidgetComponent)
	{
		return;
	}

	ScreenWidgetComponent->SetWidgetClass(DesktopWidgetClass);
	ScreenWidgetComponent->SetVisibility(true);
	ScreenWidgetComponent->InitWidget();
	
	if (APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		PC->SetViewTargetWithBlend(this, 0.5f, VTBlend_Cubic);
	}

	DesktopWidgetInstance = Cast<UDesktopWidget>(ScreenWidgetComponent->GetUserWidgetObject());
	if (DesktopWidgetInstance)
	{
		DesktopWidgetInstance->OnDevelopGameClicked.AddDynamic(this, &AInteractableComputer::HandleDevelopGameClicked);
		DesktopWidgetInstance->OnExitClicked.AddDynamic(this, &AInteractableComputer::ExitComputer);
		DesktopWidgetInstance->PlayPowerOnAnimation();
	}

	EnterMenuInputMode(Interactor);

	if (AIndieGrindCharacter* Character = Cast<AIndieGrindCharacter>(Interactor))
	{
		Character->SetUsingComputerScreen(true);
	}
}

void AInteractableComputer::HandleDevelopGameClicked()
{
	if (!DevMenuWidgetClass || !ScreenWidgetComponent)
	{
		return;
	}

	ScreenWidgetComponent->SetWidgetClass(DevMenuWidgetClass);
	ScreenWidgetComponent->InitWidget();

	DevMenuWidgetInstance = Cast<UDevMenuWidget>(ScreenWidgetComponent->GetUserWidgetObject());
	if (DevMenuWidgetInstance)
	{
		DevMenuWidgetInstance->OnDevelopmentStarted.AddDynamic(this, &AInteractableComputer::HandleDevelopmentStarted);
	}
}

void AInteractableComputer::ExitComputer()
{
	if (ScreenWidgetComponent)
	{
		ScreenWidgetComponent->SetVisibility(false);
	}
	DesktopWidgetInstance = nullptr;

	ExitMenuInputMode();

	if (APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		PC->SetViewTargetWithBlend(PC->GetPawn(), 0.5f, VTBlend_Cubic);

		if (AIndieGrindCharacter* Character = Cast<AIndieGrindCharacter>(PC->GetPawn()))
		{
			Character->SetInteractionEnabled(true);
			Character->SetUsingComputerScreen(false);
		}
	}
}