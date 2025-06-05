// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "DungeonSaveGame.h"
#include "DungeonPartPreviewActor.h"
#include "DungeonPartActor.h"
#include "REPO_GameInstance.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct FDungeonPartInfo : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString PartName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName PartID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ADungeonPartPreviewActor> PartPreviewClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ADungeonPartActor> PartActualClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* IconImage;
};

USTRUCT(BlueprintType)
struct FSaveSlotInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	int32 SlotIndex;

	UPROPERTY(BlueprintReadWrite)
	FString SlotName;

	UPROPERTY(BlueprintReadWrite)
	FString SaveFileName;

	UPROPERTY(BlueprintReadWrite)
	FDateTime SaveTime;

	UPROPERTY(BlueprintReadWrite)
	bool bIsValid = false;
};

UCLASS()
class REPO_API UREPO_GameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SaveDungeonToSlot(int32 SlotIndex, const TArray<FPlacedPartData>& Parts, const FString& SaveFileName);

	UFUNCTION(BlueprintCallable)
	TArray<FPlacedPartData> LoadDungeonFromSlot(int32 SlotIndex);

	UFUNCTION(BlueprintCallable)
	void DeleteDungeonSlot(int32 SlotIndex);

	UFUNCTION(BlueprintCallable)
	void RequestSave(int32 SlotIndex, const FString& SaveFileName);

	UFUNCTION(BlueprintCallable)
	void RequestLoad(int32 SlotIndex);

	UPROPERTY()
	int32 PendingSlotIndex = -1;

	UFUNCTION(BlueprintCallable)
	void SetPendingSlotIndex(int32 Index);

	UFUNCTION(BlueprintCallable)
	int32 GetPendingSlotIndex() const;

	UFUNCTION(BlueprintCallable)
	TArray<FPlacedPartData> CollectPlacedParts(UWorld* World);

	UFUNCTION(BlueprintCallable)
	void SpawnDungeonParts(const TArray<FPlacedPartData>& Parts);

	UFUNCTION(BlueprintCallable)
	void SettingNewLevel();

	UFUNCTION(BlueprintCallable)
	TSubclassOf<AActor> FindClassByPartID(FName PartID);

	UFUNCTION(BlueprintCallable)
	FName FindPartIDByClass(TSubclassOf<AActor> TargetClass);

	UPROPERTY(BlueprintReadWrite, Category = "Data", EditAnywhere)
	UDataTable* DT_DungeonPart;

	UFUNCTION(BlueprintCallable)
	FSaveSlotInfo GetSaveSlotInfo(int32 SlotIndex);

	UFUNCTION(BlueprintCallable)
	UDataTable* GetPartDataTable();

private:
	FString GetSlotName(int32 SlotIndex) const;
};
