#include "Actors/InteractableComputer.h"
#include "Components/StaticMeshComponent.h"
#include "UI/DevMenuWidget.h"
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

		// Show mouse cursor and let the player click UI while the menu is open
		PC->SetShowMouseCursor(true);
		FInputModeUIOnly InputMode;
		PC->SetInputMode(InputMode);
	}
}

FText AInteractableComputer::GetInteractionPrompt_Implementation() const
{
	return FText::FromString(TEXT("Press E to use computer"));
}

void AInteractableComputer::HandleDevelopmentStarted(FGameProject StartedProject)
{
	UE_LOG(LogTemp, Warning, TEXT("Development started! Genre: %d, Topic: %d, Time Required: %f"),
		(int32)StartedProject.Genre, (int32)StartedProject.Topic, StartedProject.DevTimeRequired);

	// Restore normal gameplay input
	if (APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		PC->SetShowMouseCursor(false);
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
	}
}