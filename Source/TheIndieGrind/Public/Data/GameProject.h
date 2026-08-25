#pragma once

#include "CoreMinimal.h"
#include "GameProject.generated.h"

UENUM(BlueprintType)
enum class EGameGenre : uint8
{
	Action		UMETA(DisplayName = "Action"),
	Puzzle		UMETA(DisplayName = "Puzzle"),
	RPG			UMETA(DisplayName = "RPG"),
	Simulation	UMETA(DisplayName = "Simulation")
};

UENUM(BlueprintType)
enum class EGameTopic : uint8
{
	Fantasy		UMETA(DisplayName = "Fantasy"),
	SciFi		UMETA(DisplayName = "Sci-Fi"),
	Modern		UMETA(DisplayName = "Modern"),
	Horror		UMETA(DisplayName = "Horror")
};

USTRUCT(BlueprintType)
struct FGameProject
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Project")
	EGameGenre Genre = EGameGenre::Action;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Project")
	EGameTopic Topic = EGameTopic::Fantasy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Project")
	float DevTimeRequired = 30.f; // seconds, placeholder scale for now

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Project")
	float DevTimeElapsed = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Project")
	float QualityScore = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Project")
	FText GameName;
};