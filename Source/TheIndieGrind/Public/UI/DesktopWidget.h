#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DesktopWidget.generated.h"

class UButton;
class UWidgetAnimation;

UCLASS()
class THEINDIEGRIND_API UDesktopWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDevelopGameClicked);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnExitClicked);

	UPROPERTY(BlueprintAssignable, Category = "Desktop")
	FOnDevelopGameClicked OnDevelopGameClicked;

	UPROPERTY(BlueprintAssignable, Category = "Desktop")
	FOnExitClicked OnExitClicked;

	void PlayPowerOnAnimation();

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UButton* DevelopGameButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ExitButton;

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* PowerOnAnim;

	UFUNCTION()
	void OnDevelopGameButtonClicked();

	UFUNCTION()
	void OnExitButtonClicked();
};