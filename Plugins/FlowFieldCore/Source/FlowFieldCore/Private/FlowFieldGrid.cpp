#include "FlowFieldGrid.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

static const FIntPoint NeighbourOffsets[8] = {
	FIntPoint(-1, -1),
	FIntPoint(0, -1),
	FIntPoint(1, -1),
	FIntPoint(-1, 0),
	FIntPoint(1, 0),
	FIntPoint(-1, 1),
	FIntPoint(0, 1),
	FIntPoint(1, 1)
};

void FlowFieldGrid::GenerateGrid() {
	Cells.SetNum(GridWidth * GridHeight);
	for (FlowFieldCell& Cell : Cells) {
		Cell.CellCost = 1;
		Cell.Integration = MAX_uint16;
		Cell.FlowVector = FVector2D::ZeroVector;
		Cell.Height = 0.f;
	}
}

FVector FlowFieldGrid::CellToWorld(int32 X, int32 Y, const FVector& Origin) const {
	FVector Offset((X + 0.5) * CellSize, (Y + 0.5) * CellSize, 0);
	return Origin + Offset;
}

bool FlowFieldGrid::WorldToCell(const FVector& WorldPos, const FVector& Origin, int32& OutX, int32& OutY) const {
	const FVector Delta = WorldPos - Origin;
	OutX = FMath::FloorToInt(Delta.X / CellSize);
	OutY = FMath::FloorToInt(Delta.Y / CellSize);

	bool BoundsCheck = OutX >= 0 && OutX < GridWidth && OutY >= 0 && OutY < GridHeight;
	return BoundsCheck;
}

bool FlowFieldGrid::FindNearestValidCell(int32 StartX, int32 StartY, int32 Radius, int32& OutX, int32& OutY) const {
	for (int32 DirectionX = -Radius; DirectionX <= Radius; DirectionX++) {
		for (int32 DirectionY = -Radius; DirectionY <= Radius; DirectionY++) {
			if (DirectionX == 0 && DirectionY == 0) {
				continue;
			}
			int32 NewX = StartX + DirectionX;
			int32 NewY = StartY + DirectionY;
			if (!IsCellWalkable(NewX, NewY)) {
				continue;
			}
			if (Cells[ToIndex(NewX, NewY)].FlowVector.IsNearlyZero()) {
				continue;
			}
			OutX = NewX;
			OutY = NewY;
			return true;
		}
	}
	return false;
}

void FlowFieldGrid::MarkObstacles(UWorld* World, const FVector& Origin, AActor* ActorToIgnore) {
	if (!World) {
		return;
	}
	FCollisionQueryParams CollisionParams;
	CollisionParams.bTraceComplex = false;
	CollisionParams.AddIgnoredActor(ActorToIgnore);
	float FootprintHalf = CellSize * 0.5f;
	float BoxHalfHeight = AgentHeight * 0.5f;

	for (int32 Y = 0; Y < GridHeight; Y++) {
		for (int32 X = 0; X < GridWidth; X++) {
			FVector Center = CellToWorld(X, Y, Origin);
			FVector Start = FVector(Center.X, Center.Y, GridFloorZ + GroundProbeUp);
			FVector End = FVector(Center.X, Center.Y, GridFloorZ - GroundProbeDown);

			FHitResult Hit;
			bool bHit = World->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic, CollisionParams);
			
			const int32 Index = ToIndex(X, Y);
			if (bHit) {
				if (Hit.ImpactNormal.Z <= WalkableFloorZ) {
					Cells[Index].CellCost = 255;
					Cells[Index].Height = Hit.ImpactPoint.Z;
				}
				else {
					Cells[Index].Height = Hit.ImpactPoint.Z;
					float Threshold = (Hit.ImpactNormal.Z - WalkableFloorZ) / (1.f - WalkableFloorZ);
					Cells[Index].CellCost = FMath::RoundToInt(FMath::Lerp((float)MaxSlopeCost, 1.f, Threshold));
					//FVector BoxCenter(Center.X, Center.Y, Cells[Index].Height + BoxHalfHeight);
					FVector BoxCenter(Center.X, Center.Y, Cells[Index].Height + 1.f + BoxHalfHeight);
					FCollisionShape Box = FCollisionShape::MakeBox(FVector(FootprintHalf, FootprintHalf, BoxHalfHeight));
					bool bBlocked = World->OverlapBlockingTestByChannel(BoxCenter, FQuat::Identity, ECC_WorldStatic, Box, CollisionParams);
					if (bBlocked) {
						Cells[Index].CellCost = 255;
					}
				}
			}
			else {
				Cells[Index].CellCost = 255;
				Cells[Index].Height = GridFloorZ;
			}
		}
	}
}

void FlowFieldGrid::BuildIntegrationField(FIntPoint Goal) {
	for (FlowFieldCell& Cell : Cells) {
		Cell.Integration = MAX_uint16;
	}
	// Goal Validity
	if (!IsInBounds(Goal.X, Goal.Y)) {
		return;
	}
	if (Cells[ToIndex(Goal.X, Goal.Y)].CellCost == 255) {
		return;
	}

	TArray<TPair<uint16, int32>> Queue;
	const int32 GoalIndex = ToIndex(Goal.X, Goal.Y);
	Cells[GoalIndex].Integration = 0;
	Queue.HeapPush(TPair<uint16, int32>(0, GoalIndex));

	while (Queue.Num() > 0) {
		TPair<uint16, int32> Entry;
		Queue.HeapPop(Entry);
		const int32 CurrentIndex = Entry.Value;
		const int32 CurrentX = CurrentIndex % GridWidth;
		const int32 CurrentY = CurrentIndex / GridWidth;

		if (Cells[CurrentIndex].Integration < Entry.Key) {
			continue;
		}

		for (const FIntPoint& Offset : NeighbourOffsets) {
			int32 NeighbourX = CurrentX + Offset.X;
			int32 NeighbourY = CurrentY + Offset.Y;
			if (!IsInBounds(NeighbourX, NeighbourY)) {
				continue;
			}
			if (Cells[ToIndex(NeighbourX, NeighbourY)].CellCost == 255) {
				continue;
			}

			bool bDiagonal = (Offset.X != 0 && Offset.Y != 0);
			int32 StepCost = Cells[ToIndex(NeighbourX, NeighbourY)].CellCost * (bDiagonal ? 14 : 10);

			int32 NewInt = Cells[CurrentIndex].Integration + StepCost;

			int32 NeighbourIndex = ToIndex(NeighbourX, NeighbourY);

			if (NewInt < Cells[NeighbourIndex].Integration) {
				Cells[NeighbourIndex].Integration = (uint16)NewInt;
				Queue.HeapPush(TPair<uint16, int32>((uint16)NewInt, NeighbourIndex));
			}
		}
	}
}

bool FlowFieldGrid::GetNeighbourIntegration(int32 X, int32 Y, uint16& OutInt) const {
	if (!IsInBounds(X, Y)) {
		return false;
	}

	const FlowFieldCell& CurrentCell = Cells[ToIndex(X, Y)];
	if (CurrentCell.CellCost == 255) {
		return false;
	}

	OutInt = CurrentCell.Integration;
	return true;
}

void FlowFieldGrid::BuildFlowField(FIntPoint Goal) {
	for (int32 Y = 0; Y < GridHeight; Y++) {
		for (int32 X = 0; X < GridWidth; X++) {
			const FlowFieldCell& CurrentCell = Cells[ToIndex(X, Y)];
			if (CurrentCell.CellCost == 255) {
				continue;
			}
			if (CurrentCell.Integration == MAX_uint16) {
				continue;
			}
			if (X == Goal.X && Y == Goal.Y) {
				Cells[ToIndex(X, Y)].FlowVector = FVector2D::ZeroVector;
				continue;
			}

			FVector2D FlowTotal(0, 0);

			for (const FIntPoint& Offset: NeighbourOffsets) {
				int32 NewX = X + Offset.X;
				int32 NewY = Y + Offset.Y;
				bool bDiagonal = (Offset.X != 0 && Offset.Y != 0);
				if (bDiagonal) {
					if (!IsCellWalkable(X + Offset.X,Y) || !IsCellWalkable(X, Y + Offset.Y)) {
						continue;
					}
				}
				if (!IsCellWalkable(NewX,NewY)) {
					continue;
				}
				int32 NeighbourIntegration = Cells[ToIndex(NewX, NewY)].Integration;
				if (NeighbourIntegration >= CurrentCell.Integration) {
					continue;
				}
				float Weight = (float)(CurrentCell.Integration - NeighbourIntegration);
				FlowTotal += FVector2D(Offset.X, Offset.Y) * Weight;
			}

			if (FlowTotal.IsNearlyZero()) {
				Cells[ToIndex(X, Y)].FlowVector = FVector2D::ZeroVector;
			}
			else {
				Cells[ToIndex(X, Y)].FlowVector = FlowTotal.GetSafeNormal();
			}
		}
	}
}