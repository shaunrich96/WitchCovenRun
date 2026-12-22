#include "UI/WitchPauseMenu.h"
#include "Gameplay/WitchGameMode.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UWitchPauseMenu::NativeConstruct()
{
    Super::NativeConstruct();

    if (ResumeButton)
    {
        ResumeButton->OnClicked.AddDynamic(this, &UWitchPauseMenu::OnResumeClicked);
    }
    if (RestartButton)
    {
        RestartButton->OnClicked.AddDynamic(this, &UWitchPauseMenu::OnRestartClicked);
    }
    if (ShopButton)
    {
        ShopButton->OnClicked.AddDynamic(this, &UWitchPauseMenu::OnShopClicked);
    }
    if (QuitButton)
    {
        QuitButton->OnClicked.AddDynamic(this, &UWitchPauseMenu::OnQuitClicked);
    }
}

void UWitchPauseMenu::Initialize(AWitchGameMode* InGameMode)
{
    GameMode = InGameMode;

    if (GameMode)
    {
        if (CurrentScoreText)
        {
            CurrentScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), GameMode->GetCurrentScore())));
        }
        if (HighScoreText)
        {
            HighScoreText->SetText(FText::FromString(FString::Printf(TEXT("Best: %d"), GameMode->HighScore)));
        }
    }

    // Set input mode to UI only
    if (APlayerController* PC = GetOwningPlayer())
    {
        FInputModeUIOnly InputMode;
        InputMode.SetWidgetToFocus(TakeWidget());
        PC->SetInputMode(InputMode);
        PC->bShowMouseCursor = true;
    }
}

void UWitchPauseMenu::OnResumeClicked()
{
    if (GameMode)
    {
        GameMode->ResumeGame();
    }
}

void UWitchPauseMenu::OnRestartClicked()
{
    if (GameMode)
    {
        GameMode->RestartGame();
    }
}

void UWitchPauseMenu::OnShopClicked()
{
    if (GameMode)
    {
        GameMode->ResumeGame();
        GameMode->ShowShopMenu();
    }
}

void UWitchPauseMenu::OnQuitClicked()
{
    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->ConsoleCommand(TEXT("quit"));
    }
}