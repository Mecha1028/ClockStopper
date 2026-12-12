#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDA_Weapons.h"
#include "WeaponBase.generated.h"

class UPlayer_WeaponManager;

UCLASS()
class CLOCKSTOPPER_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeaponBase();

	UFUNCTION()
	void UseWeapon();
	
	UFUNCTION()
	void AttemptReloadWeapon();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TSoftObjectPtr<UPDA_Weapons> WeaponData;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	UClass* WeaponProjectile;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	int32 CurrentAmmo;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	float FireCooldown;
	
protected:
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void AttemptFireProjectile(APawn* InstigatorPawn, FRotator SpawnRotation, FVector SpawnLocation, UWorld* World);
	
	UFUNCTION()
	void FinishReloadWeapon();
	
	UFUNCTION()
	void LoadWeaponData();
	
	UPlayer_WeaponManager* WeaponManager;
	
	FTimerHandle ReloadTimerHandle;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* DefaultSceneRoot;

public:	
	virtual void Tick(float DeltaTime) override;
};
