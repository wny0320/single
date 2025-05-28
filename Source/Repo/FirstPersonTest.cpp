// Fill out your copyright notice in the Description page of Project Settings.


#include "FirstPersonTest.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/ArrowComponent.h"


// Sets default values
AFirstPersonTest::AFirstPersonTest()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PhysicsHandle = CreateDefaultSubobject<UPhysicsHandleComponent>(TEXT("PhysicsHandle"));

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetCapsuleComponent());
	SpringArm->TargetArmLength = 0.0f;
	SpringArm->SocketOffset = FVector3d(0.0f, 0.0f, 60.0f);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	GetMesh()->SetupAttachment(Camera);
	GetMesh()->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, -(GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + SpringArm->SocketOffset.Z)),
		FRotator(0.0f, -90.0f, 0.0f));

	GrabPosition = CreateDefaultSubobject<UArrowComponent>(TEXT("GrabPosition"));
	GrabPosition->SetupAttachment(Camera);
	GrabPosition->SetRelativeLocation(FVector(500.0f, 0.0f, 0.0f));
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

}

void AFirstPersonTest::TryGrabObject()
{
}

void AFirstPersonTest::TryReleaseObject()
{
}

