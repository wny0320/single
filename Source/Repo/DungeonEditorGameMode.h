// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "REPO_GameInstance.h"
#include "DungeonEditorGameMode.generated.h"

/**
 * 
 */
UCLASS()
class REPO_API ADungeonEditorGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly, Category = "Data", VisibleAnywhere)
	TObjectPtr<UDataTable> DT_Part;

	UPROPERTY(BlueprintReadOnly, Category = "Data", VisibleAnywhere)
	TArray<FDungeonPartInfo> ST_Parts;

	UFUNCTION()
	void Set_ST_Parts();

};
