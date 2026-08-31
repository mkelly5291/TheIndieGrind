#pragma once
#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Data/ShippedGame.h"
#include "IndieGrindGameInstance.generated.h"

UCLASS()
class THEINDIEGRIND_API UIndieGrindGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	virtual void Init() override;

	UPROPERTY(BlueprintReadOnly, Category = "Studio")
	float Cash = 500.f;

	UPROPERTY(BlueprintReadOnly, Category = "Studio")
	TArray<FShippedGame> ShippedGames;

	UFUNCTION(BlueprintCallable, Category = "Studio")
	void AddCash(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Studio")
	void ShipNewGame(const FGameProject& Project);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Studio")
	float SecondsPerIncomeDay = 30.f;

	FTimerHandle IncomeDayTimerHandle;

	UFUNCTION()
	void ProcessIncomeDay();

	float CalculateDailyIncome(const FShippedGame& Game) const;
};