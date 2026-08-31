#include "Core/IndieGrindGameInstance.h"

void UIndieGrindGameInstance::Init()
{
	Super::Init();

	GetTimerManager().SetTimer(IncomeDayTimerHandle, this, &UIndieGrindGameInstance::ProcessIncomeDay, SecondsPerIncomeDay, true);
}

void UIndieGrindGameInstance::AddCash(float Amount)
{
	Cash += Amount;
}

void UIndieGrindGameInstance::ShipNewGame(const FGameProject& Project)
{
	FShippedGame NewGame;
	NewGame.Genre = Project.Genre;
	NewGame.Topic = Project.Topic;
	NewGame.QualityScore = Project.QualityScore;
	NewGame.DaysSinceRelease = 0;
	NewGame.TotalRevenue = 0.f;

	ShippedGames.Add(NewGame);
}

float UIndieGrindGameInstance::CalculateDailyIncome(const FShippedGame& Game) const
{
	// Placeholder decay curve: strong initial sales, tapering off over ~14 days
	const float BaseDailyIncome = 150.f;
	const float DecayRate = 0.15f; // higher = faster falloff

	float DecayFactor = FMath::Exp(-DecayRate * Game.DaysSinceRelease);
	float QualityMultiplier = FMath::Clamp(Game.QualityScore, 0.1f, 1.f);
	float RandomFactor = FMath::FRandRange(0.7f, 1.3f); // "some days better than others"

	return BaseDailyIncome * DecayFactor * QualityMultiplier * RandomFactor;
}

void UIndieGrindGameInstance::ProcessIncomeDay()
{
	for (FShippedGame& Game : ShippedGames)
	{
		float DailyIncome = CalculateDailyIncome(Game);

		if (DailyIncome < FShippedGame::MinimumDailyIncomeThreshold)
		{
			continue; // this game has stopped earning meaningfully
		}

		AddCash(DailyIncome);
		Game.TotalRevenue += DailyIncome;
		Game.DaysSinceRelease++;

		UE_LOG(LogTemp, Warning, TEXT("Daily income: $%.2f from a game (day %d, total revenue $%.2f)"),
			DailyIncome, Game.DaysSinceRelease, Game.TotalRevenue);
	}
}