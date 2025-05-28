// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemStateStruct.generated.h"

/**
 * 
 */

USTRUCT(Atomic, BlueprintType)
struct FItemState
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "ItemState", EditAnywhere)
	FString Name = "";

	UPROPERTY(BlueprintReadWrite, Category = "ItemState", EditAnywhere)
	bool bIsPickable = false;

	UPROPERTY(BlueprintReadWrite, Category = "ItemState", EditAnywhere)
	float OriginMinPrice = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "ItemState", EditAnywhere)
	float OriginMaxPrice = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "ItemState", EditAnywhere)
	float Mass = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "ItemState", EditAnywhere)
	UClass* ItemClass = nullptr;
};

USTRUCT(Atomic, BlueprintType)
struct FCurItemState
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	FItemState ItemState;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	float CurPrice = 0;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	bool bIsPicked = false;
};