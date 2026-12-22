#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelGenerator.generated.h"

class AWitchGameMode;
class AObstacleBase;
class ACoinPickup;
class APowerupPickup;
class UDataTable;

UENUM(BlueprintType)
enum class EEnvironmentTheme : uint8
{
    SpookyForest,
    HauntedCastle,
    PumpkinPatch,
    WitchVillage,
    Graveyard,
    CovenGrounds
};

USTRUCT(BlueprintType)
struct FObstacleSpawnData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Spawning")
    TSubclassOf<AObstacleBase> ObstacleClass;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Spawning")
    float SpawnWeight = 1.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Spawning")
    float MinGap = 300.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Spawning")
    float MaxGap = 800.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Spawning")
    int32 MinGroupSize = 1;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Spawning")
    int32 MaxGroupSize = 3;
};

USTRUCT(BlueprintType)
struct FEnvironmentThemeData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Theme")
    EEnvironmentTheme Theme = EEnvironmentTheme::SpookyForest;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Theme")
    TArray<FObstacleSpawnData> ObstaclePool;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Theme")
    float CoinSpawnChance = 0.3f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Theme")
    float PowerupSpawnChance = 0.05f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Theme")
    FLinearColor BackgroundColor = FLinearColor::White;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Theme")
    TObjectPtr<UDataTable> BackgroundLayers;
};

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API ALevelGenerator : public AActor
{
    GENERATED_BODY()

public:
    ALevelGenerator();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Generation")
    void Initialize(AWitchGameMode* InGameMode);

    UFUNCTION(BlueprintCallable, Category = "Generation")
    void StartGenerating();

    UFUNCTION(BlueprintCallable, Category = "Generation")
    void StopGenerating();

    UFUNCTION(BlueprintCallable, Category = "Generation")
    void ResetGenerator();

    UFUNCTION(BlueprintCallable, Category = "Generation")
    void SetObstacleSpeed(float InSpeed);

    UFUNCTION(BlueprintCallable, Category = "Generation")
    void ChangeTheme(EEnvironmentTheme NewTheme);

    UFUNCTION(BlueprintCallable, Category = "Generation")
    void ForceSpawnObstacle(TSubclassOf<AObstacleBase> ObstacleClass, FVector Location);

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
    TArray<FEnvironmentThemeData> Themes;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generation")
    EEnvironmentTheme CurrentTheme = EEnvironmentTheme::SpookyForest;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generation")
    TObjectPtr<AWitchGameMode> GameMode;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generation")
    float CurrentObstacleSpeed = 800.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generation")
    float LastSpawnX = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generation")
    float SpawnAheadDistance = 3000.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generation")
    float DespawnBehindDistance = 2000.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generation")
    bool bIsGenerating = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generation")
    float ThemeChangeDistance = 5000.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generation")
    float NextThemeChangeDistance = 5000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
    TSubclassOf<ACoinPickup> CoinPickupClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
    TSubclassOf<APowerupPickup> PowerupPickupClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
    int32 MaxActiveObstacles = 20;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
    int32 MaxActivePickups = 30;

    TArray<TObjectPtr<AActor>> ActiveObstacles;
    TArray<TObjectPtr<AActor>> ActivePickups;

    void SpawnNextSegment();
    void SpawnObstacleGroup();
    void SpawnCoins(FVector StartLocation, float SegmentLength);
    void SpawnPowerup(FVector Location);
    void CleanupBehindPlayer();
    FEnvironmentThemeData* GetCurrentThemeData();
    TSubclassOf<AObstacleBase> SelectRandomObstacle();
    FVector GetRandomSpawnHeight();
};