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
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(Root);
	SpringArm->TargetArmLength = 5000.0f;
	SpringArm->AddLocalRotation(FRotator(-60.f,0.f,0.f));
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

}

void ADungeonEditorPawn::OnMove(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();

	FVector Forward = GetActorForwardVector();
	FVector Right = GetActorRightVector();

	Forward.Z = 0;
	Right.Z = 0;

	Forward.Normalize();
	Right.Normalize();

	FVector MoveDirection = Forward * Input.Y + Right * Input.X;

	float MoveSpeed = 3000.0f;
	AddActorWorldOffset(MoveDirection * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
}

void ADungeonEditorPawn::OnLook(const FInputActionValue& Value)
{
	if (bIsDownRM)
	{
		FVector2D LookVector = Value.Get<FVector2D>();
		float LookSpeed = 20.0f;

		SpringArm->AddRelativeRotation(FRotator(FMath::Clamp(LookVector.Y * LookSpeed, -90.0f, 90.0f), LookVector.X * LookSpeed, 0.0f));
	}
	
}

void ADungeonEditorPawn::StartLook()
{
	bIsDownRM = true;
}

void ADungeonEditorPawn::EndLook()
{
	bIsDownRM = false;
	SpringArm->SetWorldTransform(GetActorTransform());
	SpringArm->AddRelativeRotation(FRotator(-60.f, 0.f, 0.f));
}

void ADungeonEditorPawn::OnZoom(const FInputActionValue& Value)
{
	float Input = Value.Get<float>();

	SpringArm->TargetArmLength += Input * 1000.0f;

	SpringArm->TargetArmLength = FMath::Clamp(SpringArm->TargetArmLength, 1000.0f, 30000.0f);
}


void ADungeonEditorPawn::OnRotate(const FInputActionValue& Value)
{
	float Input = Value.Get<float>();

	AddActorWorldRotation(FRotator(0, Input * 45.0f, 0));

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
		PawnInputComponent->BindAction(IA_Down_MR, ETriggerEvent::Triggered, this, &ADungeonEditorPawn::StartLook);
		PawnInputComponent->BindAction(IA_Down_MR, ETriggerEvent::Completed, this, &ADungeonEditorPawn::EndLook);
		PawnInputComponent->BindAction(IA_Zoom, ETriggerEvent::Triggered, this, &ADungeonEditorPawn::OnZoom);
		PawnInputComponent->BindAction(IA_Rotate_Pawn, ETriggerEvent::Triggered, this, &ADungeonEditorPawn::OnRotate);
	}
}

