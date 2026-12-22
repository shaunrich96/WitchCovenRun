#include "Obstacles/ScarecrowObstacle.h"
#include "Character/WitchCharacter.h"

AScarecrowObstacle::AScarecrowObstacle()
{
    ObstacleType = EObstacleType::Scarecrow;
    BaseDamage = 1.0f;
    bMovesVertically = true;
    VerticalAmplitude = SwayAmplitude;
    VerticalFrequency = SwayFrequency;
}

void AScarecrowObstacle::BeginPlay()
{
    Super::BeginPlay();
    SwayPhase = FMath::FRandRange(0.0f, 2.0f * PI);
}

void AScarecrowObstacle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Add subtle rotation sway
    if (ObstacleFlipbook)
    {
        float SwayAngle = FMath::Sin(LifeTime * SwayFrequency * 2.0f * PI + SwayPhase) * 5.0f;
        FRotator Rot = ObstacleFlipbook->GetRelativeRotation();
        Rot.Z = SwayAngle;
        ObstacleFlipbook->SetRelativeRotation(Rot);
    }
}

void AScarecrowObstacle::UpdateMovement(float DeltaTime)
{
    Super::UpdateMovement(DeltaTime);

    // Additional horizontal sway
    FVector Location = GetActorLocation();
    Location.Y += FMath::Sin(LifeTime * SwayFrequency * 2.0f * PI + SwayPhase) * 10.0f * DeltaTime;
    SetActorLocation(Location);
}