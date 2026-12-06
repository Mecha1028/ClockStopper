#include "InventoryManager.h"

AInventoryManager::AInventoryManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AInventoryManager::BeginPlay()
{
	Super::BeginPlay();
}

void AInventoryManager::AddToInventory()
{

}

void AInventoryManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

