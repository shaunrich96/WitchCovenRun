#include "UI/WitchGameOverMenu.h"
#include "Gameplay/WitchGameMode.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Animation/WidgetAnimation.h"
#include "Kismet/GameplayStatics.h"

void UWitchGameOverMenu::NativeConstruct()
{
    Super::NativeConstruct();

    if (RestartButton)
    {
        RestartButton->OnClicked.AddDynamic(this, &UWitchGameOverMenu::OnRestartClicked);
    }
    if (ShopButton)
    {
        ShopButton->OnClicked.AddDynamic(this, &UWitchGameOverMenu::OnShopClicked);
    }
    if (MainMenuButton)
    {
        MainMenuButton->OnClicked.AddDynamic(this, &UWitchGameOverMenu::OnMainMenuClicked);
    }

    if (NewHighScoreImage)
    {
        NewHighScoreImage->SetVisibility(ESlateVisibility::Hidden);
    }
}

void UWitchGameOverMenu::Initialize(AWitchGameMode* InGameMode, int32 InFinalScore, int32 InHighScore, int32 InTotalCoins)
{
    GameMode = InGameMode;
    FinalScore = InFinalScore;
    HighScore = InHighScore;
    CoinsEarned = InTotalCoins;

    // Animate score counting
    if (FinalScoreText && ScoreCountAnim)
    {
        // Would animate from 0 to FinalScore
        FinalScoreText->SetText(FText::FromString(FString::Printf(TEXT("%d"), FinalScore)));
        PlayAnimation(ScoreCountAnim);
    }

    if (HighScoreText)
    {
        HighScoreText->SetText(FText::FromString(FString::Printf(TEXT("Best: %d"), HighScore)));
    }

    if (CoinsEarnedText)
    {
        CoinsEarnedText->SetText(FText::FromString(FString::Printf(TEXT("Coins: +%d"), CoinsEarned)));
    }

    // Show new high score
    if (FinalScore >= HighScore && FinalScore > 0 && NewHighScoreImage && NewHighScoreAnim)
    {
        NewHighScoreImage->SetVisibility(ESlateVisibility::Visible);
        PlayAnimation(NewHighScoreAnim);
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

void UWitchGameOverMenu::OnRestartClicked()
{
    if (GameMode)
    {
        GameMode->RestartGame();
    }
}

void UWitchGameOverMenu::OnShopClicked()
{
    if (GameMode)
    {
        GameMode->ShowShopMenu();
    }
}

void UWitchGameOverMenu::OnMainMenuClicked()
{
    // Return to main menu (would reload main menu level)
    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->ConsoleCommand(TEXT("open MainMenu"));
    }
}