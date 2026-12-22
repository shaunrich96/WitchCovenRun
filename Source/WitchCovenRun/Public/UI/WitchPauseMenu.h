#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WitchPauseMenu.generated.h"

class UButton;
class UTextBlock;
class AWitchGameMode;

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API UWitchPauseMenu : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    UFUNCTION(BlueprintCallable, Category = "Menu")
    void Initialize(AWitchGameMode* InGameMode);

protected:
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> ResumeButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> RestartButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> ShopButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> QuitButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> HighScoreText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> CurrentScoreText;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Menu")
    TObjectPtr<AWitchGameMode> GameMode;

    UFUNCTION()
    void OnResumeClicked();

    UFUNCTION()
    void OnRestartClicked();

    UFUNCTION()
    void OnShopClicked();

    UFUNCTION()
    void OnQuitClicked();
};