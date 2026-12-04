#include "ProjectileBase.h"
#include "FlowFieldAgentManager.h"
#include "Kismet/GameplayStatics.h"

AProjectileBase::AProjectileBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();

	if (!AgentManager)
	{
		AgentManager = Cast<AFlowFieldAgentManager>(
			UGameplayStatics::GetActorOfClass(GetWorld(), AFlowFieldAgentManager::StaticClass())
		);
	}
}

void AProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (AgentManager)
	{
		TArray<int32> Hits = AgentManager->GetAgentsInRadius(GetActorLocation(), DamageRadius);
		if (Hits.Num() > 0)
		{
			for (int32 Index : Hits)
			{
				AgentManager->ApplyDamage(Index, Damage);
			}

			Destroy();
		}
	}
}

