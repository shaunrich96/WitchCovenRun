#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Character/WitchCharacter.h"
#include "WitchSaveGame.generated.h"

USTRUCT(BlueprintType)
struct FCustomizationItem
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Customization")
    int32 ItemID = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Customization")
    FString ItemName;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Customization")
    int32 Cost = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Customization")
    bool bIsUnlocked = false;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Customization")
    ECustomizationCategory Category = ECustomizationCategory::Broom;
};

UENUM(BlueprintType)
enum class ECustomizationCategory : uint8
{
    Broom,
    Coat,
    Hat
};

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API UWitchSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UWitchSaveGame();

    // Game progress
    UPROPERTY(BlueprintReadWrite, Category = "SaveData")
    int32 HighScore = 0;

    UPROPERTY(BlueprintReadWrite, Category = "SaveData")
    int32 TotalCoins = 0;

    UPROPERTY(BlueprintReadWrite, Category = "SaveData")
    int32 TotalDistance = 0;

    UPROPERTY(BlueprintReadWrite, Category = "SaveData")
    int32 RunsCompleted = 0;

    UPROPERTY(BlueprintReadWrite, Category = "SaveData")
    float BestRunTime = 0.0f;

    // Customization
    UPROPERTY(BlueprintReadWrite, Category = "Customization")
    FCustomizationData CurrentCustomization;

    UPROPERTY(BlueprintReadWrite, Category = "Customization")
    TArray<FCustomizationItem> UnlockedBroooms;

    UPROPERTY(BlueprintReadWrite, Category = "Customization")
    TArray<FCustomizationItem> UnlockedCoats;

    UPROPERTY(BlueprintReadWrite, Category = "Customization")
    TArray<FCustomizationItem> UnlockedHats;

    // Statistics
    UPROPERTY(BlueprintReadWrite, Category = "Statistics")
    int32 TotalObstaclesDodged = 0;

    UPROPERTY(BlueprintReadWrite, Category = "Statistics")
    int32 TotalCoinsCollected = 0;

    UPROPERTY(BlueprintReadWrite, Category = "Statistics")
    int32 TotalPowerupsCollected = 0;

    UPROPERTY(BlueprintReadWrite, Category = "Statistics")
    TMap<FString, int32> ObstacleHitCounts;

    // Settings
    UPROPERTY(BlueprintReadWrite, Category = "Settings")
    float MusicVolume = 1.0f;

    UPROPERTY(BlueprintReadWrite, Category = "Settings")
    float SFXVolume = 1.0f;

    UPROPERTY(BlueprintReadWrite, Category = "Settings")
    bool bVibrationEnabled = true;

    UPROPERTY(BlueprintReadWrite, Category = "Settings")
    bool bAutoDashEnabled = false;

    // First run
    UPROPERTY(BlueprintReadWrite, Category = "SaveData")
    bool bHasCompletedTutorial = false;
};