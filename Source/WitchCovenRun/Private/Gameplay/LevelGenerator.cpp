#include "Gameplay/LevelGenerator.h"
#include "Gameplay/WitchGameMode.h"
#include "Character/WitchCharacter.h"
#include "Obstacles/ObstacleBase.h"
#include "Obstacles/CastleTowerObstacle.h"
#include "Obstacles/ScarecrowObstacle.h"
#include "Obstacles/JackOLanternObstacle.h"
#include "Obstacles/BlackCatObstacle.h"
#include "Obstacles/FlyingOwlObstacle.h"
#include "Obstacles/JumpingToadObstacle.h"
#include "Gameplay/CoinPickup.h"
#include "Gameplay/PowerupPickup.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

ALevelGenerator::ALevelGenerator()
{
    PrimaryActorTick.bCanEverTick = true;

    CurrentObstacleSpeed = 800.0f;
    SpawnAheadDistance = 3000.0f;
    DespawnBehindDistance = 2000.0f;
    ThemeChangeDistance = 5000.0f;
    NextThemeChangeDistance = 5000.0f;
    MaxActiveObstacles = 20;
    MaxActivePickups = 30;
}

void ALevelGenerator::BeginPlay()
{
    Super::BeginPlay();

    // Initialize default themes if empty
    if (Themes.Num() == 0)
    {
        InitializeDefaultThemes();
    }
}

void ALevelGenerator::InitializeDefaultThemes()
{
    Themes.SetNum(6);

    // Spooky Forest
    Themes[0].Theme = EEnvironmentTheme::SpookyForest;
    Themes[0].BackgroundColor = FLinearColor(0.1f, 0.15f, 0.1f, 1.0f);
    Themes[0].CoinSpawnChance = 0.3f;
    Themes[0].PowerupSpawnChance = 0.05f;

    // Haunted Castle
    Themes[1].Theme = EEnvironmentTheme::HauntedCastle;
    Themes[1].BackgroundColor = FLinearColor(0.15f, 0.1f, 0.15f, 1.0f);
    Themes[1].CoinSpawnChance = 0.25f;
    Themes[1].PowerupSpawnChance = 0.08f;

    // Pumpkin Patch
    Themes[2].Theme = EEnvironmentTheme::PumpkinPatch;
    Themes[2].BackgroundColor = FLinearColor(0.3f, 0.15f, 0.05f, 1.0f);
    Themes[2].CoinSpawnChance = 0.4f;
    Themes[2].PowerupSpawnChance = 0.05f;

    // Witch Village
    Themes[3].Theme = EEnvironmentTheme::WitchVillage;
    Themes[3].BackgroundColor = FLinearColor(0.2f, 0.1f, 0.2f, 1.0f);
    Themes[3].CoinSpawnChance = 0.35f;
    Themes[3].PowerupSpawnChance = 0.1f;

    // Graveyard
    Themes[4].Theme = EEnvironmentTheme::Graveyard;
    Themes[4].BackgroundColor = FLinearColor(0.1f, 0.1f, 0.1f, 1.0f);
    Themes[4].CoinSpawnChance = 0.2f;
    Themes[4].PowerupSpawnChance = 0.07f;

    // Coven Grounds
    Themes[5].Theme = EEnvironmentTheme::CovenGrounds;
    Themes[5].BackgroundColor = FLinearColor(0.3f, 0.1f, 0.3f, 1.0f);
    Themes[5].CoinSpawnChance = 0.5f;
    Themes[5].PowerupSpawnChance = 0.15f;

    // Note: Obstacle pools would be configured in Blueprint
}

void ALevelGenerator::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bIsGenerating || !GameMode || !GameMode->GetPlayerWitch()) return;

    AWitchCharacter* Witch = GameMode->GetPlayerWitch();
    float PlayerX = Witch->GetActorLocation().X;

    // Check if we need to spawn more
    if (PlayerX + SpawnAheadDistance > LastSpawnX)
    {
        SpawnNextSegment();
    }

    // Check for theme change
    if (PlayerX >= NextThemeChangeDistance)
    {
        ChangeThemeRandom();
    }

    // Cleanup behind player
    CleanupBehindPlayer();
}

void ALevelGenerator::Initialize(AWitchGameMode* InGameMode)
{
    GameMode = InGameMode;
    LastSpawnX = 0.0f;
    CurrentTheme = EEnvironmentTheme::SpookyForest;
    NextThemeChangeDistance = ThemeChangeDistance;
}

void ALevelGenerator::StartGenerating()
{
    bIsGenerating = true;

    // Spawn initial segments
    for (int32 i = 0; i < 5; ++i)
    {
        SpawnNextSegment();
    }
}

void ALevelGenerator::StopGenerating()
{
    bIsGenerating = false;
}

void ALevelGenerator::ResetGenerator()
{
    // Destroy all active actors
    for (AActor* Actor : ActiveObstacles)
    {
        if (Actor && Actor->IsValidLowLevel())
        {
            Actor->Destroy();
        }
    }
    for (AActor* Actor : ActivePickups)
    {
        if (Actor && Actor->IsValidLowLevel())
        {
            Actor->Destroy();
        }
    }

    ActiveObstacles.Empty();
    ActivePickups.Empty();
    LastSpawnX = 0.0f;
    CurrentTheme = EEnvironmentTheme::SpookyForest;
    NextThemeChangeDistance = ThemeChangeDistance;
    CurrentObstacleSpeed = 800.0f;
}

void ALevelGenerator::SetObstacleSpeed(float InSpeed)
{
    CurrentObstacleSpeed = InSpeed;

    // Update existing obstacles
    for (AActor* Actor : ActiveObstacles)
    {
        if (AObstacleBase* Obstacle = Cast<AObstacleBase>(Actor))
        {
            Obstacle->SetObstacleSpeed(CurrentObstacleSpeed);
        }
    }
    for (AActor* Actor : ActivePickups)
    {
        if (ACoinPickup* Coin = Cast<ACoinPickup>(Actor))
        {
            Coin->Initialize(Coin->CoinValue, CurrentObstacleSpeed);
        }
        else if (APowerupPickup* Powerup = Cast<APowerupPickup>(Actor))
        {
            Powerup->Initialize(Powerup->PowerupType, CurrentObstacleSpeed);
        }
    }
}

void ALevelGenerator::ChangeTheme(EEnvironmentTheme NewTheme)
{
    CurrentTheme = NewTheme;
    // Update visual theme (background, etc.) - would be handled by GameMode or separate system
}

void ALevelGenerator::ChangeThemeRandom()
{
    EEnvironmentTheme NewTheme = static_cast<EEnvironmentTheme>(FMath::RandRange(0, Themes.Num() - 1));
    while (NewTheme == CurrentTheme && Themes.Num() > 1)
    {
        NewTheme = static_cast<EEnvironmentTheme>(FMath::RandRange(0, Themes.Num() - 1));
    }

    ChangeTheme(NewTheme);
    NextThemeChangeDistance += ThemeChangeDistance + FMath::FRandRange(-1000.0f, 1000.0f);
}

void ALevelGenerator::ForceSpawnObstacle(TSubclassOf<AObstacleBase> ObstacleClass, FVector Location)
{
    if (!ObstacleClass) return;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    AObstacleBase* Obstacle = GetWorld()->SpawnActor<AObstacleBase>(ObstacleClass, Location, FRotator::ZeroRotator, SpawnParams);
    if (Obstacle)
    {
        Obstacle->Initialize(Obstacle->GetObstacleType(), CurrentObstacleSpeed);
        ActiveObstacles.Add(Obstacle);
    }
}

void ALevelGenerator::SpawnNextSegment()
{
    float SegmentLength = FMath::FRandRange(800.0f, 1500.0f);
    float SegmentStartX = LastSpawnX;

    // Spawn obstacle group
    SpawnObstacleGroup();

    // Spawn coins
    SpawnCoins(FVector(SegmentStartX, 0, 0), SegmentLength);

    // Chance for powerup
    if (FMath::FRand() < 0.1f)
    {
        FVector PowerupLoc = FVector(
            SegmentStartX + FMath::FRandRange(200.0f, SegmentLength - 200.0f),
            FMath::FRandRange(-400.0f, 400.0f),
            FMath::FRandRange(-300.0f, 300.0f)
        );
        SpawnPowerup(PowerupLoc);
    }

    LastSpawnX += SegmentLength;
}

void ALevelGenerator::SpawnObstacleGroup()
{
    FEnvironmentThemeData* ThemeData = GetCurrentThemeData();
    if (!ThemeData || ThemeData->ObstaclePool.Num() == 0) return;

    // Select obstacle type based on weights
    TSubclassOf<AObstacleBase> ObstacleClass = SelectRandomObstacle();
    if (!ObstacleClass) return;

    FObstacleSpawnData* SpawnData = nullptr;
    for (FObstacleSpawnData& Data : ThemeData->ObstaclePool)
    {
        if (Data.ObstacleClass == ObstacleClass)
        {
            SpawnData = &Data;
            break;
        }
    }

    int32 GroupSize = 1;
    float MinGap = 300.0f;
    float MaxGap = 800.0f;

    if (SpawnData)
    {
        GroupSize = FMath::RandRange(SpawnData->MinGroupSize, SpawnData->MaxGroupSize);
        MinGap = SpawnData->MinGap;
        MaxGap = SpawnData->MaxGap;
    }

    FVector StartLoc = GetRandomSpawnHeight();
    StartLoc.X = LastSpawnX + FMath::FRandRange(200.0f, 500.0f);

    for (int32 i = 0; i < GroupSize; ++i)
    {
        FVector SpawnLoc = StartLoc;
        SpawnLoc.X += i * FMath::FRandRange(MinGap, MaxGap);
        SpawnLoc.Y += FMath::FRandRange(-100.0f, 100.0f);

        ForceSpawnObstacle(ObstacleClass, SpawnLoc);
    }
}

void ALevelGenerator::SpawnCoins(FVector StartLocation, float SegmentLength)
{
    if (!CoinPickupClass) return;

    FEnvironmentThemeData* ThemeData = GetCurrentThemeData();
    float CoinChance = ThemeData ? ThemeData->CoinSpawnChance : 0.3f;

    int32 NumCoins = FMath::RandRange(3, 8);
    float CoinSpacing = SegmentLength / (NumCoins + 1);

    for (int32 i = 0; i < NumCoins; ++i)
    {
        if (FMath::FRand() > CoinChance) continue;

        FVector CoinLoc = StartLocation;
        CoinLoc.X += (i + 1) * CoinSpacing + FMath::FRandRange(-50.0f, 50.0f);
        CoinLoc.Y = FMath::FRandRange(-300.0f, 300.0f);
        CoinLoc.Z = FMath::FRandRange(-200.0f, 200.0f);

        FActorSpawnParameters SpawnParams;
        ACoinPickup* Coin = GetWorld()->SpawnActor<ACoinPickup>(CoinPickupClass, CoinLoc, FRotator::ZeroRotator, SpawnParams);
        if (Coin)
        {
            Coin->Initialize(1, CurrentObstacleSpeed);
            ActivePickups.Add(Coin);
        }
    }
}

void ALevelGenerator::SpawnPowerup(FVector Location)
{
    if (!PowerupPickupClass) return;

    FEnvironmentThemeData* ThemeData = GetCurrentThemeData();
    float PowerupChance = ThemeData ? ThemeData->PowerupSpawnChance : 0.05f;

    if (FMath::FRand() > PowerupChance) return;

    FActorSpawnParameters SpawnParams;
    APowerupPickup* Powerup = GetWorld()->SpawnActor<APowerupPickup>(PowerupPickupClass, Location, FRotator::ZeroRotator, SpawnParams);
    if (Powerup)
    {
        EPowerupPickup::EPowerupType RandomType = static_cast<EPowerupPickup::EPowerupType>(FMath::RandRange(0, 4));
        Powerup->Initialize(RandomType, CurrentObstacleSpeed);
        ActivePickups.Add(Powerup);
    }
}

void ALevelGenerator::CleanupBehindPlayer()
{
    if (!GameMode || !GameMode->GetPlayerWitch()) return;

    float PlayerX = GameMode->GetPlayerWitch()->GetActorLocation().X;
    float DespawnX = PlayerX - DespawnBehindDistance;

    // Cleanup obstacles
    for (int32 i = ActiveObstacles.Num() - 1; i >= 0; --i)
    {
        AActor* Actor = ActiveObstacles[i];
        if (Actor && Actor->GetActorLocation().X < DespawnX)
        {
            Actor->Destroy();
            ActiveObstacles.RemoveAt(i);
        }
    }

    // Cleanup pickups
    for (int32 i = ActivePickups.Num() - 1; i >= 0; --i)
    {
        AActor* Actor = ActivePickups[i];
        if (Actor && Actor->GetActorLocation().X < DespawnX)
        {
            Actor->Destroy();
            ActivePickups.RemoveAt(i);
        }
    }
}

FEnvironmentThemeData* ALevelGenerator::GetCurrentThemeData()
{
    for (FEnvironmentThemeData& Theme : Themes)
    {
        if (Theme.Theme == CurrentTheme)
        {
            return &Theme;
        }
    }
    return nullptr;
}

TSubclassOf<AObstacleBase> ALevelGenerator::SelectRandomObstacle()
{
    FEnvironmentThemeData* ThemeData = GetCurrentThemeData();
    if (!ThemeData || ThemeData->ObstaclePool.Num() == 0) return nullptr;

    // Weighted random selection
    float TotalWeight = 0.0f;
    for (const FObstacleSpawnData& Data : ThemeData->ObstaclePool)
    {
        TotalWeight += Data.SpawnWeight;
    }

    float RandomValue = FMath::FRandRange(0.0f, TotalWeight);
    float AccumulatedWeight = 0.0f;

    for (const FObstacleSpawnData& Data : ThemeData->ObstaclePool)
    {
        AccumulatedWeight += Data.SpawnWeight;
        if (RandomValue <= AccumulatedWeight)
        {
            return Data.ObstacleClass;
        }
    }

    return ThemeData->ObstaclePool[0].ObstacleClass;
}

FVector ALevelGenerator::GetRandomSpawnHeight()
{
    // Random height within playable bounds
    float Height = FMath::FRandRange(-300.0f, 300.0f);
    return FVector(0.0f, 0.0f, Height);
}