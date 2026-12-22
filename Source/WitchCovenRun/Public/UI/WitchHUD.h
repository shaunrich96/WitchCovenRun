#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WitchHUD.generated.h"

class UTextBlock;
class UProgressBar;
class UImage;
class UWidgetAnimation;
class AWitchGameMode;
class AWitchCharacter;

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API UWitchHUD : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void Initialize(AWitchGameMode* InGameMode);

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void UpdateScore(int32 Score);

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void UpdateCoins(int32 Coins);

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void UpdateHealth(int32 Health);

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void UpdateDistance(float Distance);

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void UpdateSpeed(float Speed);

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void ShowGameUI();

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void HideGameUI();

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void ShowCombo(int32 ComboCount);

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void HideCombo();

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void ShowPowerupIndicator(FName PowerupType, float Duration);

protected:
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> ScoreText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> CoinsText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> DistanceText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> SpeedText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> HealthBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> Heart1;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> Heart2;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> Heart3;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> DashIcon;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> DashCooldownBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> ComboText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> ComboBackground;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UWidgetAnimation> ScorePulseAnim;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UWidgetAnimation> CoinPulseAnim;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UWidgetAnimation> DamageFlashAnim;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UWidgetAnimation> ComboAppearAnim;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UWidgetAnimation> PowerupAppearAnim;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
    TObjectPtr<AWitchGameMode> GameMode;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
    TObjectPtr<AWitchCharacter> PlayerWitch;

    int32 CurrentCombo = 0;
    float ComboTimer = 0.0f;
    float ComboTimeout = 2.0f;
};