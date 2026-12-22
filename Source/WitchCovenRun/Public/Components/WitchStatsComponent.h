#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WitchStatsComponent.generated.h"

USTRUCT(BlueprintType)
struct FWitchBaseStats
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
    float MaxHealth = 100.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
    float MoveSpeed = 800.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
    float DashSpeed = 3000.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
    float DashDuration = 0.3f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
    float DashCooldown = 1.5f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
    float CoinMultiplier = 1.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
    float ScoreMultiplier = 1.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
    int32 MaxLives = 3;
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WITCHCOVENRUN_API UWitchStatsComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UWitchStatsComponent();

    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category = "Stats")
    void ApplyLevelUpBonuses(int32 Level);

    UFUNCTION(BlueprintCallable, Category = "Stats")
    void ApplyBroomBonus(int32 BroomIndex);

    UFUNCTION(BlueprintCallable, Category = "Stats")
    void ApplyCoatBonus(int32 CoatIndex);

    UFUNCTION(BlueprintCallable, Category = "Stats")
    void ApplyHatBonus(int32 HatIndex);

    UFUNCTION(BlueprintPure, Category = "Stats")
    FWitchBaseStats GetCurrentStats() const { return CurrentStats; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    float GetMoveSpeed() const { return CurrentStats.MoveSpeed; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    float GetDashSpeed() const { return CurrentStats.DashSpeed; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    float GetCoinMultiplier() const { return CurrentStats.CoinMultiplier; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    float GetScoreMultiplier() const { return CurrentStats.ScoreMultiplier; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    int32 GetMaxLives() const { return CurrentStats.MaxLives; }

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    FWitchBaseStats BaseStats;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
    FWitchBaseStats CurrentStats;
};