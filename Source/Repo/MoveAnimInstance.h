// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "MoveAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class REPO_API UMoveAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadOnly, Category = "State", VisibleAnywhere)
	float Speed;

	UPROPERTY(BlueprintReadOnly, Category = "State", VisibleAnywhere)
	float Direction;
};
