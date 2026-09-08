#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interactable.h"
#include "Camera/CameraComponent.h"
#include "Data/GameProject.h"
#include "Data/TaskDefinition.h"
#include "InteractableComputer.generated.h"


class UStaticMeshComponent;

UCLASS()
class THEINDIEGRIND_API AInteractableComputer : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AInteractableComputer();
	virtual void Tick(float DeltaTime) override;
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionPrompt_Implementation() const override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UDevMenuWidget> DevMenuWidgetClass;

	UPROPERTY()
	class UDevMenuWidget* DevMenuWidgetInstance;

	UFUNCTION()
	void HandleDevelopmentStarted(FGameProject StartedProject);

	UPROPERTY(EditAnywhere, Category = "Development")
	UDataTable* TaskDataTable;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UBurndownWidget> BurndownWidgetClass;

	UPROPERTY()
	class UBurndownWidget* BurndownWidgetInstance;

	UFUNCTION()
	void HandleTaskSelected(FTaskDefinition SelectedTask);

	UPROPERTY()
	FGameProject CurrentProject;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UReactionMinigameWidget> ReactionMinigameWidgetClass;

	UPROPERTY()
	class UMinigameWidget* ActiveMinigameWidget;

	UPROPERTY()
	FTaskDefinition CurrentTask;

	UFUNCTION()
	void HandleMinigameCompleted(float Score);

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UTaskProgressWidget> TaskProgressWidgetClass;

	UPROPERTY()
	class UTaskProgressWidget* TaskProgressWidgetInstance;

	UPROPERTY()
	float CurrentTaskScore = 0.f;

	UFUNCTION()
	void HandleTaskProgressCompleted();

	UPROPERTY()
	int32 CompletedTaskCount = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	class UWidgetComponent* ProgressWidgetComponent;

	UPROPERTY()
	bool bProjectActive = false;

	UPROPERTY()
	TArray<ETaskCategory> CompletedTaskCategories;

	void OpenBurndownForCurrentProject(AActor* Interactor = nullptr);
	bool AreAllRequiredTasksComplete(const TArray<FTaskDefinition>& AllTasks) const;
	void TriggerShip();

	void EnterMenuInputMode(AActor* Interactor);
	void ExitMenuInputMode();

	UFUNCTION()
	void HandleReleaseGameClicked();

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UShipResultsWidget> ShipResultsWidgetClass;

	UPROPERTY()
	class UShipResultsWidget* ShipResultsWidgetInstance;

	UFUNCTION()
	void HandleResultsClosed();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	class UWidgetComponent* ScreenWidgetComponent;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UDesktopWidget> DesktopWidgetClass;

	UPROPERTY()
	class UDesktopWidget* DesktopWidgetInstance;

	void ShowDesktop(AActor* Interactor);

	UFUNCTION()
	void HandleDevelopGameClicked();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UCameraComponent* ScreenViewCamera;

	UFUNCTION()
	void ExitComputer();
};