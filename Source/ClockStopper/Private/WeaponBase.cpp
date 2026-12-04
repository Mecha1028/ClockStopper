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
	
	if (!WeaponData) GetWeaponData();
	
	CurrentAmmo = WeaponData->MaxAmmo;
}

void AWeaponBase::GetWeaponData() // todo move this to weapon manager instead
{
	if (WeaponData.IsNull() || WeaponData.IsValid()) return;
	
	WeaponData.LoadSynchronous();
}

// using
void AWeaponBase::UseWeapon()
{
	if (!WeaponData) GetWeaponData();
	
	APawn* InstigatorPawn = GetInstigator();
	if (!InstigatorPawn) return;

	UPlayer_WeaponManager* WeaponManager = InstigatorPawn->FindComponentByClass<UPlayer_WeaponManager>();
	
	if (CurrentAmmo <= 0 || (WeaponManager && WeaponManager->bIsReloading)) return;
	if (FireCooldown > 0) return;
	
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
				FireProjectile(InstigatorPawn, SpawnRotation, SpawnLocation, World);	
				
				break;
			}
		case EFiringType::FullAuto:
			{
				FireProjectile(InstigatorPawn, SpawnRotation, SpawnLocation, World);	
				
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

void AWeaponBase::FireProjectile(APawn* InstigatorPawn, FRotator SpawnRotation, FVector SpawnLocation, UWorld* World)
{
	if (!WeaponData) GetWeaponData();
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = InstigatorPawn;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	
	World->SpawnActor<AActor>(WeaponProjectile, SpawnLocation, SpawnRotation, SpawnParams);
	CurrentAmmo--;
	FireCooldown = WeaponData->FireRate * 50; // make it basically into actual seconds
}

// reloading
void AWeaponBase::AttemptReloadWeapon()
{
	if (!WeaponData) GetWeaponData();
	
	APawn* InstigatorPawn = GetInstigator();
	if (!InstigatorPawn || !WeaponData) return;

	UPlayer_WeaponManager* WeaponManager = InstigatorPawn->FindComponentByClass<UPlayer_WeaponManager>();
	if (!WeaponManager) return;
	
	if (WeaponManager->bIsReloading || CurrentAmmo >= WeaponData->MaxAmmo) return;
	
	WeaponManager->bIsReloading = true;
	
	GetWorldTimerManager().SetTimer(
		ReloadTimerHandle,
		this,
		&AWeaponBase::FinishReloadWeapon,
		WeaponData->ReloadDuration, 
		false
	);
	
	if(GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Reloading"));	
}

void AWeaponBase::FinishReloadWeapon()
{
	if (!WeaponData) GetWeaponData();
	
	APawn* InstigatorPawn = GetInstigator();
	if (!InstigatorPawn) return;

	if (UPlayer_WeaponManager* WeaponManager = InstigatorPawn->FindComponentByClass<UPlayer_WeaponManager>())
	{
		WeaponManager->bIsReloading = false;
	}
	
	if(GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, TEXT("Finished Reloading"));	

	if (WeaponData) CurrentAmmo = WeaponData->MaxAmmo;
}

void AWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (FireCooldown > 0) FireCooldown -= DeltaTime;
}