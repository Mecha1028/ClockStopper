#include "FlowFieldAgentManager.h"
#include "FlowFieldVolume.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"

AFlowFieldAgentManager::AFlowFieldAgentManager() {
	PrimaryActorTick.bCanEverTick = true;
	AgentInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("AgentInstances"));
	RootComponent = AgentInstances;
	AgentInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AFlowFieldAgentManager::BeginPlay() {
	Super::BeginPlay();
	SpawnAgents();
}

void AFlowFieldAgentManager::SpawnAgents() {
	if (!Volume && VolumeClass) {
		Volume = Cast<AFlowFieldVolume>(
			UGameplayStatics::GetActorOfClass(GetWorld(), VolumeClass)
		);
	}
	if (!Volume) {
		return;
	}
	if (Volume->Grid.Cells.Num() == 0) {
		Volume->Generate();
	}
	if (!AgentMesh) {
		return;
	}
	if (!AgentInstances) {
		return;
	}

	AgentInstances->ClearInstances();
	Agents.Empty();
	AgentInstances->SetStaticMesh(AgentMesh);
	AgentInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Agents.Reserve(AgentCount);

	FVector GoalWorldPosition = Volume->Grid.CellToWorld(Volume->Goal.X, Volume->Goal.Y, Volume->GetActorLocation());

	for (int32 i = 0; i < AgentCount; i++) {
		// Temporary Random Spawning, will change later
		int32 RandomX = FMath::RandRange(0, Volume->Grid.GridWidth - 1);
		int32 RandomY = FMath::RandRange(0, Volume->Grid.GridHeight - 1);
		const FlowFieldCell& Cell = Volume->Grid.Cells[Volume->Grid.ToIndex(RandomX, RandomY)];

		if (Cell.CellCost == 255) {
			continue; // this will not spawn full requested but that is fine for testing
		}
		FVector WorldPosition = Volume->Grid.CellToWorld(RandomX, RandomY, Volume->GetActorLocation());
		WorldPosition.Z = Cell.Height + 50.f;

		FAgentData NewAgent;
		NewAgent.Position = WorldPosition;
		NewAgent.bActive = true;
		NewAgent.Health = MaxHealth; // Temporary for pitch
		FVector DirectionToGoal = GoalWorldPosition - WorldPosition;
		NewAgent.HeadingYaw = FMath::Atan2(DirectionToGoal.Y, DirectionToGoal.X);
		Agents.Emplace(NewAgent);


		FTransform Transform(FRotator::ZeroRotator, WorldPosition, FVector(1.f));
		AgentInstances->AddInstance(Transform);
	}
}
// ------------------------------Temporary Functions ------------------------------------------
TArray<int32> AFlowFieldAgentManager::GetAgentsInRadius(FVector Location, float Radius) const {
	TArray<int32> Result;
	for (int32 i = 0; i < Agents.Num(); i++) {
		if (Agents[i].Health <= 0.f) {
			continue;
		}
		if (FVector::DistSquared2D(Agents[i].Position, Location) < Radius * Radius) {
			Result.Add(i);
		}
	}
	return Result;
}

void AFlowFieldAgentManager::ApplyDamage(int32 AgentIndex, float Damage) {
	if (AgentIndex < 0 || AgentIndex >= Agents.Num()) {
		return;
	}
	if (Agents[AgentIndex].Health <= 0.f) {
		return;
	}
	Agents[AgentIndex].Health -= Damage;
	if (Agents[AgentIndex].Health <= 0) {
		HandleAgentDeath(AgentIndex);
	}
}

void AFlowFieldAgentManager::HandleAgentDeath(int32 AgentIndex) {
	Agents[AgentIndex].bActive = false;
	FTransform DeadTransform(FRotator::ZeroRotator, Agents[AgentIndex].Position, FVector(0.001f));
	AgentInstances->UpdateInstanceTransform(AgentIndex, DeadTransform, true, true, true);
}
// ------------------------------Temporary Functions ------------------------------------------

void AFlowFieldAgentManager::Tick(float DeltaTime) {
	Super::Tick(DeltaTime);
	if (!Volume) {
		return;
	}
	if (!AgentInstances) {
		return;
	}
	if (Agents.Num() == 0) {
		return;
	}

	const FVector Origin = Volume->GetActorLocation();

	float BucketSize = SeparationRadius;
	int32 NewColumns = FMath::CeilToInt((Volume->Grid.GridWidth * Volume->Grid.CellSize) / BucketSize);
	int32 NewRows = FMath::CeilToInt((Volume->Grid.GridHeight * Volume->Grid.CellSize) / BucketSize);

	if (NewColumns != BucketColumns || NewRows != BucketRows) {
		BucketColumns = NewColumns;
		BucketRows = NewRows;
		SeparationBuckets.SetNum(BucketColumns * BucketRows);
	}

	for (TArray<int32>& Bucket : SeparationBuckets) {
		Bucket.Reset();
	}

	for (int32 i = 0; i < Agents.Num(); i++) {
		if (!Agents[i].bActive) {
			continue;
		}
		float RelativeX = Agents[i].Position.X - Origin.X;
		float RelativeY = Agents[i].Position.Y - Origin.Y;
		int32 BucketColumn = FMath::FloorToInt(RelativeX / BucketSize);
		int32 BucketRow = FMath::FloorToInt(RelativeY / BucketSize);
		if (BucketColumn < 0 || BucketColumn >= BucketColumns || BucketRow < 0 || BucketRow >= BucketRows) {
			continue;
		}
		SeparationBuckets[BucketRow * BucketColumns + BucketColumn].Add(i);
	}

	for (int32 i = 0; i < Agents.Num(); i++) {
		if (!Agents[i].bActive) {
			continue;
		}

		FVector Delta = Agents[i].Position - Origin;
		float GridX = Delta.X / Volume->Grid.CellSize;
		float GridY = Delta.Y / Volume->Grid.CellSize;
		int32 CellX = FMath::FloorToInt(GridX);
		int32 CellY = FMath::FloorToInt(GridY);

		if (!Volume->Grid.IsInBounds(CellX,CellY)) {
			Agents[i].bActive = false;
			continue;
		}

		int32 DirectionX = FMath::Abs(CellX - Volume->Goal.X);
		int32 DirectionY = FMath::Abs(CellY - Volume->Goal.Y);
		if (DirectionX <= ArrivalCellRadius && DirectionY <= ArrivalCellRadius) {
			continue;
		}

		float FractionX = GridX - CellX;
		float FractionY = GridY - CellY;
		FVector2D BottomLeft = Volume->Grid.GetCellFlow(CellX, CellY);
		FVector2D BottomRight = Volume->Grid.GetCellFlow(CellX + 1, CellY);
		FVector2D TopLeft = Volume->Grid.GetCellFlow(CellX, CellY + 1);
		FVector2D TopRight = Volume->Grid.GetCellFlow(CellX + 1, CellY + 1);
		FVector2D Bottom = FMath::Lerp(BottomLeft, BottomRight, FractionX);
		FVector2D Top = FMath::Lerp(TopLeft, TopRight, FractionX);
		FVector2D Sampled = FMath::Lerp(Bottom, Top, FractionY);

		if (Sampled.IsNearlyZero()) {
			Agents[i].bActive = false;
			continue;
		}

		FVector2D SeparationDirection(0, 0);
		float RelativeX = Agents[i].Position.X - Origin.X;
		float RelativeY = Agents[i].Position.Y - Origin.Y;
		int32 OwnColumn = FMath::FloorToInt(RelativeX / BucketSize);
		int32 OwnRow = FMath::FloorToInt(RelativeY / BucketSize);

		for (int32 BucketColumn = OwnColumn - 1; BucketColumn <= OwnColumn + 1; BucketColumn++) {
			if (BucketColumn < 0 || BucketColumn >= BucketColumns) {
				continue;
			}
			for (int32 BucketRow = OwnRow - 1; BucketRow <= OwnRow + 1; BucketRow++) {
				if (BucketRow < 0 || BucketRow >= BucketRows) {
					continue;
				}
				const TArray<int32>& Bucket = SeparationBuckets[BucketRow * BucketColumns + BucketColumn];
				for (int32 j : Bucket) {
					if (i == j) {
						continue;
					}
					FVector2D ToNeighbour(Agents[j].Position.X - Agents[i].Position.X, Agents[j].Position.Y - Agents[i].Position.Y);
					float Distance = ToNeighbour.Size();
					if (Distance >= SeparationRadius) {
						continue;
					}
					if (Distance <= 0.01f) {
						SeparationDirection += FVector2D(FMath::FRandRange(-1.f, 1.f), FMath::FRandRange(-1.f, 1.f));
						continue;
					}
					float Weight = 1.f - (Distance / SeparationRadius);
					SeparationDirection += (FVector2D(-ToNeighbour.X, -ToNeighbour.Y) / Distance) * Weight;
				}
			}
		}

		FVector2D Combined = Sampled + SeparationDirection * SeparationStrength;
		if (Combined.IsNearlyZero()) {
			continue;
		}
		Combined.Normalize();
		float DesiredYaw = FMath::Atan2(Combined.Y, Combined.X);
		float DeltaYaw = FMath::FindDeltaAngleRadians(Agents[i].HeadingYaw, DesiredYaw);
		float MaxDelta = FMath::DegreesToRadians(MaxTurnRateDegreesPerSecond) * DeltaTime;
		float ClampedDelta = FMath::Clamp(DeltaYaw, -MaxDelta, MaxDelta);
		Agents[i].HeadingYaw += ClampedDelta;
		FVector2D SmoothedHeading(FMath::Cos(Agents[i].HeadingYaw), FMath::Sin(Agents[i].HeadingYaw));

		FVector ProposedPosition = Agents[i].Position + FVector(SmoothedHeading.X, SmoothedHeading.Y, 0.f) * Agents[i].Speed * DeltaTime;
		FVector StartPosition = Agents[i].Position;
		if (Volume->Grid.IsWorldPositionWalkable(ProposedPosition,Origin)) {
			Agents[i].Position = ProposedPosition;
		}
		else {
			FVector TryX = Agents[i].Position;
			TryX.X = ProposedPosition.X;

			if (Volume->Grid.IsWorldPositionWalkable(TryX, Origin)) {
				Agents[i].Position.X = ProposedPosition.X;
			}

			FVector TryY = Agents[i].Position;
			TryY.Y = ProposedPosition.Y;
			if (Volume->Grid.IsWorldPositionWalkable(TryY, Origin)) {
				Agents[i].Position.Y = ProposedPosition.Y;
			}
		}

		bool bMoved = !Agents[i].Position.Equals(StartPosition, 0.01);
		if (bMoved) {
			Agents[i].StuckFrames = 0;
		}
		else {
			Agents[i].StuckFrames++;
			if (Agents[i].StuckFrames <= UnstickThreshold) {
				FVector PushDirection(-SmoothedHeading.X, -SmoothedHeading.Y, 0.f);
				FVector PushPosition = Agents[i].Position + PushDirection * Agents[i].Speed * DeltaTime * 0.5f;
				if (Volume->Grid.IsWorldPositionWalkable(PushPosition, Origin)) {
					Agents[i].Position = PushPosition;
				}
			}
			else {
				int32 FoundX, FoundY;
				if (Volume->Grid.FindNearestValidCell(CellX, CellY, UnstickSearchRadius, FoundX, FoundY)) {
					Agents[i].Position = Volume->Grid.CellToWorld(FoundX, FoundY, Origin);
					Agents[i].StuckFrames = 0;
				}
				else {
					Agents[i].bActive = false;
					continue;
				}
			}
		}
		Agents[i].Position.Z = Volume->Grid.GetHeightAtWorldPosition(Agents[i].Position, Origin) + 50.f;

		FTransform Transform(FRotator::ZeroRotator, Agents[i].Position, FVector(1.f));
		AgentInstances->UpdateInstanceTransform(i, Transform, true, false, true);
	}
	AgentInstances->MarkRenderStateDirty();
}