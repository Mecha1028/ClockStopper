#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FlowFieldVolume.h"
#include "FlowFieldAgentManager.generated.h"

/**
 * 
 */

USTRUCT()
struct FAgentData {
	GENERATED_BODY()
	FVector Position = FVector::ZeroVector;
	FVector FlowDirection = FVector::ZeroVector;
	float Speed = 300.f;
	bool bActive = true;
	int32 StuckFrames = 0;
	float HeadingYaw = 0.f;
	float Health = 100.f; // Temporary Variable for pitch
};

class UStaticMesh;
class UInstancedStaticMeshComponent;
class AFlowFieldVolume;

UCLASS(Blueprintable)
class FLOWFIELDCORE_API AFlowFieldAgentManager : public AActor {
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Agents")
	TSubclassOf<AFlowFieldVolume> VolumeClass;
	UPROPERTY(VisibleAnywhere, Category = "Agents")
	AFlowFieldVolume* Volume;
	UPROPERTY(EditAnywhere, Category = "Agents")
	int32 AgentCount = 10000; //Temporary Value
	UPROPERTY(EditAnywhere, Category = "Agents")
	UStaticMesh* AgentMesh;
	UPROPERTY(VisibleAnywhere, Category = "Agents")
	UInstancedStaticMeshComponent* AgentInstances;
	UPROPERTY(EditAnywhere, Category = "Agents")
	int32 UnstickThreshold = 10;
	UPROPERTY(EditAnywhere, Category = "Agents")
	int32 UnstickSearchRadius = 2;
	UPROPERTY(EditAnywhere, Category = "Agents")
	int32 ArrivalCellRadius = 1;
	UPROPERTY(EditAnywhere, Category = "Agents")
	float SeparationRadius = 80.f;
	UPROPERTY(EditAnywhere, Category = "Agents")
	float SeparationStrength = 1.5f;
	UPROPERTY(EditAnywhere, Category = "Agents")
	float MaxTurnRateDegreesPerSecond = 360.f;
	UPROPERTY(EditAnywhere, Category = "Agents")
	float MaxHealth = 100.f;

	UFUNCTION(BlueprintCallable)
	void ApplyDamage(int32 AgentIndex, float Damage);
	UFUNCTION(BlueprintCallable)
	TArray<int32> GetAgentsInRadius(FVector Location, float Radius) const;

	TArray<FAgentData> Agents;
	TArray<TArray<int32>> SeparationBuckets;
	int32 BucketColumns = 0;
	int32 BucketRows = 0;

	AFlowFieldAgentManager();
	void SpawnAgents();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void HandleAgentDeath(int32 AgentIndex);
};
