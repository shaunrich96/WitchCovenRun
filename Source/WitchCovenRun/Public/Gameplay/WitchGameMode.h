#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WitchCharacter.h"
#include "WitchGameMode.generated.h"

class UWitchHUD;
class UWitchPauseMenu;
class UWitchGameOverMenu;
class UWitchShopMenu;
class ALevelGenerator;
class AWitchCharacter;

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API AWitchGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AWitchGameMode();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void StartGame();

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void RestartGame();

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void PauseGame();

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void ResumeGame();

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void TogglePause();

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void ShowGameOverMenu();

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void ShowShopMenu();

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void AddScore(int32 Points);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void AddCoins(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void IncreaseDifficulty();

    UFUNCTION(BlueprintPure, Category = "Gameplay")
    bool IsGamePaused() const { return bIsPaused; }

    UFUNCTION(BlueprintPure, Category = "Gameplay")
    int32 GetCurrentScore() const { return CurrentScore; }

    UFUNCTION(BlueprintPure, Category = "Gameplay")
    int32 GetTotalCoins() const { return TotalCoins; }

    UFUNCTION(BlueprintPure, Category = "Gameplay")
    float GetGameSpeed() const { return GameSpeed; }

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay")
    TSubclassOf<AWitchCharacter> WitchCharacterClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay")
    TSubclassOf<UWitchHUD> HUDClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<UWitchPauseMenu> PauseMenuClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<UWitchGameOverMenu> GameOverMenuClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<UWitchShopMenu> ShopMenuClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay")
    TSubclassOf<ALevelGenerator> LevelGeneratorClass;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    TObjectPtr<AWitchCharacter> PlayerWitch;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    TObjectPtr<ALevelGenerator> LevelGenerator;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
    TObjectPtr<UWitchHUD> GameHUD;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
    TObjectPtr<UWitchPauseMenu> PauseMenu;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
    TObjectPtr<UWitchGameOverMenu> GameOverMenu;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
    TObjectPtr<UWitchShopMenu> ShopMenu;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    int32 CurrentScore = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    int32 TotalCoins = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    int32 HighScore = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    float GameSpeed = 1.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    float BaseObstacleSpeed = 800.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    float MaxObstacleSpeed = 2000.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    float SpeedIncreaseRate = 50.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    bool bIsPaused = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    bool bGameStarted = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    float DistanceTraveled = 0.0f;

    void UpdateGameSpeed(float DeltaTime);
    void SpawnPlayer();
    void LoadSaveData();
    void SaveGameData();
};