#include "Gameplay/WitchGameMode.h"
#include "Character/WitchCharacter.h"
#include "Gameplay/LevelGenerator.h"
#include "UI/WitchHUD.h"
#include "UI/WitchPauseMenu.h"
#include "UI/WitchGameOverMenu.h"
#include "UI/WitchShopMenu.h"
#include "Systems/WitchSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

AWitchGameMode::AWitchGameMode()
{
    PrimaryActorTick.bCanEverTick = true;

    DefaultPawnClass = AWitchCharacter::StaticClass();
    HUDClass = UWitchHUD::StaticClass();

    GameSpeed = 1.0f;
    BaseObstacleSpeed = 800.0f;
    MaxObstacleSpeed = 2000.0f;
    SpeedIncreaseRate = 50.0f;
}

void AWitchGameMode::BeginPlay()
{
    Super::BeginPlay();

    LoadSaveData();
    SpawnPlayer();
    SpawnLevelGenerator();

    // Initialize HUD
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
    {
        if (GameHUD)
        {
            GameHUD->Initialize(this);
        }
    }
}

void AWitchGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bGameStarted && !bIsPaused)
    {
        UpdateGameSpeed(DeltaTime);

        if (PlayerWitch)
        {
            DistanceTraveled += PlayerWitch->GetCurrentSpeed() * DeltaTime;

            // Add score based on distance
            int32 ScoreGain = FMath::FloorToInt(PlayerWitch->GetCurrentSpeed() * DeltaTime * 0.1f);
            if (ScoreGain > 0)
            {
                AddScore(ScoreGain);
            }
        }
    }
}

void AWitchGameMode::StartGame()
{
    bGameStarted = true;
    CurrentScore = 0;
    GameSpeed = 1.0f;

    if (PlayerWitch)
    {
        PlayerWitch->RestartRun();
    }

    if (LevelGenerator)
    {
        LevelGenerator->StartGenerating();
    }

    if (GameHUD)
    {
        GameHUD->ShowGameUI();
    }
}

void AWitchGameMode::RestartGame()
{
    CurrentScore = 0;
    GameSpeed = 1.0f;
    DistanceTraveled = 0.0f;
    bGameStarted = true;
    bIsPaused = false;

    if (PlayerWitch)
    {
        PlayerWitch->RestartRun();
    }

    if (LevelGenerator)
    {
        LevelGenerator->ResetGenerator();
        LevelGenerator->StartGenerating();
    }

    if (GameHUD)
    {
        GameHUD->ShowGameUI();
        GameHUD->UpdateScore(0);
        GameHUD->UpdateCoins(TotalCoins);
    }

    if (GameOverMenu)
    {
        GameOverMenu->RemoveFromParent();
        GameOverMenu = nullptr;
    }
}

void AWitchGameMode::PauseGame()
{
    if (bIsPaused) return;

    bIsPaused = true;
    UGameplayStatics::SetGamePaused(this, true);

    if (PauseMenuClass && !PauseMenu)
    {
        PauseMenu = CreateWidget<UWitchPauseMenu>(GetWorld(), PauseMenuClass);
        if (PauseMenu)
        {
            PauseMenu->AddToViewport();
            PauseMenu->Initialize(this);
        }
    }
}

void AWitchGameMode::ResumeGame()
{
    if (!bIsPaused) return;

    bIsPaused = false;
    UGameplayStatics::SetGamePaused(this, false);

    if (PauseMenu)
    {
        PauseMenu->RemoveFromParent();
        PauseMenu = nullptr;
    }
}

void AWitchGameMode::TogglePause()
{
    if (bIsPaused)
    {
        ResumeGame();
    }
    else
    {
        PauseGame();
    }
}

void AWitchGameMode::ShowGameOverMenu()
{
    bGameStarted = false;
    bIsPaused = true;
    UGameplayStatics::SetGamePaused(this, true);

    // Save high score
    if (CurrentScore > HighScore)
    {
        HighScore = CurrentScore;
        SaveGameData();
    }

    if (GameOverMenuClass && !GameOverMenu)
    {
        GameOverMenu = CreateWidget<UWitchGameOverMenu>(GetWorld(), GameOverMenuClass);
        if (GameOverMenu)
        {
            GameOverMenu->AddToViewport();
            GameOverMenu->Initialize(this, CurrentScore, HighScore, TotalCoins);
        }
    }
}

void AWitchGameMode::ShowShopMenu()
{
    if (ShopMenuClass && !ShopMenu)
    {
        ShopMenu = CreateWidget<UWitchShopMenu>(GetWorld(), ShopMenuClass);
        if (ShopMenu)
        {
            ShopMenu->AddToViewport();
            ShopMenu->Initialize(this, TotalCoins);
        }
    }
}

void AWitchGameMode::AddScore(int32 Points)
{
    CurrentScore += Points;

    if (GameHUD)
    {
        GameHUD->UpdateScore(CurrentScore);
    }
}

void AWitchGameMode::AddCoins(int32 Amount)
{
    TotalCoins += Amount;
    SaveGameData();

    if (GameHUD)
    {
        GameHUD->UpdateCoins(TotalCoins);
    }
}

void AWitchGameMode::IncreaseDifficulty()
{
    GameSpeed = FMath::Min(GameSpeed + 0.1f, MaxObstacleSpeed / BaseObstacleSpeed);

    if (LevelGenerator)
    {
        LevelGenerator->SetObstacleSpeed(BaseObstacleSpeed * GameSpeed);
    }
}

void AWitchGameMode::UpdateGameSpeed(float DeltaTime)
{
    // Gradually increase speed
    float TargetSpeed = 1.0f + (DistanceTraveled / 10000.0f) * 0.5f;
    TargetSpeed = FMath::Clamp(TargetSpeed, 1.0f, MaxObstacleSpeed / BaseObstacleSpeed);
    GameSpeed = FMath::FInterpTo(GameSpeed, TargetSpeed, DeltaTime, 0.1f);

    if (LevelGenerator)
    {
        LevelGenerator->SetObstacleSpeed(BaseObstacleSpeed * GameSpeed);
    }
}

void AWitchGameMode::SpawnPlayer()
{
    if (WitchCharacterClass)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

        PlayerWitch = GetWorld()->SpawnActor<AWitchCharacter>(WitchCharacterClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
    }
}

void AWitchGameMode::SpawnLevelGenerator()
{
    if (LevelGeneratorClass)
    {
        FActorSpawnParameters SpawnParams;
        LevelGenerator = GetWorld()->SpawnActor<ALevelGenerator>(LevelGeneratorClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
        if (LevelGenerator)
        {
            LevelGenerator->Initialize(this);
        }
    }
}

void AWitchGameMode::LoadSaveData()
{
    UWitchSaveGame* SaveGame = Cast<UWitchSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("WitchCovenSave"), 0));
    if (SaveGame)
    {
        TotalCoins = SaveGame->TotalCoins;
        HighScore = SaveGame->HighScore;
    }
}

void AWitchGameMode::SaveGameData()
{
    UWitchSaveGame* SaveGame = Cast<UWitchSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("WitchCovenSave"), 0));
    if (!SaveGame)
    {
        SaveGame = Cast<UWitchSaveGame>(UGameplayStatics::CreateSaveGameObject(UWitchSaveGame::StaticClass()));
    }

    if (SaveGame)
    {
        SaveGame->TotalCoins = TotalCoins;
        SaveGame->HighScore = HighScore;
        UGameplayStatics::SaveGameToSlot(SaveGame, TEXT("WitchCovenSave"), 0);
    }
}