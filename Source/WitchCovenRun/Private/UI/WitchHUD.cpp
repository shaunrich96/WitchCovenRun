#include "UI/WitchHUD.h"
#include "Gameplay/WitchGameMode.h"
#include "Character/WitchCharacter.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"
#include "Animation/WidgetAnimation.h"
#include "Kismet/GameplayStatics.h"

void UWitchHUD::NativeConstruct()
{
    Super::NativeConstruct();

    // Hide combo initially
    if (ComboBackground)
    {
        ComboBackground->SetVisibility(ESlateVisibility::Hidden);
    }
    if (ComboText)
    {
        ComboText->SetVisibility(ESlateVisibility::Hidden);
    }

    // Initialize dash cooldown bar
    if (DashCooldownBar)
    {
        DashCooldownBar->SetPercent(1.0f);
    }
}

void UWitchHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (PlayerWitch && GameMode && !GameMode->IsGamePaused())
    {
        // Update dash cooldown
        if (DashCooldownBar)
        {
            float CooldownPercent = 1.0f;
            if (!PlayerWitch->bCanDash)
            {
                CooldownPercent = 1.0f - (PlayerWitch->DashCooldownTimer / PlayerWitch->DashCooldown);
            }
            DashCooldownBar->SetPercent(FMath::Clamp(CooldownPercent, 0.0f, 1.0f));
        }

        // Update combo timer
        if (CurrentCombo > 0)
        {
            ComboTimer -= InDeltaTime;
            if (ComboTimer <= 0.0f)
            {
                HideCombo();
            }
        }

        // Update distance
        UpdateDistance(GameMode->DistanceTraveled);

        // Update speed
        UpdateSpeed(PlayerWitch->GetCurrentSpeed());
    }
}

void UWitchHUD::Initialize(AWitchGameMode* InGameMode)
{
    GameMode = InGameMode;

    if (GameMode)
    {
        PlayerWitch = GameMode->GetPlayerWitch();
    }

    // Initial updates
    UpdateScore(0);
    UpdateCoins(GameMode ? GameMode->GetTotalCoins() : 0);
    UpdateHealth(3);
}

void UWitchHUD::UpdateScore(int32 Score)
{
    if (ScoreText)
    {
        ScoreText->SetText(FText::FromString(FString::Printf(TEXT("%d"), Score)));
    }

    if (ScorePulseAnim)
    {
        PlayAnimation(ScorePulseAnim);
    }
}

void UWitchHUD::UpdateCoins(int32 Coins)
{
    if (CoinsText)
    {
        CoinsText->SetText(FText::FromString(FString::Printf(TEXT("%d"), Coins)));
    }

    if (CoinPulseAnim)
    {
        PlayAnimation(CoinPulseAnim);
    }
}

void UWitchHUD::UpdateHealth(int32 Health)
{
    // Update heart images
    TArray<UImage*> Hearts = { Heart1, Heart2, Heart3 };

    for (int32 i = 0; i < Hearts.Num(); ++i)
    {
        if (Hearts[i])
        {
            Hearts[i]->SetVisibility(i < Health ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
        }
    }

    // Update health bar
    if (HealthBar)
    {
        HealthBar->SetPercent(Health / 3.0f);
    }

    // Flash on damage
    if (Health < 3 && DamageFlashAnim)
    {
        PlayAnimation(DamageFlashAnim);
    }
}

void UWitchHUD::UpdateDistance(float Distance)
{
    if (DistanceText)
    {
        int32 DistanceInt = FMath::FloorToInt(Distance / 100.0f);
        DistanceText->SetText(FText::FromString(FString::Printf(TEXT("%dm"), DistanceInt)));
    }
}

void UWitchHUD::UpdateSpeed(float Speed)
{
    if (SpeedText)
    {
        int32 SpeedInt = FMath::FloorToInt(Speed / 100.0f);
        SpeedText->SetText(FText::FromString(FString::Printf(TEXT("%d km/h"), SpeedInt)));
    }
}

void UWitchHUD::ShowGameUI()
{
    SetVisibility(ESlateVisibility::Visible);
}

void UWitchHUD::HideGameUI()
{
    SetVisibility(ESlateVisibility::Hidden);
}

void UWitchHUD::ShowCombo(int32 ComboCount)
{
    CurrentCombo = ComboCount;
    ComboTimer = ComboTimeout;

    if (ComboText)
    {
        ComboText->SetText(FText::FromString(FString::Printf(TEXT("COMBO x%d!"), ComboCount)));
        ComboText->SetVisibility(ESlateVisibility::Visible);
    }

    if (ComboBackground)
    {
        ComboBackground->SetVisibility(ESlateVisibility::Visible);
    }

    if (ComboAppearAnim)
    {
        PlayAnimation(ComboAppearAnim);
    }
}

void UWitchHUD::HideCombo()
{
    CurrentCombo = 0;

    if (ComboText)
    {
        ComboText->SetVisibility(ESlateVisibility::Hidden);
    }

    if (ComboBackground)
    {
        ComboBackground->SetVisibility(ESlateVisibility::Hidden);
    }
}

void UWitchHUD::ShowPowerupIndicator(FName PowerupType, float Duration)
{
    // Would show a temporary powerup indicator
    if (PowerupAppearAnim)
    {
        PlayAnimation(PowerupAppearAnim);
    }
}