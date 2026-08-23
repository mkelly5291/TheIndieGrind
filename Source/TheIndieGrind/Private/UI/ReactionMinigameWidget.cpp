#include "UI/ReactionMinigameWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"

void UReactionMinigameWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Stages = {
		{ 0.30f, 0.85f },
		{ 0.22f, 1.2f },
		{ 0.15f, 1.5f },
		{ 0.10f, 1.9f }
	};
}

void UReactionMinigameWidget::StartMinigame()
{
	CurrentStageIndex = 0;
	StageScores.Empty();
	SetupStage(CurrentStageIndex);
}

void UReactionMinigameWidget::SetupStage(int32 StageIndex)
{
	if (!Stages.IsValidIndex(StageIndex))
	{
		FinishMinigame();
		return;
	}

	MarkerPosition = 0.f;
	bMovingForward = true;
	bMinigameActive = true;

	const FReactionStage& Stage = Stages[StageIndex];

	// Position the target zone, centered on the track
	if (TargetZoneBorder)
	{
		if (UCanvasPanelSlot* ZoneSlot = Cast<UCanvasPanelSlot>(TargetZoneBorder->Slot))
		{
			float ZoneWidthPx = Stage.ZoneWidthFraction * TrackWidth;
			float ZoneX = (TrackWidth * 0.5f) - (ZoneWidthPx * 0.5f);
			ZoneSlot->SetPosition(FVector2D(ZoneX, 0.f));
			ZoneSlot->SetSize(FVector2D(ZoneWidthPx, TrackHeight));
		}
	}

	if (StageText)
	{
		StageText->SetText(FText::FromString(FString::Printf(TEXT("Stage %d / %d"), StageIndex + 1, Stages.Num())));
	}

	if (ResultText)
	{
		ResultText->SetText(FText::FromString(TEXT("Press SPACE when the marker is in the zone!")));
	}

	UpdateMarkerVisual();
}

void UReactionMinigameWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!bMinigameActive || !Stages.IsValidIndex(CurrentStageIndex))
	{
		return;
	}

	float Speed = Stages[CurrentStageIndex].Speed;
	float Delta = Speed * InDeltaTime * (bMovingForward ? 1.f : -1.f);
	MarkerPosition += Delta;

	if (MarkerPosition >= 1.f)
	{
		MarkerPosition = 1.f;
		bMovingForward = false;
	}
	else if (MarkerPosition <= 0.f)
	{
		MarkerPosition = 0.f;
		bMovingForward = true;
	}

	UpdateMarkerVisual();
}

void UReactionMinigameWidget::UpdateMarkerVisual()
{
	if (MarkerLine)
	{
		if (UCanvasPanelSlot* MarkerSlot = Cast<UCanvasPanelSlot>(MarkerLine->Slot))
		{
			float MarkerX = MarkerPosition * TrackWidth;
			MarkerSlot->SetPosition(FVector2D(MarkerX, 0.f));
		}
	}
}

FReply UReactionMinigameWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::SpaceBar)
	{
		OnPlayerInput();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UReactionMinigameWidget::OnPlayerInput()
{
	if (!bMinigameActive || !Stages.IsValidIndex(CurrentStageIndex))
	{
		return;
	}

	bMinigameActive = false;

	const FReactionStage& Stage = Stages[CurrentStageIndex];
	float Distance = FMath::Abs(MarkerPosition - 0.5f);
	float HalfZone = Stage.ZoneWidthFraction * 0.5f;
	float Score = FMath::Clamp(1.f - (Distance / HalfZone), 0.f, 1.f);

	StageScores.Add(Score);

	CurrentStageIndex++;
	SetupStage(CurrentStageIndex);
}

void UReactionMinigameWidget::FinishMinigame()
{
	float Total = 0.f;
	for (float S : StageScores)
	{
		Total += S;
	}
	float AverageScore = StageScores.Num() > 0 ? (Total / StageScores.Num()) : 0.f;

	if (ResultText)
	{
		ResultText->SetText(FText::FromString(FString::Printf(TEXT("Final score: %.0f%%"), AverageScore * 100.f)));
	}

	OnMinigameCompleted.Broadcast(AverageScore);
}