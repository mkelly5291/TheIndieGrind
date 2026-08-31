#pragma once

#include "CoreMinimal.h"
#include "Data/GameProject.h"
#include "ShippedGame.generated.h"

USTRUCT(BlueprintType)
struct FShippedGame
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	EGameGenre Genre = EGameGenre::Action;

	UPROPERTY(BlueprintReadOnly)
	EGameTopic Topic = EGameTopic::Fantasy;

	UPROPERTY(BlueprintReadOnly)
	float QualityScore = 0.f;

	// How many in-game days since release — drives the decay curve
	UPROPERTY(BlueprintReadOnly)
	int32 DaysSinceRelease = 0;

	// Running total earned so far, for display purposes
	UPROPERTY(BlueprintReadOnly)
	float TotalRevenue = 0.f;

	// Once daily income drops below this, the game is considered "dead" and stops being simulated
	static constexpr float MinimumDailyIncomeThreshold = 1.f;
};