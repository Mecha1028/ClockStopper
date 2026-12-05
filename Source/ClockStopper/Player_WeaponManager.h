#pragma once

#include <WeaponBase.h>
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Player_WeaponManager.generated.h"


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

	UFUNCTION(BlueprintCallable)
	UPDA_Weapons* GetWeaponData(AWeaponBase* TargetWeapon);
	
	bool bTriggerReleased = true;

	UFUNCTION(BlueprintCallable)
	void UseActiveWeapon();
	
	UFUNCTION(BlueprintCallable)
	void StopUsingActiveWeapon();
	
	UFUNCTION(BlueprintCallable)
	void ReloadActiveWeapon();

	UFUNCTION(BlueprintCallable)
	void SetActiveWeapon(AWeaponBase* TargetWeapon);
	
	UFUNCTION(BlueprintCallable)
	AWeaponBase* GetActiveWeapon();

protected:
	virtual void BeginPlay() override;
	
public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
