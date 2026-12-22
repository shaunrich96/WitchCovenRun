#include "Obstacles/JumpingToadObstacle.h"
#include "Character/WitchCharacter.h"
#include "PaperFlipbookComponent.h"

AJumpingToadObstacle::AJumpingToadObstacle()
{
    ObstacleType = EObstacleType::JumpingToad;
    BaseDamage = 1.0f;
    bMovesVertically = true;
}

void AJumpingToadObstacle::BeginPlay()
{
    Super::BeginPlay();

    GroundY = GetActorLocation().Z;
    JumpTimer = FMath::FRandRange(0.0f, JumpInterval);
    JumpPhase = FMath::FRandRange(0.0f, 2.0f * PI);

    if (IdleFlipbook)
    {
        ObstacleFlipbook->SetFlipbook(IdleFlipbook);
    }
}

void AJumpingToadObstacle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bIsJumping)
    {
        JumpTimer += DeltaTime;
        if (JumpTimer >= JumpInterval)
        {
            StartJump();
        }
    }
    else
    {
        JumpPhase += DeltaTime / JumpDuration;
        if (JumpPhase >= 1.0f)
        {
            Land();
        }
    }
}

void AJumpingToadObstacle::StartJump()
{
    bIsJumping = true;
    JumpTimer = 0.0f;
    JumpPhase = 0.0f;

    if (JumpFlipbook)
    {
        ObstacleFlipbook->SetFlipbook(JumpFlipbook);
    }
}

void AJumpingToadObstacle::Land()
{
    bIsJumping = false;
    JumpPhase = 0.0f;
    JumpTimer = FMath::FRandRange(0.5f, JumpInterval);

    if (LandFlipbook)
    {
        ObstacleFlipbook->SetFlipbook(LandFlipbook);
    }

    // Return to idle after land animation
    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, [this]() {
        if (IdleFlipbook)
        {
            ObstacleFlipbook->SetFlipbook(IdleFlipbook);
        }
    }, 0.3f, false);
}

void AJumpingToadObstacle::UpdateMovement(float DeltaTime)
{
    FVector Location = GetActorLocation();
    Location.X -= MoveSpeed * DeltaTime;

    if (bIsJumping)
    {
        // Parabolic jump
        float Progress = JumpPhase;
        float Height = FMath::Sin(Progress * PI) * JumpHeight;
        Location.Z = GroundY + Height;
    }
    else
    {
        Location.Z = GroundY;
    }

    SetActorLocation(Location);
}