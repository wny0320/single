// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "ItemStateStruct.h"

#include "ItemStateComponent.generated.h"

class AItemBase;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class REPO_API UItemStateComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UItemStateComponent();

	UPROPERTY(BlueprintReadOnly, Category = "CurItemState", EditAnywhere)
	FCurItemState CurItemState;

	UPROPERTY(BlueprintReadOnly, Category = "CurItemState", EditAnywhere)
	AItemBase* ItemInstance = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	float DestroyWeight = 0.000001f;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	float StandardMass = 100.0f;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	float StandardVelocity = 100.0f;

	UPROPERTY(BlueprintReadWrite, Category = "CurItemState", EditAnywhere)
	float StandardImpulse = StandardVelocity * StandardMass;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "DamageFunc")
	virtual void ReceiveDamage(float Impulse);
};
