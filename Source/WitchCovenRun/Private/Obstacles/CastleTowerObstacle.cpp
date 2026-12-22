#include "Obstacles/CastleTowerObstacle.h"
#include "Components/ArrowComponent.h"
#include "PaperFlipbookComponent.h"
#include "Character/WitchCharacter.h"

ACastleTowerObstacle::ACastleTowerObstacle()
{
    TopMarker = CreateDefaultSubobject<UArrowComponent>(TEXT("TopMarker"));
    TopMarker->SetupAttachment(RootComponent);
    TopMarker->SetRelativeLocation(FVector(0.0f, 0.0f, 256.0f));

    ObstacleType = EObstacleType::CastleTower;
    BaseDamage = 2.0f;
    bMovesVertically = false;
}

void ACastleTowerObstacle::BeginPlay()
{
    Super::BeginPlay();

    // Randomly determine if this tower has a gap
    bHasGap = FMath::RandBool() && TowerSegments >= 3;

    if (bHasGap)
    {
        GapPosition = FMath::FRandRange(0.2f, 0.8f);
        GapSize = FMath::FRandRange(150.0f, 250.0f);
    }

    // Set tower height
    SetTowerHeight(TowerSegments);
}

void ACastleTowerObstacle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ACastleTowerObstacle::SetTowerHeight(int32 Height)
{
    TowerSegments = FMath::Clamp(Height, 2, 6);

    // Adjust collision box based on height
    float TowerHeight = TowerSegments * 64.0f;
    CollisionBox->SetBoxExtent(FVector(64.0f, 64.0f, TowerHeight * 0.5f));

    // Position top marker
    if (TopMarker)
    {
        TopMarker->SetRelativeLocation(FVector(0.0f, 0.0f, TowerHeight));
    }
}