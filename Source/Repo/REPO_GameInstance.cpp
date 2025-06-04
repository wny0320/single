// Fill out your copyright notice in the Description page of Project Settings.


#include "REPO_GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "DungeonSaveGame.h"
#include "DungeonPartActor.h"
#include "EngineUtils.h"

TArray<FPlacedPartData> UREPO_GameInstance::CollectPlacedParts(UWorld* World)
{
	TArray<FPlacedPartData> CollectedParts;

	for (TActorIterator<ADungeonPartActor> It(World); It; ++It)
	{
		ADungeonPartActor* Part = *It;
		if (Part)
		{
			FPlacedPartData Data;
			Data.PartID = Part->PartID;
			Data.Location = Part->GetActorLocation();
			Data.Rotation = Part->GetActorRotation();
			CollectedParts.Add(Data);
		}
	}

	return CollectedParts;
}

void UREPO_GameInstance::SpawnDungeonParts(const TArray<FPlacedPartData>& Parts)
{
	UWorld* World = GetWorld();

	for (const FPlacedPartData& Data : Parts)
	{
		TSubclassOf<AActor> SpawnClass = FindClassByPartID(Data.PartID);
		if (SpawnClass)
		{
			AActor* Spawned = World->SpawnActor<AActor>(SpawnClass, Data.Location, Data.Rotation);
			if (!Spawned)
			{
				UE_LOG(LogTemp, Warning, TEXT("Failed to spawn part: %s"), *Data.PartID.ToString());
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("No matching class for PartID: %s"), *Data.PartID.ToString());
		}
	}
}

void UREPO_GameInstance::SettingNewLevel()
{
	int32 SlotIndex = GetPendingSlotIndex();

	TArray<FPlacedPartData> LoadedParts = LoadDungeonFromSlot(SlotIndex);

	SpawnDungeonParts(LoadedParts);

	PendingSlotIndex = -1;
}

TSubclassOf<AActor> UREPO_GameInstance::FindClassByPartID(FName PartID)
{
	if (!DT_Part)
	{
		return nullptr;
	}

	const FPartInfoRow* Row = DT_Part->FindRow<FPartInfoRow>(PartID, TEXT("PartID"));
	if (Row)
	{
		return Row->PartClass;
	}
	return nullptr;
}

FSaveSlotInfo UREPO_GameInstance::GetSaveSlotInfo(int32 SlotIndex)
{
	FSaveSlotInfo Info;
	Info.SlotIndex = SlotIndex;

	if (UGameplayStatics::DoesSaveGameExist(GetSlotName(SlotIndex), 0))
	{
		UDungeonSaveGame* Loaded = Cast<UDungeonSaveGame>(UGameplayStatics::LoadGameFromSlot(GetSlotName(SlotIndex), 0));

		if (Loaded)
		{
			Info.SlotName = Loaded->SlotName;
			Info.SaveTime = Loaded->SaveTime;
			Info.SaveFileName = Loaded->SaveFileName;
			Info.bIsValid = true;
		}
	}

	return Info;
}

FString UREPO_GameInstance::GetSlotName(int32 SlotIndex) const
{
	return FString::Printf(TEXT("DungeonSlot_%d"), SlotIndex);
}

void UREPO_GameInstance::SaveDungeonToSlot(int32 SlotIndex, const TArray<FPlacedPartData>& Parts, const FString& SaveFileName)
{
	if (SlotIndex < 1 || SlotIndex > 6)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid SlotIndex for Save: %d"), SlotIndex);
		return;
	}

	UDungeonSaveGame* SaveData = NewObject<UDungeonSaveGame>();
	SaveData->PlacedParts = Parts;
	SaveData->SaveTime = FDateTime::Now();
	SaveData->SaveFileName = SaveFileName;
	SaveData->SlotName = GetSlotName(SlotIndex);

	if (UGameplayStatics::SaveGameToSlot(SaveData, GetSlotName(SlotIndex), 0))
	{
		UE_LOG(LogTemp, Log, TEXT("Dungeon saved to slot %d"), SlotIndex);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to save dungeon to slot %d"), SlotIndex);
	}
}

TArray<FPlacedPartData> UREPO_GameInstance::LoadDungeonFromSlot(int32 SlotIndex)
{
	TArray<FPlacedPartData> LoadedParts;

	if (SlotIndex < 1 || SlotIndex > 6)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid SlotIndex for Load: %d"), SlotIndex);
		return LoadedParts;
	}

	if (UGameplayStatics::DoesSaveGameExist(GetSlotName(SlotIndex), 0))
	{
		UDungeonSaveGame* LoadedData = Cast<UDungeonSaveGame>(
			UGameplayStatics::LoadGameFromSlot(GetSlotName(SlotIndex), 0));
		if (LoadedData)
		{
			LoadedParts = LoadedData->PlacedParts;
			UE_LOG(LogTemp, Log, TEXT("Dungeon loaded from slot %d (%d parts)"), SlotIndex, LoadedParts.Num());
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to cast loaded SaveGame %s"), *GetSlotName(SlotIndex));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("No save found in slot %d"), SlotIndex);
	}

	return LoadedParts;
}

void UREPO_GameInstance::DeleteDungeonSlot(int32 SlotIndex)
{
	if (SlotIndex < 1 || SlotIndex > 6)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid SlotIndex for Delete: %d"), SlotIndex);
		return;
	}

	if (UGameplayStatics::DeleteGameInSlot(GetSlotName(SlotIndex), 0))
	{
		UE_LOG(LogTemp, Log, TEXT("Deleted dungeon save in slot %d"), SlotIndex);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to delete save in slot %d"), SlotIndex);
	}
}

void UREPO_GameInstance::RequestSave(int32 SlotIndex, const FString& SaveFileName)
{
	TArray<FPlacedPartData> CollectedParts = CollectPlacedParts(GetWorld());
	SaveDungeonToSlot(SlotIndex, CollectedParts, SaveFileName);
}

void UREPO_GameInstance::RequestLoad(int32 SlotIndex)
{
	SetPendingSlotIndex(SlotIndex);

	UGameplayStatics::OpenLevel(this, FName("DungeonMap1"));
}

void UREPO_GameInstance::SetPendingSlotIndex(int32 Index)
{
	PendingSlotIndex = Index;
}

int32 UREPO_GameInstance::GetPendingSlotIndex() const
{
	return PendingSlotIndex;
}
