// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "CanGrabbedInterface.h"
#include "CanDamagedInterface.h"
#include "ItemBase.generated.h"

class UItemStateComponent;
class UStaticMeshComponent;
class UBoxComponent;
class UGrabComponent;

UCLASS()
class REPO_API AItemBase : public AActor, public ICanGrabbedInterface, public ICanDamagedInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AItemBase();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player")
	TArray<TObjectPtr<UGrabComponent>> OwnerArray;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Body;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UItemStateComponent> ItemStateComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> BoxComponent;

	FVector3d Velocity = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Data")
	float ImpulseAmount = 0.0f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "GrabFunc")
	virtual bool TryGrabbed() override;

	UFUNCTION(BlueprintCallable, Category = "GrabFunc")
	virtual bool TryReleased() override;

	virtual void ReceiveDamage(FVector3d DamagedVelocity, float Impulse, AActor* DamageCauser = nullptr) override;

	UFUNCTION(BlueprintCallable, Category = "DamageFunc")
	virtual bool TryGetIsDead() const override;

	UFUNCTION(BlueprintCallable, Category = "OverlapFunc")
	virtual void OnItemOverlap(AActor* OverlappedActor, AActor* OtherActor);
};
