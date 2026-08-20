#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/GameProject.h"
#include "DevMenuWidget.generated.h"

class UComboBoxString;
class UButton;

UCLASS()
class THEINDIEGRIND_API UDevMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UComboBoxString* GenreComboBox;

	UPROPERTY(meta = (BindWidget))
	UComboBoxString* TopicComboBox;

	UPROPERTY(meta = (BindWidget))
	UButton* StartDevelopmentButton;

	UFUNCTION()
	void OnStartDevelopmentClicked();

public:
	// Broadcast when the player confirms their choices and starts development
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDevelopmentStarted, FGameProject, StartedProject);

	UPROPERTY(BlueprintAssignable, Category = "Dev Menu")
	FOnDevelopmentStarted OnDevelopmentStarted;
};