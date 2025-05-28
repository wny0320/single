// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemStateStruct.h"
#include "ItemBase.h"

#include "ItemStateComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class REPO_API UItemStateComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UItemStateComponent();

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	FCurItemState CurItemState;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	AItemBase* ItemInstance = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	float DestroyWeight = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	float StandardImpulse = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	float StandardMass = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	float StandardVelocity = 0.0f;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
