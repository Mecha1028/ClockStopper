#include "Player_WeaponManager.h"
#include "WeaponBase.h"
#include "PDA_Weapons.h"

UPlayer_WeaponManager::UPlayer_WeaponManager()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UPlayer_WeaponManager::BeginPlay()
{
	Super::BeginPlay();
}

UPDA_Weapons* UPlayer_WeaponManager::GetWeaponData(AWeaponBase* TargetWeapon)
{
	if (!IsValid(TargetWeapon)) return nullptr;

	return TargetWeapon->WeaponData.LoadSynchronous();
}

void UPlayer_WeaponManager::UseActiveWeapon()
{
	if (!IsValid(ActiveWeapon)) return;
	
	ActiveWeapon->UseWeapon();
}

void UPlayer_WeaponManager::StopUsingActiveWeapon()
{
	bTriggerReleased = true;
}

void UPlayer_WeaponManager::ReloadActiveWeapon()
{
	if (!IsValid(ActiveWeapon)) return;
	
	if (bIsReloading) return;
	
	ActiveWeapon->AttemptReloadWeapon();
}

void UPlayer_WeaponManager::SetActiveWeapon(AWeaponBase* TargetWeapon)
{
	if (!IsValid(TargetWeapon)) return;

	ActiveWeapon = TargetWeapon;
}

AWeaponBase* UPlayer_WeaponManager::GetActiveWeapon()
{
	return ActiveWeapon;
}

void UPlayer_WeaponManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

