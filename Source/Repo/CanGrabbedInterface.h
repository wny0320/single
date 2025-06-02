// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CanGrabbedInterface.generated.h"
/**
 *
 */
UINTERFACE(MinimalAPI, BlueprintType)
class UCanGrabbedInterface : public UInterface
{
	GENERATED_BODY()
};
class ICanGrabbedInterface
{
	GENERATED_BODY()

public:
	bool bCanGrab = false;

	bool bIsPicked = false;

	AActor* Owner = nullptr;

public:
	virtual bool TryGrabbed() = 0;

	virtual bool TryReleased() = 0;
};
