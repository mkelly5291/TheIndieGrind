#include "UI/ShipResultsWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

void UShipResultsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (ContinueButton)
	{
		ContinueButton->OnClicked.AddDynamic(this, &UShipResultsWidget::OnContinueClicked);
	}
}

void UShipResultsWidget::ShowResults(float QualityScore, float SalesAmount)
{
	if (QualityText)
	{
		QualityText->SetText(FText::FromString(FString::Printf(TEXT("Quality: %.0f%%"), QualityScore * 100.f)));
	}

	if (SalesText)
	{
		SalesText->SetText(FText::FromString(TEXT("Your game has shipped! Revenue will come in over time.")));
	}
}

void UShipResultsWidget::OnContinueClicked()
{
	OnResultsClosed.Broadcast();
	RemoveFromParent();
}