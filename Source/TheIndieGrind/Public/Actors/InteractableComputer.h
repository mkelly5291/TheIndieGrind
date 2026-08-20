#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interactable.h"
#include "InteractableComputer.generated.h"

class UStaticMeshComponent;

UCLASS()
class THEINDIEGRIND_API AInteractableComputer : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AInteractableComputer();

	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionPrompt_Implementation() const override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComponent;
};