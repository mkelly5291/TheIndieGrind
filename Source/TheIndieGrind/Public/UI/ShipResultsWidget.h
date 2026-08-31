#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShipResultsWidget.generated.h"

class UTextBlock;
class UButton;

UCLASS()
class THEINDIEGRIND_API UShipResultsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnResultsClosed);

	UPROPERTY(BlueprintAssignable, Category = "Ship")
	FOnResultsClosed OnResultsClosed;

	void ShowResults(float QualityScore, float SalesAmount);

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* QualityText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* SalesText;

	UPROPERTY(meta = (BindWidget))
	UButton* ContinueButton;

	UFUNCTION()
	void OnContinueClicked();
};