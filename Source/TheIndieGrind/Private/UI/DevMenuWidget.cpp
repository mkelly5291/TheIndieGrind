#include "UI/DevMenuWidget.h"
#include "Components/ComboBoxString.h"
#include "Components/Button.h"

void UDevMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (GenreComboBox)
	{
		GenreComboBox->ClearOptions();
		GenreComboBox->AddOption(TEXT("Action"));
		GenreComboBox->AddOption(TEXT("Puzzle"));
		GenreComboBox->AddOption(TEXT("RPG"));
		GenreComboBox->AddOption(TEXT("Simulation"));
		GenreComboBox->SetSelectedIndex(0);
	}

	if (TopicComboBox)
	{
		TopicComboBox->ClearOptions();
		TopicComboBox->AddOption(TEXT("Fantasy"));
		TopicComboBox->AddOption(TEXT("Sci-Fi"));
		TopicComboBox->AddOption(TEXT("Modern"));
		TopicComboBox->AddOption(TEXT("Horror"));
		TopicComboBox->SetSelectedIndex(0);
	}

	if (StartDevelopmentButton)
	{
		StartDevelopmentButton->OnClicked.AddDynamic(this, &UDevMenuWidget::OnStartDevelopmentClicked);
	}
}

void UDevMenuWidget::OnStartDevelopmentClicked()
{
	FGameProject NewProject;

	if (GenreComboBox)
	{
		const FString SelectedGenre = GenreComboBox->GetSelectedOption();
		if (SelectedGenre == TEXT("Action"))          NewProject.Genre = EGameGenre::Action;
		else if (SelectedGenre == TEXT("Puzzle"))     NewProject.Genre = EGameGenre::Puzzle;
		else if (SelectedGenre == TEXT("RPG"))        NewProject.Genre = EGameGenre::RPG;
		else if (SelectedGenre == TEXT("Simulation")) NewProject.Genre = EGameGenre::Simulation;
	}

	if (TopicComboBox)
	{
		const FString SelectedTopic = TopicComboBox->GetSelectedOption();
		if (SelectedTopic == TEXT("Fantasy"))    NewProject.Topic = EGameTopic::Fantasy;
		else if (SelectedTopic == TEXT("Sci-Fi")) NewProject.Topic = EGameTopic::SciFi;
		else if (SelectedTopic == TEXT("Modern")) NewProject.Topic = EGameTopic::Modern;
		else if (SelectedTopic == TEXT("Horror")) NewProject.Topic = EGameTopic::Horror;
	}

	NewProject.DevTimeRequired = 30.f; // placeholder flat value — we'll vary this by genre/topic later

	OnDevelopmentStarted.Broadcast(NewProject);
	RemoveFromParent();
}