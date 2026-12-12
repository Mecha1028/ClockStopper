#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Player_WeaponManager.generated.h"

class AWeaponBase;
class UPDA_Weapons;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class CLOCKSTOPPER_API UPlayer_WeaponManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPlayer_WeaponManager();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	AWeaponBase* ActiveWeapon;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsReloading;

	bool bTriggerReleased = true;

	// helpers
	UFUNCTION(BlueprintCallable)
	UPDA_Weapons* GetWeaponData(AWeaponBase* TargetWeapon);
	
	UFUNCTION(BlueprintCallable)
	void SetActiveWeapon(AWeaponBase* TargetWeapon);

	UFUNCTION(BlueprintCallable)
	AWeaponBase* GetActiveWeapon();

	// using
	UFUNCTION(BlueprintCallable)
	void UseActiveWeapon();
	
	UFUNCTION(BlueprintCallable)
	void StopUsingActiveWeapon();
	
	UFUNCTION(BlueprintCallable)
	void ReloadActiveWeapon();

	UFUNCTION()
	void FireProjectile(APawn* InstigatorPawn, AWeaponBase* Weapon, UClass* WeaponProjectile, FRotator SpawnRotation, FVector SpawnLocation, UWorld* World);

protected:
	virtual void BeginPlay() override;
	
public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
