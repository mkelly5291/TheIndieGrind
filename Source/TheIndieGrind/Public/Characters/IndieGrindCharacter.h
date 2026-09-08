#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "IndieGrindCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputMappingContext;
class UInputAction;

UCLASS()
class THEINDIEGRIND_API AIndieGrindCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIndieGrindCharacter();

	void SetInteractionEnabled(bool bEnabled);

	void SetUsingComputerScreen(bool bUsing);
protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCamera;

	// Enhanced Input assets — assign these in the editor once created
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* LookAction;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* InteractAction;

	UPROPERTY(EditAnywhere, Category = "Interaction")
	float InteractionDistance = 250.f;

	UPROPERTY()
	AActor* CurrentInteractable;

	void CheckForInteractable();
	void Interact();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UInteractionPromptWidget> InteractionPromptWidgetClass;

	UPROPERTY()
	class UInteractionPromptWidget* InteractionPromptWidgetInstance;

	bool bInteractionEnabled = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction", meta = (AllowPrivateAccess = "true"))
	class UWidgetInteractionComponent* WidgetInteraction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* WidgetClickAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* WidgetLookAction;

	void OnWidgetClick();


	UPROPERTY()
	bool bUsingComputerScreen = false;

	UPROPERTY(EditAnywhere, Category = "Interaction")
	FVector2D ScreenBoundsMinFraction = FVector2D(0.221f, 0.10f);

	UPROPERTY(EditAnywhere, Category = "Interaction")
	FVector2D ScreenBoundsMaxFraction = FVector2D(0.76f, 0.87f);

	void ClampMouseToScreenBounds();
};