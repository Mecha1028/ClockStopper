#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDA_Weapons.h"
#include "WeaponBase.generated.h"

UCLASS()
class CLOCKSTOPPER_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeaponBase();

	UFUNCTION()
	void UseWeapon();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TSoftObjectPtr<UPDA_Weapons> WeaponData;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	UClass* WeaponProjectile;
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* DefaultSceneRoot;

public:	
	virtual void Tick(float DeltaTime) override;

};
