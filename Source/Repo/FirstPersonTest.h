// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "CanDamagedInterface.h"
#include "InputActionValue.h"

#include "FirstPersonTest.generated.h"

class UPhysicsHandleComponent;
class UCameraComponent;
class USpringArmComponent;
class UArrowComponent;
class UGrabComponent;
class UInputMappingContext;
class UInputAction;

UCLASS()
class REPO_API AFirstPersonTest : public ACharacter, public ICanDamagedInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AFirstPersonTest();

	UPROPERTY(BlueprintReadOnly, Category = "Components", VisibleAnywhere)
	TObjectPtr<UPhysicsHandleComponent> PhysicsHandle;

	UPROPERTY(BlueprintReadOnly, Category = "Components", VisibleAnywhere)
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(BlueprintReadOnly, Category = "Components", VisibleAnywhere)
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(BlueprintReadOnly, Category = "Components", VisibleAnywhere)
	TObjectPtr<UArrowComponent> GrabPosition;

	UPROPERTY(BlueprintReadOnly, Category = "Components", VisibleAnywhere)
	TObjectPtr<UGrabComponent> GrabComponent;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Jump;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Move;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Look;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_LeftMouseButton;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Crouch;


	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> IMC_FirstPerson;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


	UFUNCTION(BlueprintCallable, Category = "GrabFunc")
	virtual bool TryGrabObject();

	UFUNCTION(BlueprintCallable, Category = "GrabFunc")
	virtual bool TryReleaseObject();


	virtual void ReceiveDamage(FVector3d DamagedVelocity, float Impulse, AActor* DamageCauser = nullptr) override;

	UFUNCTION(BlueprintCallable, Category = "DamageFunc")
	virtual bool TryGetIsDead() const override;


	void Move(const FInputActionValue& Value);

	void Look(const FInputActionValue& Value);

	void Grab(const FInputActionValue& Value);

	void Release(const FInputActionValue& Value);

	void Crouch(const FInputActionValue& Value);

};
