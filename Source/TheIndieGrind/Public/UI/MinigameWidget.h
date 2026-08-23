#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MinigameWidget.generated.h"

UCLASS(Abstract)
class THEINDIEGRIND_API UMinigameWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMinigameCompleted, float, Score);

	UPROPERTY(BlueprintAssignable, Category = "Minigame")
	FOnMinigameCompleted OnMinigameCompleted;

	UFUNCTION(BlueprintCallable, Category = "Minigame")
	virtual void StartMinigame() PURE_VIRTUAL(UMinigameWidget::StartMinigame, );
};