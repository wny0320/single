// Fill out your copyright notice in the Description page of Project Settings.


#include "FirstPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "FirstPersonTest.h"

void AFirstPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	UE_LOG(LogTemp, Warning, TEXT("OnPossess"));

	AFirstPersonTest* MyPawn = Cast<AFirstPersonTest>(InPawn);

	if (IsValid(MyPawn))
	{
		if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
		{
			if (UEnhancedInputLocalPlayerSubsystem* InputSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				if (MyPawn->IMC_FirstPerson)
				{
					UE_LOG(LogTemp, Warning, TEXT("InputBind"));
					InputSystem->AddMappingContext(MyPawn->IMC_FirstPerson, 0);
				}
			}
		}
	}
}

void AFirstPlayerController::OnUnPossess()
{
	Super::OnUnPossess();
}

void AFirstPlayerController::BeginPlay()
{
	Super::BeginPlay();
}
