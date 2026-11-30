#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.h"
#include "Weapon_Test.generated.h"

UCLASS()
class CLOCKSTOPPER_API AWeapon_Test : public AWeaponBase
{
	GENERATED_BODY()
	
public:	
	AWeapon_Test();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

};
