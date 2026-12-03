#include "ProjectileBase.h"
#include "FlowFieldAgentManager.h"

AProjectileBase::AProjectileBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();
}

void AProjectileBase::OnCollide()
{
	TArray<int32> Hits = AgentManager->GetAgentsInRadius(HitLocation, DamageRadius);
	
	for (int32 Index : Hits) {
		AgentManager->ApplyDamage(Index, Damage);
	}
}

void AProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

