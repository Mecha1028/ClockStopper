#include "Player_WeaponManager.h"
#include "WeaponBase.h"

UPlayer_WeaponManager::UPlayer_WeaponManager()
{
	PrimaryComponentTick.bCanEverTick = true;

}


void UPlayer_WeaponManager::BeginPlay()
{

	Super::BeginPlay();
	
}

void UPlayer_WeaponManager::GetWeaponData()
{



}

void UPlayer_WeaponManager::UseActiveWeapon()
{
	//if (IsValid(ActiveWeapon))
	//{
	//	ActiveWeapon->UseWeapon();
	//}
}

void UPlayer_WeaponManager::SetActiveWeapon()
{



}

void UPlayer_WeaponManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{

	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

