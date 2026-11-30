#include "WeaponBase.h"
#include "PDA_Weapons.h"

AWeaponBase::AWeaponBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(DefaultSceneRoot);
}

void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWeaponBase::UseWeapon()
{
	
	UWorld* World = GetWorld();
	APawn* InstigatorPawn = GetInstigator();
	UStaticMeshComponent* PlayerWeapon = InstigatorPawn->FindComponentByTag<UStaticMeshComponent>(FName("PlayerWeapon"));

	if (World && WeaponProjectile && InstigatorPawn)
	{
		const FRotator SpawnRotation = PlayerWeapon->GetComponentRotation();
		const FVector SpawnLocation = PlayerWeapon->GetComponentLocation();

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = InstigatorPawn;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		World->SpawnActor<AActor>(WeaponProjectile, SpawnLocation, SpawnRotation, SpawnParams);
	}
	
}

void AWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}