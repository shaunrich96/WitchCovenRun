#include "Obstacles/FlyingOwlObstacle.h"
#include "Character/WitchCharacter.h"
#include "PaperFlipbookComponent.h"

AFlyingOwlObstacle::AFlyingOwlObstacle()
{
    ObstacleType = EObstacleType::FlyingOwl;
    BaseDamage = 1.0f;
    bMovesVertically = true;
}

void AFlyingOwlObstacle::BeginPlay()
{
    Super::BeginPlay();

    // Random flight pattern
    int32 PatternIndex = FMath::RandRange(0, 3);
    FlightPattern = static_cast<EOwlPattern>(PatternIndex);

    PatrolPhase = FMath::FRandRange(0.0f, 2.0f * PI);
    InitialZ = GetActorLocation().Z;

    // Set flipbook play rate based on pattern
    if (ObstacleFlipbook)
    {
        ObstacleFlipbook->SetPlayRate(1.5f);
    }
}

void AFlyingOwlObstacle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Handle dive bomb pattern
    if (FlightPattern == EOwlPattern::DiveBomb && !bIsDiving)
    {
        if (AWitchCharacter* Witch = Cast<AWitchCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
        {
            float DistanceX = Witch->GetActorLocation().X - GetActorLocation().X;
            if (DistanceX > 0 && DistanceX < 500.0f)
            {
                StartDive();
            }
        }
    }
}

void AFlyingOwlObstacle::StartDive()
{
    bIsDiving = true;
    DiveStartZ = GetActorLocation().Z;

    // Play dive animation/sound
    if (HitSound)
    {
        HitSound->Play();
    }
}

void AFlyingOwlObstacle::UpdateMovement(float DeltaTime)
{
    FVector Location = GetActorLocation();
    Location.X -= MoveSpeed * DeltaTime;

    switch (FlightPattern)
    {
        case EOwlPattern::Straight:
            // Just move horizontally
            break;

        case EOwlPattern::SineWave:
            Location.Z = InitialZ + FMath::Sin(LifeTime * PatrolFrequency * 2.0f * PI + PatrolPhase) * PatrolAmplitude;
            break;

        case EOwlPattern::Patrol:
            Location.Z = InitialZ + FMath::Sin(LifeTime * PatrolFrequency * 2.0f * PI + PatrolPhase) * PatrolAmplitude;
            Location.Y += FMath::Cos(LifeTime * PatrolFrequency * 2.0f * PI + PatrolPhase) * PatrolAmplitude * 0.5f;
            break;

        case EOwlPattern::DiveBomb:
            if (bIsDiving)
            {
                Location.Z -= DiveSpeed * DeltaTime;
                if (Location.Z < DiveStartZ - DiveDistance)
                {
                    bIsDiving = false;
                    Location.Z = DiveStartZ - DiveDistance;
                }
            }
            else
            {
                Location.Z = InitialZ + FMath::Sin(LifeTime * PatrolFrequency * 2.0f * PI + PatrolPhase) * PatrolAmplitude * 0.5f;
            }
            break;
    }

    SetActorLocation(Location);

    // Rotate to face movement direction
    if (ObstacleFlipbook)
    {
        FRotator Rot = ObstacleFlipbook->GetRelativeRotation();
        Rot.Yaw = 180.0f; // Face left
        ObstacleFlipbook->SetRelativeRotation(Rot);
    }
}