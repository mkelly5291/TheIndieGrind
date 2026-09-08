#include "Characters/IndieGrindCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/WidgetInteractionComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Interfaces/Interactable.h"
#include "UI/InteractionPromptWidget.h"

AIndieGrindCharacter::AIndieGrindCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 0.f; // 0 length = camera sits at the boom's origin, first-person style
	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(CameraBoom);
	// Position the boom roughly at eye height on the capsule
	CameraBoom->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	bUseControllerRotationYaw = true;

	WidgetInteraction = CreateDefaultSubobject<UWidgetInteractionComponent>(TEXT("WidgetInteraction"));
	WidgetInteraction->SetupAttachment(FirstPersonCamera);
	WidgetInteraction->InteractionSource = EWidgetInteractionSource::Mouse;
	WidgetInteraction->InteractionDistance = 1000.f;

	WidgetInteraction->bShowDebug = true;
}

void AIndieGrindCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	if (InteractionPromptWidgetClass)
	{
		InteractionPromptWidgetInstance = CreateWidget<UInteractionPromptWidget>(GetWorld(), InteractionPromptWidgetClass);
		if (InteractionPromptWidgetInstance)
		{
			InteractionPromptWidgetInstance->AddToViewport();
			InteractionPromptWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

void AIndieGrindCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AIndieGrindCharacter::Move);
		}
		if (LookAction)
		{
			EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AIndieGrindCharacter::Look);
		}
		if (InteractAction)
		{
			EnhancedInput->BindAction(InteractAction, ETriggerEvent::Started, this, &AIndieGrindCharacter::Interact);
		}
		if (WidgetClickAction)
		{
			EnhancedInput->BindAction(WidgetClickAction, ETriggerEvent::Started, this, &AIndieGrindCharacter::OnWidgetClick);
		}
	}
}

void AIndieGrindCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CheckForInteractable();
	ClampMouseToScreenBounds();

}

void AIndieGrindCharacter::CheckForInteractable()
{
	if (!bInteractionEnabled)
	{
		return;
	}

	FVector Start = FirstPersonCamera->GetComponentLocation();
	FVector End = Start + (FirstPersonCamera->GetForwardVector() * InteractionDistance);

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	if (bHit && Hit.GetActor() && Hit.GetActor()->Implements<UInteractable>())
	{
		CurrentInteractable = Hit.GetActor();

		if (InteractionPromptWidgetInstance)
		{
			InteractionPromptWidgetInstance->SetPromptText(IInteractable::Execute_GetInteractionPrompt(CurrentInteractable));
			InteractionPromptWidgetInstance->SetVisibility(ESlateVisibility::Visible);
		}
	}
	else
	{
		CurrentInteractable = nullptr;

		if (InteractionPromptWidgetInstance)
		{
			InteractionPromptWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

void AIndieGrindCharacter::Interact()
{
	if (CurrentInteractable)
	{
		IInteractable::Execute_Interact(CurrentInteractable, this);
	}
}

void AIndieGrindCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MoveVector = Value.Get<FVector2D>();
	if (Controller)
	{
		const FRotator YawRotation(0, Controller->GetControlRotation().Yaw, 0);
		const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Forward, MoveVector.Y);
		AddMovementInput(Right, MoveVector.X);
	}
}

void AIndieGrindCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	if (Controller)
	{
		AddControllerYawInput(LookVector.X);
		AddControllerPitchInput(LookVector.Y);
	}
}

void AIndieGrindCharacter::SetInteractionEnabled(bool bEnabled)
{
	bInteractionEnabled = bEnabled;

	if (!bEnabled && InteractionPromptWidgetInstance)
	{
		InteractionPromptWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AIndieGrindCharacter::SetUsingComputerScreen(bool bUsing)
{
	bUsingComputerScreen = bUsing;
}

void AIndieGrindCharacter::OnWidgetClick()
{
	if (bUsingComputerScreen && WidgetInteraction)
	{
		bool bIsHovering = WidgetInteraction->IsOverInteractableWidget();
		UE_LOG(LogTemp, Warning, TEXT("IsOverInteractableWidget: %s"), bIsHovering ? TEXT("true") : TEXT("false"));

		WidgetInteraction->PressPointerKey(EKeys::LeftMouseButton);
		WidgetInteraction->ReleasePointerKey(EKeys::LeftMouseButton);
	}
}

void AIndieGrindCharacter::ClampMouseToScreenBounds()
{
	if (!bUsingComputerScreen)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return;
	}

	int32 ViewportX, ViewportY;
	PC->GetViewportSize(ViewportX, ViewportY);

	FVector2D BoundsMin(ScreenBoundsMinFraction.X * ViewportX, ScreenBoundsMinFraction.Y * ViewportY);
	FVector2D BoundsMax(ScreenBoundsMaxFraction.X * ViewportX, ScreenBoundsMaxFraction.Y * ViewportY);

	float MouseX, MouseY;
	if (PC->GetMousePosition(MouseX, MouseY))
	{
		float ClampedX = FMath::Clamp(MouseX, BoundsMin.X, BoundsMax.X);
		float ClampedY = FMath::Clamp(MouseY, BoundsMin.Y, BoundsMax.Y);

		if (ClampedX != MouseX || ClampedY != MouseY)
		{
			PC->SetMouseLocation(FMath::RoundToInt(ClampedX), FMath::RoundToInt(ClampedY));
		}
	}
}
