// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CanDamagedInterface.generated.h"

/**
 * 
 */
UINTERFACE(MinimalAPI, Blueprintable)
class UCanDamagedInterface : public UInterface
{
	GENERATED_BODY()
};

class REPO_API ICanDamagedInterface
{
	GENERATED_BODY()

public:
	virtual bool GetDamage(float Amount, AActor* DamageCauser = nullptr) = 0;
	virtual bool IsDead() const = 0;
};
