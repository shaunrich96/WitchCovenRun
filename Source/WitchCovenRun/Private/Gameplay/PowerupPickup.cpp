#include "Gameplay/PowerupPickup.h"
#include "Character/WitchCharacter.h"
#include "PaperFlipbookComponent.h"
#include "Components/SphereComponent.h"
#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

APowerupPickup::APowerupPickup()
{
    PrimaryActorTick.bCanEverTick = true;

    PowerupFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("PowerupFlipbook"));
    RootComponent = PowerupFlipbook;
    PowerupFlipbook->SetCollisionProfileName(TEXT("NoCollision"));

    CollectionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollectionSphere"));
    CollectionSphere->SetupAttachment(RootComponent);
    CollectionSphere->SetSphereRadius(56.0f);
    CollectionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    CollectionSphere->OnComponentBeginOverlap.AddDynamic(this, &APowerupPickup::OnOverlapBegin);

    CollectEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("CollectEffect"));
    CollectEffect->SetupAttachment(RootComponent);
    CollectEffect->bAutoActivate = false;

    CollectSound = CreateDefaultSubobject<UAudioComponent>(TEXT("CollectSound"));
    CollectSound->SetupAttachment(RootComponent);
    CollectSound->bAutoActivate = false;
}

void APowerupPickup::BeginPlay()
{
    Super::BeginPlay();

    InitialZ = GetActorLocation().Z;

    if (PowerupFlipbooks.Contains(PowerupType) && PowerupFlipbooks[PowerupType])
    {
        PowerupFlipbook->SetFlipbook(PowerupFlipbooks[PowerupType]);
    }

    // Pulse animation
    if (PowerupFlipbook)
    {
        PowerupFlipbook->SetPlayRate(1.2f);
    }
}

void APowerupPickup::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsCollected) return;

    LifeTime += DeltaTime;

    // Move with the world
    FVector Location = GetActorLocation();
    Location.X -= MoveSpeed * DeltaTime;
    Location.Z = InitialZ + FMath::Sin(LifeTime * BobFrequency * 2.0f * PI) * BobAmplitude;
    SetActorLocation(Location);

    // Scale pulse
    if (PowerupFlipbook)
    {
        float Pulse = 1.0f + FMath::Sin(LifeTime * 3.0f * 2.0f * PI) * 0.15f;
        PowerupFlipbook->SetWorldScale3D(FVector(Pulse, Pulse, Pulse));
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

void APowerupPickup::Initialize(EPowerupType InType, float InSpeed)
{
    PowerupType = InType;
    MoveSpeed = InSpeed;

    if (PowerupFlipbooks.Contains(PowerupType) && PowerupFlipbooks[PowerupType])
    {
        PowerupFlipbook->SetFlipbook(PowerupFlipbooks[PowerupType]);
    }
}

void APowerupPickup::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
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

        PowerupFlipbook->SetVisibility(false);
        CollectionSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        FTimerHandle TimerHandle;
        GetWorldTimerManager().SetTimer(TimerHandle, [this]() { Destroy(); }, 0.5f, false);
    }
}

void APowerupPickup::OnCollected_Implementation(AWitchCharacter* Witch)
{
    if (Witch)
    {
        FName PowerupName;
        switch (PowerupType)
        {
            case EPowerupType::Shield: PowerupName = TEXT("Shield"); break;
            case EPowerupType::SpeedBoost: PowerupName = TEXT("SpeedBoost"); break;
            case EPowerupType::CoinMagnet: PowerupName = TEXT("CoinMagnet"); break;
            case EPowerupType::DoubleCoins: PowerupName = TEXT("DoubleCoins"); break;
            case EPowerupType::ExtraLife: PowerupName = TEXT("ExtraLife"); break;
        }
        Witch->OnPowerupCollected(PowerupName);
    }
}