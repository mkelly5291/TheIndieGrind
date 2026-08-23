#pragma once

#include "CoreMinimal.h"
#include "UI/MinigameWidget.h"
#include "ReactionMinigameWidget.generated.h"

class UCanvasPanel;
class UBorder;
class UTextBlock;

UCLASS()
class THEINDIEGRIND_API UReactionMinigameWidget : public UMinigameWidget
{
	GENERATED_BODY()

public:
	virtual void StartMinigame() override;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	UFUNCTION()
	void OnPlayerInput();

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* GameCanvas;

	UPROPERTY(meta = (BindWidget))
	UBorder* TargetZoneBorder;

	UPROPERTY(meta = (BindWidget))
	UBorder* MarkerLine;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ResultText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* StageText;

	// Width in pixels of the track — must match the Canvas Panel's designer width
	UPROPERTY(EditAnywhere, Category = "Minigame")
	float TrackWidth = 800.f;

	UPROPERTY(EditAnywhere, Category = "Minigame")
	float TrackHeight = 40.f;

private:
	struct FReactionStage
	{
		float ZoneWidthFraction;
		float Speed;
	};

	TArray<FReactionStage> Stages;
	TArray<float> StageScores;
	int32 CurrentStageIndex = 0;

	float MarkerPosition = 0.f; // 0.0 - 1.0
	bool bMovingForward = true;
	bool bMinigameActive = false;

	void SetupStage(int32 StageIndex);
	void UpdateMarkerVisual();
	void FinishMinigame();
};