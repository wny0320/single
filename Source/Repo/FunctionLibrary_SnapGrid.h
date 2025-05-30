// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "FunctionLibrary_SnapGrid.generated.h"

/**
 * 
 */
UCLASS()
class REPO_API UFunctionLibrary_SnapGrid : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category="VectorCalculate")
	static FVector SnapToGrid(FVector WorldLocation, float GridSize);
};
