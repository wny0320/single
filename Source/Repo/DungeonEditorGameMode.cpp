// Fill out your copyright notice in the Description page of Project Settings.


#include "DungeonEditorGameMode.h"
#include "REPO_GameInstance.h"

void ADungeonEditorGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (GetWorld())
	{
		if (UREPO_GameInstance* GameInstance = Cast<UREPO_GameInstance>(GetWorld()->GetGameInstance()))
		{
			DT_Part = GameInstance->GetPartDataTable();
			Set_ST_Parts();
		}
	}
}

void ADungeonEditorGameMode::Set_ST_Parts()
{

	TArray<FDungeonPartInfo*> TempRows;
	DT_Part->GetAllRows(TEXT("LoadAllRows"), TempRows);

	ST_Parts.Empty();
	for (FDungeonPartInfo* Row : TempRows)
	{
		if (Row)
		{
			ST_Parts.Add(*Row);
		}
	}
}
