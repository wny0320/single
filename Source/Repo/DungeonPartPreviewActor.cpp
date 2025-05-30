// Fill out your copyright notice in the Description page of Project Settings.


#include "DungeonPartPreviewActor.h"
#include "Kismet/GameplayStatics.h"
#include "DungeonEditorController.h"

void ADungeonPartPreviewActor::Rotate()
{
	AddActorLocalRotation(FRotator(0, 90.0f, 0));
}

void ADungeonPartPreviewActor::NotifyActorOnClicked(FKey ButtonPressed)
{
	Super::NotifyActorOnClicked(ButtonPressed);

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (ADungeonEditorController* EditorController = Cast<ADungeonEditorController>(PC))
	{
		EditorController->ChoosePart(this);
	}
}
