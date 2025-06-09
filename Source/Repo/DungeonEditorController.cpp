// Fill out your copyright notice in the Description page of Project Settings.


#include "DungeonEditorController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "DungeonEditorPawn.h"
#include "DungeonPartPreviewActor.h"
#include "FunctionLibrary_SnapGrid.h"

void ADungeonEditorController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);

	ADungeonEditorPawn* EditorPawn = Cast<ADungeonEditorPawn>(aPawn);

	if (IsValid(EditorPawn))
	{
		if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
		{
			if (UEnhancedInputLocalPlayerSubsystem* InputSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				if (EditorPawn->IMC_Editor_Pawn)
				{
					InputSystem->AddMappingContext(EditorPawn->IMC_Editor_Pawn, 0);
				}
			}
		}
	}
}

void ADungeonEditorController::OnUnPossess()
{
}


void ADungeonEditorController::BeginPlay()
{
	Super::BeginPlay();

	bEnableClickEvents = true;

	bShowMouseCursor = true;

	SetUpInput();

}

void ADungeonEditorController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(SelectedActorClass)) return;

	if (IsValid(SelectedActorClass)&& IsValid(SelectedActorInstance))
	{
		FHitResult HitResult;
		if (GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), true, HitResult))
		{
			FVector SnappedLocation = UFunctionLibrary_SnapGrid::SnapToGrid(HitResult.Location, 1000.0f);

			SnappedLocation.Z = 0.0f;

			SelectedActorInstance->SetActorLocation(SnappedLocation);
		}
	}
}

void ADungeonEditorController::OnRotate()
{
	if (IsValid(SelectedActorInstance.Get()))
	{
		SelectedActorInstance->Rotate();
	}
}

void ADungeonEditorController::BuildPart()
{
	if (IsValid(SelectedActorClass) && IsValid(SelectedActorInstance))
	{
		FTransform SpawnTransfrom = SelectedActorInstance->GetActorTransform();

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		GetWorld()->SpawnActor<ADungeonPartPreviewActor>(SelectedActorClass, SpawnTransfrom);
		SelectedActorInstance->Destroy();
		SelectedActorInstance = nullptr;
		SelectedActorClass = nullptr;
	}
}

void ADungeonEditorController::SetUpInput()
{
	UEnhancedInputComponent* ControllerInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (ControllerInputComponent)
	{
		ControllerInputComponent->BindAction(IA_Rotate, ETriggerEvent::Started, this, &ADungeonEditorController::OnRotate);
		ControllerInputComponent->BindAction(IA_ReleaseLM, ETriggerEvent::Completed, this, &ADungeonEditorController::BuildPart);
	}

	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (IMC_Editor)
			{
				InputSystem->AddMappingContext(IMC_Editor, 1);
			}
		}
	}
}

void ADungeonEditorController::ChoosePart(ADungeonPartPreviewActor* ClickedActor)
{
	if (IsValid(ClickedActor))
	{
		SelectedActorInstance = ClickedActor;
		SelectedActorClass = ClickedActor->GetClass();
	}
}
