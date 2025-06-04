// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DungeonPartActor.h"
#include "DungeonPartPreviewActor.generated.h"

/**
 * 
 */
UCLASS()
class REPO_API ADungeonPartPreviewActor : public ADungeonPartActor
{
	GENERATED_BODY()
	
public:

	void Rotate();

	virtual void NotifyActorOnClicked(FKey ButtonPressed) override;

	
};
