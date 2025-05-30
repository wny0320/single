// Fill out your copyright notice in the Description page of Project Settings.


#include "DungeonEditorPawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputMappingContext.h"
#include "EnhancedInputComponent.h"

// Sets default values
ADungeonEditorPawn::ADungeonEditorPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 10000.0f;
	SpringArm->AddRelativeRotation(FRotator(-60.f,0.f,0.f));

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

}

void ADungeonEditorPawn::OnMove(const FInputActionValue& Value)
{
}

void ADungeonEditorPawn::OnLook(const FInputActionValue& Value)
{
}

void ADungeonEditorPawn::OnZoom(const FInputActionValue& Value)
{
}

void ADungeonEditorPawn::OnRotate(const FInputActionValue& Value)
{
}

// Called when the game starts or when spawned
void ADungeonEditorPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADungeonEditorPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ADungeonEditorPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* PawnInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (PawnInputComponent)
	{
		PawnInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ADungeonEditorPawn::OnMove);
		PawnInputComponent->BindAction(IA_Look, ETriggerEvent::Triggered, this, &ADungeonEditorPawn::OnLook);
		PawnInputComponent->BindAction(IA_Zoom, ETriggerEvent::Triggered, this, &ADungeonEditorPawn::OnZoom);
		PawnInputComponent->BindAction(IA_Zoom, ETriggerEvent::Triggered, this, &ADungeonEditorPawn::OnRotate);
	}
}

