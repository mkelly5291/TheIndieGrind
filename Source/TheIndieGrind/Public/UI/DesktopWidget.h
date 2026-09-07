#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DesktopWidget.generated.h"

class UButton;

UCLASS()
class THEINDIEGRIND_API UDesktopWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDevelopGameClicked);

	UPROPERTY(BlueprintAssignable, Category = "Desktop")
	FOnDevelopGameClicked OnDevelopGameClicked;

	void PlayPowerOnAnimation();

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UButton* DevelopGameButton;

	UFUNCTION()
	void OnDevelopGameButtonClicked();

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	class UWidgetAnimation* PowerOnAnim;
};