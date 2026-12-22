#include "Obstacles/BlackCatObstacle.h"
#include "Character/WitchCharacter.h"
#include "PaperFlipbookComponent.h"

ABlackCatObstacle::ABlackCatObstacle()
{
    ObstacleType = EObstacleType::BlackCat;
    BaseDamage = 1.0f;
    bMovesVertically = false;
}

void ABlackCatObstacle::BeginPlay()
{
    Super::BeginPlay();

    bIsSleeping = true;
    bHasWoken = false;

    if (SleepFlipbook)
    {
        ObstacleFlipbook->SetFlipbook(SleepFlipbook);
        ObstacleFlipbook->SetPlayRate(SleepAnimationSpeed);
    }
}

void ABlackCatObstacle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bHasWoken)
    {
        // Check if witch is close enough to wake the cat
        if (AWitchCharacter* Witch = Cast<AWitchCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
        {
            float Distance = FVector::Dist(GetActorLocation(), Witch->GetActorLocation());
            if (Distance < WakeUpDistance)
            {
                WakeUp();
            }
        }
    }
}

void ABlackCatObstacle::WakeUp()
{
    bIsSleeping = false;
    bHasWoken = true;

    if (WakeFlipbook)
    {
        ObstacleFlipbook->SetFlipbook(WakeFlipbook);
        ObstacleFlipbook->SetPlayRate(1.0f);
    }

    // Jump after a short delay
    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, [this]() {
        if (JumpFlipbook)
        {
            ObstacleFlipbook->SetFlipbook(JumpFlipbook);
        }
        // Add upward velocity
        FVector Velocity = FVector(0.0f, 0.0f, JumpForce);
        // Apply impulse or direct location change
        FVector Location = GetActorLocation();
        Location.Z += JumpForce * 0.1f;
        SetActorLocation(Location);
    }, 0.5f, false);
}

void ABlackCatObstacle::OnPlayerHit_Implementation(AWitchCharacter* Witch)
{
    Super::OnPlayerHit_Implementation(Witch);

    // Cat hisses and runs away
    if (bIsSleeping)
    {
        WakeUp();
    }
}