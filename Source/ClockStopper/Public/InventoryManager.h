#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InventoryManager.generated.h"

UCLASS()
class CLOCKSTOPPER_API AInventoryManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AInventoryManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AActor*> Inventory;

	UFUNCTION(BlueprintCallable)
	void AddToInventory();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

};
