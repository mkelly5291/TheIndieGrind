#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Data/GameProject.h" // for EGameGenre
#include "TaskDefinition.generated.h"

UENUM(BlueprintType)
enum class EMinigameType : uint8
{
	None			UMETA(DisplayName = "None"),
	Reaction		UMETA(DisplayName = "Reaction/Timing"),
	Puzzle			UMETA(DisplayName = "Puzzle/Matching"),
	Balance			UMETA(DisplayName = "Balance/Meter")
};

UENUM(BlueprintType)
enum class ETaskCategory : uint8
{
	CoreMechanics	UMETA(DisplayName = "Core Gameplay Mechanics"),
	PlayerControls	UMETA(DisplayName = "Player Movement/Controls"),
	LevelDesign		UMETA(DisplayName = "Level Design"),
	Animation		UMETA(DisplayName = "Animation"),
	AIBehavior		UMETA(DisplayName = "AI/Enemy Behavior"),
	Narrative		UMETA(DisplayName = "Narrative/Dialogue"),
	PuzzleLogic		UMETA(DisplayName = "Puzzle Logic Systems"),
	UISystems		UMETA(DisplayName = "UI/Menu Systems"),
	EconomySystems	UMETA(DisplayName = "Economy/Balancing Systems"),
	BugTesting		UMETA(DisplayName = "Bug Testing")
};

USTRUCT(BlueprintType)
struct FTaskDefinition : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Task")
	ETaskCategory TaskCategory = ETaskCategory::CoreMechanics;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Task")
	FText TaskDisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Task")
	FText TaskDescription;

	// Which genres this task applies to. If empty, treated as applying to ALL genres.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Task")
	TArray<EGameGenre> ApplicableGenres;

	// Required tasks always appear for their applicable genres; optional ones could later be
	// player-chosen extras (e.g. Multiplayer/Netcode as an add-on).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Task")
	bool bRequired = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Task")
	float BaseTaskTime = 10.f; // seconds, placeholder scale

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Task")
	EMinigameType MinigameType = EMinigameType::Reaction;
};