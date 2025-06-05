// Fill out your copyright notice in the Description page of Project Settings.


#include "DungeonPartActor.h"
#include "REPO_GameInstance.h"

// Sets default values
ADungeonPartActor::ADungeonPartActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ADungeonPartActor::BeginPlay()
{
	Super::BeginPlay();

	if (GetWorld())
	{
		UREPO_GameInstance* GameInstance = Cast<UREPO_GameInstance>(GetWorld()->GetGameInstance());
		if (GameInstance)
		{
			PartID = GameInstance->FindPartIDByClass(GetClass());
		}
	}
	
}

// Called every frame
void ADungeonPartActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}



