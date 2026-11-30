#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TagManager.generated.h"

UCLASS()
class CLOCKSTOPPER_API ATagManager : public AActor
{
	GENERATED_BODY()
	
public:	
	ATagManager();
	
	UFUNCTION(BlueprintCallable)
	void CreateTag();
	
	UFUNCTION(BlueprintCallable)
	void AssignTag();
	
	UFUNCTION(BlueprintCallable)
	void ClearTag();
	
	UFUNCTION(BlueprintCallable)
	void DeleteTag();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

};
