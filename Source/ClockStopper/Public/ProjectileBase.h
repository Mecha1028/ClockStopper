#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FlowFieldAgentManager.h"
#include "ProjectileBase.generated.h"

UCLASS()
class CLOCKSTOPPER_API AProjectileBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AProjectileBase();
	
	UPROPERTY(EditAnywhere)
	FVector HitLocation;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DamageRadius;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Damage;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Lifespan;
	
	UPROPERTY(EditAnywhere)
	AFlowFieldAgentManager* AgentManager;
	
	UFUNCTION(BlueprintCallable)
	void OnCollide();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

};
