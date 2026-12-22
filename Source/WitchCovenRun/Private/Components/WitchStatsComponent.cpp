#include "Components/WitchStatsComponent.h"

UWitchStatsComponent::UWitchStatsComponent()
{
    PrimaryComponentTick.bCanEverTick = false;

    BaseStats.MaxHealth = 100.0f;
    BaseStats.MoveSpeed = 800.0f;
    BaseStats.DashSpeed = 3000.0f;
    BaseStats.DashDuration = 0.3f;
    BaseStats.DashCooldown = 1.5f;
    BaseStats.CoinMultiplier = 1.0f;
    BaseStats.ScoreMultiplier = 1.0f;
    BaseStats.MaxLives = 3;

    CurrentStats = BaseStats;
}

void UWitchStatsComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentStats = BaseStats;
}

void UWitchStatsComponent::ApplyLevelUpBonuses(int32 Level)
{
    CurrentStats.MaxHealth += Level * 10.0f;
    CurrentStats.MoveSpeed += Level * 20.0f;
    CurrentStats.CoinMultiplier += Level * 0.05f;
    CurrentStats.ScoreMultiplier += Level * 0.02f;
}

void UWitchStatsComponent::ApplyBroomBonus(int32 BroomIndex)
{
    switch (BroomIndex)
    {
        case 0: // Default broom
            break;
        case 1: // Swift Broom
            CurrentStats.MoveSpeed *= 1.15f;
            CurrentStats.DashCooldown *= 0.9f;
            break;
        case 2: // Golden Broom
            CurrentStats.CoinMultiplier *= 1.25f;
            CurrentStats.ScoreMultiplier *= 1.1f;
            break;
        case 3: // Phantom Broom
            CurrentStats.DashDuration *= 1.5f;
            CurrentStats.DashSpeed *= 1.2f;
            break;
        case 4: // Starfall Broom
            CurrentStats.MoveSpeed *= 1.1f;
            CurrentStats.CoinMultiplier *= 1.15f;
            CurrentStats.ScoreMultiplier *= 1.15f;
            break;
    }
}

void UWitchStatsComponent::ApplyCoatBonus(int32 CoatIndex)
{
    switch (CoatIndex)
    {
        case 0: // Default coat
            break;
        case 1: // Warm Cloak
            CurrentStats.MaxHealth *= 1.2f;
            break;
        case 2: // Feather Cloak
            CurrentStats.DashCooldown *= 0.8f;
            CurrentStats.DashDuration *= 1.2f;
            break;
        case 3: // Lucky Coat
            CurrentStats.CoinMultiplier *= 1.3f;
            break;
        case 4: // Mystic Robe
            CurrentStats.MaxHealth *= 1.1f;
            CurrentStats.MoveSpeed *= 1.05f;
            CurrentStats.CoinMultiplier *= 1.1f;
            break;
    }
}

void UWitchStatsComponent::ApplyHatBonus(int32 HatIndex)
{
    switch (HatIndex)
    {
        case 0: // Default hat
            break;
        case 1: // Wide Brim Hat
            CurrentStats.ScoreMultiplier *= 1.2f;
            break;
        case 2: // Pointy Hat
            CurrentStats.DashSpeed *= 1.15f;
            break;
        case 3: // Cat Ear Hat
            CurrentStats.CoinMultiplier *= 1.2f;
            break;
        case 4: // Crown of Stars
            CurrentStats.MaxHealth *= 1.15f;
            CurrentStats.MoveSpeed *= 1.1f;
            CurrentStats.ScoreMultiplier *= 1.15f;
            break;
    }
}