// Fill out your copyright notice in the Description page of Project Settings.

#define PROJECTILE		ECC_GameTraceChannel1
#define PICKABLE		ECC_GameTraceChannel2
#define SAFEHOUSE		ECC_GameTraceChannel3
#define PICKED			ECC_GameTraceChannel4


#include "FirstPersonTest.h"

#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/ArrowComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/KismetMathLibrary.h"

#include "GrabComponent.h"

// Sets default values
AFirstPersonTest::AFirstPersonTest()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PhysicsHandle = CreateDefaultSubobject<UPhysicsHandleComponent>(TEXT("PhysicsHandle"));

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetCapsuleComponent());
	SpringArm->TargetArmLength = 0.0f;
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->SocketOffset = FVector3d(0.0f, 0.0f, 60.0f);
	SpringArm->bDoCollisionTest = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	Camera->bUsePawnControlRotation = true;

	GetMesh()->SetupAttachment(Camera);
	GetMesh()->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, -(GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + SpringArm->SocketOffset.Z)),
		FRotator(0.0f, -90.0f, 0.0f));
	GetMesh()->bOwnerNoSee = true;
	GetMesh()->HideBoneByName(TEXT("head"), PBO_None);

	GrabPosition = CreateDefaultSubobject<UArrowComponent>(TEXT("GrabPosition"));
	GrabPosition->SetupAttachment(Camera);
	GrabPosition->SetRelativeLocation(FVector(500.0f, 0.0f, 0.0f));

	GrabComponent = CreateDefaultSubobject<UGrabComponent>(TEXT("GrabComponent"));
}

// Called when the game starts or when spawned
void AFirstPersonTest::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFirstPersonTest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

// Called to bind functionality to input
void AFirstPersonTest::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* UEIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (UEIC)
	{
		UEIC->BindAction(IA_Jump, ETriggerEvent::Triggered, this, &AFirstPersonTest::Jump);
		UEIC->BindAction(IA_Jump, ETriggerEvent::Canceled, this, &AFirstPersonTest::StopJumping);

		UEIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AFirstPersonTest::Move);

		UEIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AFirstPersonTest::Look);

		UEIC->BindAction(IA_LeftMouseButton, ETriggerEvent::Triggered, this, &AFirstPersonTest::Grab);
		UEIC->BindAction(IA_LeftMouseButton, ETriggerEvent::Canceled, this, &AFirstPersonTest::Release);

		UEIC->BindAction(IA_Crouch, ETriggerEvent::Triggered, this, &AFirstPersonTest::Crouch);
	}
}

bool AFirstPersonTest::TryGrabObject()
{
	FHitResult HitResult;
	bool bSuccess = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
		Camera->GetComponentLocation(),
		(Camera->GetForwardVector() * GrabComponent->GrabDistance) + Camera->GetComponentLocation(),
		TArray<TEnumAsByte<EObjectTypeQuery>>{UEngineTypes::ConvertToObjectType(ECollisionChannel::PICKABLE)},
		false,
		TArray<AActor*, FDefaultAllocator>{ GetOwner() },
		EDrawDebugTrace::ForDuration,
		HitResult,
		true);
	if (bSuccess)
	{
		return GrabComponent->TryGrab(HitResult.GetActor());
	}
	return false;
}

bool AFirstPersonTest::TryReleaseObject()
{
	return false;
}

void AFirstPersonTest::ReceiveDamage(FVector3d DamagedVelocity, float Impulse, AActor* DamageCauser)
{
}

bool AFirstPersonTest::TryGetIsDead() const
{
	return false;
}

void AFirstPersonTest::Move(const FInputActionValue& Value)
{
	FVector2d MoveAxis = Value.Get<FVector2d>();

	AddMovementInput(GetActorForwardVector(), MoveAxis.Y);
	AddMovementInput(GetActorRightVector(), MoveAxis.X);
}

void AFirstPersonTest::Look(const FInputActionValue& Value)
{
	FVector2D LookAxis = Value.Get<FVector2D>();

	AddControllerYawInput(LookAxis.X);
	AddControllerPitchInput(LookAxis.Y);
}

void AFirstPersonTest::Grab(const FInputActionValue& Value)
{
}

void AFirstPersonTest::Release(const FInputActionValue& Value)
{
}

void AFirstPersonTest::Crouch(const FInputActionValue& Value)
{
}

