#include "WeaponBase.h"
#include "PDA_Weapons.h"
#include "ClockStopper/Player_WeaponManager.h"
#include "TimerManager.h"

AWeaponBase::AWeaponBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(DefaultSceneRoot);
}

void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (APawn* InstigatorPawn = GetInstigator()) WeaponManager = InstigatorPawn->FindComponentByClass<UPlayer_WeaponManager>();

	if (!WeaponData.IsValid()) LoadWeaponData();
	
	CurrentAmmo = WeaponData->MaxAmmo;
}

void AWeaponBase::LoadWeaponData()
{
	if (WeaponData.IsNull() || WeaponData.IsValid()) return;
	WeaponData.LoadSynchronous();
}

void AWeaponBase::UseWeapon()
{
	if (!WeaponManager) return;

	if (!WeaponData.IsValid()) LoadWeaponData();
	if (!WeaponData.IsValid()) return;

	if (CurrentAmmo <= 0 || WeaponManager->bIsReloading) return;
	if (FireCooldown > 0.0f) return;
	
	APawn* InstigatorPawn = GetInstigator();
	if (!InstigatorPawn) return;

	UStaticMeshComponent* PlayerWeapon = InstigatorPawn->FindComponentByTag<UStaticMeshComponent>(FName("PlayerWeapon"));
	UWorld* World = GetWorld();
	
	if (World && WeaponProjectile && PlayerWeapon)
	{
		const FRotator SpawnRotation = PlayerWeapon->GetComponentRotation();
		const FVector SpawnLocation = PlayerWeapon->GetComponentLocation();
		
		switch (WeaponData->FiringType)
		{
		case EFiringType::SemiAuto:
			{
				if (!WeaponManager->bTriggerReleased) return;
				WeaponManager->bTriggerReleased = false;
				AttemptFireProjectile(InstigatorPawn, SpawnRotation, SpawnLocation, World);
				break;
			}
		case EFiringType::FullAuto:
			{
				AttemptFireProjectile(InstigatorPawn, SpawnRotation, SpawnLocation, World);
				break;
			}
		case EFiringType::Burst:
			{
				// todo
				break;
			}
		}
	}
}

void AWeaponBase::AttemptFireProjectile(APawn* InstigatorPawn, FRotator SpawnRotation, FVector SpawnLocation, UWorld* World)
{
	if (!WeaponManager || !WeaponData.IsValid()) return;
	
	WeaponManager->FireProjectile(InstigatorPawn, this, WeaponProjectile, SpawnRotation, SpawnLocation, World);
	CurrentAmmo--;
	FireCooldown = WeaponData->FireRate;
}

void AWeaponBase::AttemptReloadWeapon()
{
	if (!WeaponData.IsValid()) LoadWeaponData();
	if (!WeaponData.IsValid() || !WeaponManager) return;
	
	if (WeaponManager->bIsReloading || CurrentAmmo >= WeaponData->MaxAmmo) return;
	
	WeaponManager->bIsReloading = true;
	
	GetWorldTimerManager().SetTimer(
		ReloadTimerHandle,
		this,
		&AWeaponBase::FinishReloadWeapon,
		WeaponData->ReloadDuration, 
		false
	);
	
	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Reloading"));
}

void AWeaponBase::FinishReloadWeapon()
{
	if (WeaponManager) WeaponManager->bIsReloading = false;

	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, TEXT("Finished Reloading"));
	
	if (WeaponData.IsValid()) CurrentAmmo = WeaponData->MaxAmmo;
}

void AWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (FireCooldown > 0.0f) FireCooldown -= DeltaTime;
}
