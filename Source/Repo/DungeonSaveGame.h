// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "DungeonSaveGame.generated.h"


USTRUCT(BlueprintType)
struct FPlacedPartData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName PartID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Location;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Rotation;
};

UCLASS()
class REPO_API UDungeonSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "Parts", VisibleAnywhere)
	TArray<FPlacedPartData> PlacedParts;

	UPROPERTY(BlueprintReadOnly, Category = "Data", VisibleAnywhere)
	FString SlotName;

	UPROPERTY(BlueprintReadOnly, Category = "Data", VisibleAnywhere)
	FString SaveFileName;

	UPROPERTY(BlueprintReadOnly, Category = "Data", VisibleAnywhere)
	FDateTime SaveTime;

};
