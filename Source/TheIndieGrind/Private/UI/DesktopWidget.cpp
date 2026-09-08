#include "UI/DesktopWidget.h"
#include "Components/Button.h"

void UDesktopWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (DevelopGameButton)
	{
		DevelopGameButton->OnClicked.AddDynamic(this, &UDesktopWidget::OnDevelopGameButtonClicked);
	}
	if (ExitButton)
	{
		ExitButton->OnClicked.AddDynamic(this, &UDesktopWidget::OnExitButtonClicked);
	}
}

void UDesktopWidget::OnDevelopGameButtonClicked()
{
	OnDevelopGameClicked.Broadcast();
}

void UDesktopWidget::OnExitButtonClicked()
{
	OnExitClicked.Broadcast();
}

void UDesktopWidget::PlayPowerOnAnimation()
{
	if (PowerOnAnim)
	{
		PlayAnimation(PowerOnAnim);
	}
}