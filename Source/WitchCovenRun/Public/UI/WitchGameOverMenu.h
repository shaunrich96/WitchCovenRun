#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WitchGameOverMenu.generated.h"

class UButton;
class UTextBlock;
class UImage;
class AWitchGameMode;

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API UWitchGameOverMenu : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    UFUNCTION(BlueprintCallable, Category = "Menu")
    void Initialize(AWitchGameMode* InGameMode, int32 FinalScore, int32 HighScore, int32 TotalCoins);

protected:
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> RestartButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> ShopButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> MainMenuButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> FinalScoreText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> HighScoreText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> CoinsEarnedText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> DistanceText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> NewHighScoreImage;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UWidgetAnimation> ScoreCountAnim;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UWidgetAnimation> NewHighScoreAnim;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Menu")
    TObjectPtr<AWitchGameMode> GameMode;

    int32 FinalScore = 0;
    int32 HighScore = 0;
    int32 CoinsEarned = 0;

    UFUNCTION()
    void OnRestartClicked();

    UFUNCTION()
    void OnShopClicked();

    UFUNCTION()
    void OnMainMenuClicked();
};