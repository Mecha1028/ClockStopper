#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDA_Weapons.generated.h"

UENUM()
enum class EFiringType : uint8
{
	SemiAuto	UMETA(DisplayName = "Semi-Auto"),
	FullAuto	UMETA(DisplayName = "Full-Auto"),
	Burst		UMETA(DisplayName = "Burst Fire")
};

UENUM()
enum class EWeaponRarity : uint8
{
	ERarity		UMETA(DisplayName = "E"),
	DRarity		UMETA(DisplayName = "D"),
	CRarity		UMETA(DisplayName = "C"),
	BRarity		UMETA(DisplayName = "B"),
	ARarity		UMETA(DisplayName = "A"),
	SRarity		UMETA(DisplayName = "S")
};

UCLASS()
class CLOCKSTOPPER_API UPDA_Weapons : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Details")
	FString WeaponName;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Details")
	FString WeaponDescription;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Details")
	EWeaponRarity WeaponRarity;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	EFiringType FiringType;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	int32 MaxAmmo;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	int32 ProjectileSpread;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	float ReloadDuration;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	float FireRate;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("WeaponData", GetFName());
	}
};
