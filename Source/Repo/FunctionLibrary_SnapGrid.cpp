// Fill out your copyright notice in the Description page of Project Settings.


#include "FunctionLibrary_SnapGrid.h"
#include "Kismet/KismetMathLibrary.h"

FVector UFunctionLibrary_SnapGrid::SnapToGrid(FVector WorldLocation, float GridSize)
{

	float X = UKismetMathLibrary::Round(WorldLocation.X / GridSize) * GridSize;
	float Y = UKismetMathLibrary::Round(WorldLocation.Y / GridSize) * GridSize;
	float Z = WorldLocation.Z;
	FVector SnappedLocation = UKismetMathLibrary::MakeVector(X, Y, Z);

	return FVector(SnappedLocation);
}
