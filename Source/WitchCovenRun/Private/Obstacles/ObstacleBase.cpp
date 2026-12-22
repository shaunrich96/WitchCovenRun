#include "Obstacles/ObstacleBase.h"
#include "Character/WitchCharacter.h"
#include "PaperFlipbookComponent.h"
#include "Components/BoxComponent.h"
#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"

AObstacleBase::AObstacleBase()
{
    PrimaryActorTick.bCanEverTick = true;

    // Create flipbook component
    ObstacleFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("ObstacleFlipbook"));
    RootComponent = ObstacleFlipbook;
    ObstacleFlipbook->SetCollisionProfileName(TEXT("NoCollision"));

    // Create collision box
    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    CollisionBox->SetupAttachment(RootComponent);
    CollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    CollisionBox->SetBoxExtent(FVector(48.0f, 48.0f, 48.0f));
    CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AObstacleBase::OnOverlapBegin);

    // Hit effect
    HitEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("HitEffect"));
    HitEffect->SetupAttachment(RootComponent);
    HitEffect->bAutoActivate = false;

    // Hit sound
    HitSound = CreateDefaultSubobject<UAudioComponent>(TEXT("HitSound"));
    HitSound->SetupAttachment(RootComponent);
    HitSound->bAutoActivate = false;

    bIsActive = true;
}

void AObstacleBase::BeginPlay()
{
    Super::BeginPlay();

    InitialZ = GetActorLocation().Z;

    // Set flipbook based on type
    if (ObstacleFlipbooks.Contains(ObstacleType) && ObstacleFlipbooks[ObstacleType])
    {
        ObstacleFlipbook->SetFlipbook(ObstacleFlipbooks[ObstacleType]);
    }

    // Set collision size based on type
    switch (ObstacleType)
    {
        case EObstacleType::CastleTower:
            CollisionBox->SetBoxExtent(FVector(64.0f, 64.0f, 128.0f));
            break;
        case EObstacleType::Scarecrow:
            CollisionBox->SetBoxExtent(FVector(48.0f, 48.0f, 96.0f));
            break;
        case EObstacleType::JackOLantern:
            CollisionBox->SetBoxExtent(FVector(64.0f, 64.0f, 64.0f));
            break;
        case EObstacleType::BlackCat:
            CollisionBox->SetBoxExtent(FVector(40.0f, 32.0f, 24.0f));
            break;
        case EObstacleType::FlyingOwl:
            CollisionBox->SetBoxExtent(FVector(48.0f, 48.0f, 32.0f));
            break;
        case EObstacleType::JumpingToad:
            CollisionBox->SetBoxExtent(FVector(48.0f, 40.0f, 32.0f));
            break;
    }
}

void AObstacleBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bIsActive) return;

    LifeTime += DeltaTime;
    UpdateMovement(DeltaTime);

    // Destroy if far behind player
    if (AWitchCharacter* Witch = Cast<AWitchCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
    {
        if (GetActorLocation().X < Witch->GetActorLocation().X - 2000.0f)
        {
            Deactivate();
            Destroy();
        }
    }
}

void AObstacleBase::Initialize(EObstacleType InType, float InSpeed)
{
    ObstacleType = InType;
    MoveSpeed = InSpeed;

    if (ObstacleFlipbooks.Contains(ObstacleType) && ObstacleFlipbooks[ObstacleType])
    {
        ObstacleFlipbook->SetFlipbook(ObstacleFlipbooks[ObstacleType]);
    }
}

void AObstacleBase::SetObstacleSpeed(float InSpeed)
{
    MoveSpeed = InSpeed;
}

void AObstacleBase::UpdateMovement(float DeltaTime)
{
    FVector Location = GetActorLocation();
    Location.X -= MoveSpeed * DeltaTime;

    if (bMovesVertically)
    {
        Location.Z = InitialZ + FMath::Sin(LifeTime * VerticalFrequency * 2.0f * PI) * VerticalAmplitude;
    }

    SetActorLocation(Location);
}

void AObstacleBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!bIsActive) return;

    if (AWitchCharacter* Witch = Cast<AWitchCharacter>(OtherActor))
    {
        if (Witch->GetCurrentState() != EWitchState::Dead && !Witch->GetInvincible())
        {
            OnPlayerHit(Witch);
            PlayHitEffect();
            PlayHitSound();
        }
    }
}

void AObstacleBase::OnPlayerHit_Implementation(AWitchCharacter* Witch)
{
    if (Witch)
    {
        Witch->OnObstacleHit(ObstacleType);
    }
}

void AObstacleBase::PlayHitEffect()
{
    if (HitEffect)
    {
        HitEffect->Activate(true);
    }
}

void AObstacleBase::PlayHitSound()
{
    if (HitSound && HitSound->Sound)
    {
        HitSound->Play();
    }
}

void AObstacleBase::Deactivate()
{
    bIsActive = false;
    CollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ObstacleFlipbook->SetVisibility(false);
}