#include "Actors/InteractableComputer.h"
#include "Components/StaticMeshComponent.h"

AInteractableComputer::AInteractableComputer()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
}

void AInteractableComputer::Interact_Implementation(AActor* Interactor)
{
	UE_LOG(LogTemp, Warning, TEXT("Interacted with computer! Interactor: %s"), *Interactor->GetName());
}

FText AInteractableComputer::GetInteractionPrompt_Implementation() const
{
	return FText::FromString(TEXT("'Press E to use computer'"));
}