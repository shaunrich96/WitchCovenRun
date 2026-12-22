#include "Gameplay/CoinPickup.h"
#include "Character/WitchCharacter.h"
#include "PaperFlipbookComponent.h"
#include "Components/SphereComponent.h"
#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

ACoinPickup::ACoinPickup()
{
    PrimaryActorTick.bCanEverTick = true;

    CoinFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("CoinFlipbook"));
    RootComponent = CoinFlipbook;
    CoinFlipbook->SetCollisionProfileName(TEXT("NoCollision"));

    CollectionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollectionSphere"));
    CollectionSphere->SetupAttachment(RootComponent);
    CollectionSphere->SetSphereRadius(48.0f);
    CollectionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    CollectionSphere->OnComponentBeginOverlap.AddDynamic(this, &ACoinPickup::OnOverlapBegin);

    CollectEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("CollectEffect"));
    CollectEffect->SetupAttachment(RootComponent);
    CollectEffect->bAutoActivate = false;

    CollectSound = CreateDefaultSubobject<UAudioComponent>(TEXT("CollectSound"));
    CollectSound->SetupAttachment(RootComponent);
    CollectSound->bAutoActivate = false;
}

void ACoinPickup::BeginPlay()
{
    Super::BeginPlay();

    InitialZ = GetActorLocation().Z;

    if (CoinSpinFlipbook)
    {
        CoinFlipbook->SetFlipbook(CoinSpinFlipbook);
    }
}

void ACoinPickup::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsCollected) return;

    LifeTime += DeltaTime;

    // Move with the world
    FVector Location = GetActorLocation();
    Location.X -= MoveSpeed * DeltaTime;
    Location.Z = InitialZ + FMath::Sin(LifeTime * BobFrequency * 2.0f * PI) * BobAmplitude;
    SetActorLocation(Location);

    // Rotate for visual effect
    if (CoinFlipbook)
    {
        FRotator Rot = CoinFlipbook->GetRelativeRotation();
        Rot.Yaw += 180.0f * DeltaTime;
        CoinFlipbook->SetRelativeRotation(Rot);
    }

    // Destroy if far behind
    if (AWitchCharacter* Witch = Cast<AWitchCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
    {
        if (GetActorLocation().X < Witch->GetActorLocation().X - 2000.0f)
        {
            Destroy();
        }
    }
}

void ACoinPickup::Initialize(int32 InValue, float InSpeed)
{
    CoinValue = InValue;
    MoveSpeed = InSpeed;
}

void ACoinPickup::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (bIsCollected) return;

    if (AWitchCharacter* Witch = Cast<AWitchCharacter>(OtherActor))
    {
        bIsCollected = true;
        OnCollected(Witch);

        if (CollectEffect)
        {
            CollectEffect->Activate(true);
        }

        if (CollectSound && CollectSound->Sound)
        {
            CollectSound->Play();
        }

        // Hide visual but keep actor alive briefly for effect
        CoinFlipbook->SetVisibility(false);
        CollectionSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        // Destroy after effect
        FTimerHandle TimerHandle;
        GetWorldTimerManager().SetTimer(TimerHandle, [this]() { Destroy(); }, 0.5f, false);
    }
}

void ACoinPickup::OnCollected_Implementation(AWitchCharacter* Witch)
{
    if (Witch)
    {
        Witch->OnCoinCollected(CoinValue);
    }
}