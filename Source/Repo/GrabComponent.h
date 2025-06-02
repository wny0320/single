// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "CanGrabbedInterface.h"
#include "ItemBase.h"

#include "GrabComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class REPO_API UGrabComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UGrabComponent();

	// Must Move To Player State
	UPROPERTY(BlueprintReadWrite, Category = "Data", VisibleAnywhere)
	TScriptInterface<ICanGrabbedInterface> GrabbedObject = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "Data", VisibleAnywhere)
	FVector GrabbedLocation;

	UPROPERTY(BlueprintReadWrite, Category = "Data", VisibleAnywhere)
	float GrabDistance = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Data", VisibleAnywhere)
	float GrabDistanceOffset = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Data", VisibleAnywhere)
	float InterpolationWeight = 0.0f;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "GrabFunc")
	bool TryGrab(AActor* TargetActor);

	UFUNCTION(BlueprintCallable, Category = "GrabFunc")
	bool TryRelease();

	UFUNCTION(BlueprintCallable, Category = "GrabFunc")
	void UpdateGrabbedObjectTransform();
};
