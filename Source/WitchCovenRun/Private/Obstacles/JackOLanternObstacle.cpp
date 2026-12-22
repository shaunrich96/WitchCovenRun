#include "Obstacles/JackOLanternObstacle.h"
#include "Character/WitchCharacter.h"

AJackOLanternObstacle::AJackOLanternObstacle()
{
    ObstacleType = EObstacleType::JackOLantern;
    BaseDamage = 1.0f;
    bMovesVertically = false;
}

void AJackOLanternObstacle::BeginPlay()
{
    Super::BeginPlay();

    // Randomly determine if giant
    bIsGiant = FMath::RandBool() * 0.1f; // 10% chance

    if (bIsGiant)
    {
        SetActorScale3D(FVector(1.5f, 1.5f, 1.5f));
        CollisionBox->SetBoxExtent(FVector(96.0f, 96.0f, 96.0f));
        BaseDamage = 2;
    }
}

void AJackOLanternObstacle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Pulsing animation
    if (ObstacleFlipbook)
    {
        float Pulse = 1.0f + FMath::Sin(LifeTime * PulseFrequency * 2.0f * PI) * PulseAmplitude;
        ObstacleFlipbook->SetWorldScale3D(FVector(Pulse, Pulse, Pulse));
    }
}