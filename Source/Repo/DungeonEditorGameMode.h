// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DungeonEditorGameMode.generated.h"

/**
 * 
 */
UCLASS()
class REPO_API ADungeonEditorGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite, Category = "Data", EditAnywhere)
	TObjectPtr<UDataTable> DT_Part;

};
