// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CanPickedInterface.generated.h"
/**
 * 
 */
UINTERFACE(MinimalAPI, BlueprintType)
class UCanPickedInterface : public UInterface
{
	GENERATED_BODY()
};
class ICanPickedInterface
{
	GENERATED_BODY()
	
public:
	bool bCanGrab = false;

	bool bIsPicked = false;

public:
	virtual bool TryGrab() = 0;

	virtual bool TryRelease() = 0;
};
