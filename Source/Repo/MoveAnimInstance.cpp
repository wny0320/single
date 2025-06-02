// Fill out your copyright notice in the Description page of Project Settings.


#include "MoveAnimInstance.h"
#include "FirstPersonTest.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"

void UMoveAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	AFirstPersonTest* Pawn = Cast<AFirstPersonTest>(TryGetPawnOwner());
	if (IsValid(Pawn))
	{
		Speed = Pawn->GetCharacterMovement()->Velocity.Size2D();
		Direction = UKismetAnimationLibrary::CalculateDirection(Pawn->GetCharacterMovement()->Velocity, Pawn->GetActorRotation());
	}
}
