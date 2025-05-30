// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "DungeonEditorPawn.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;

UCLASS()
class REPO_API ADungeonEditorPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ADungeonEditorPawn();

	UPROPERTY(BlueprintReadOnly, Category = "Components", VisibleAnywhere)
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(BlueprintReadOnly, Category = "Components", VisibleAnywhere)
	TObjectPtr<USpringArmComponent> SpringArm;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(BlueprintReadOnly, Category = "Input", EditAnywhere)
	TObjectPtr<UInputAction> IA_Move;

	UPROPERTY(BlueprintReadOnly, Category = "Input", EditAnywhere)
	TObjectPtr<UInputAction> IA_Look;

	UPROPERTY(BlueprintReadOnly, Category = "Input", EditAnywhere)
	TObjectPtr<UInputAction> IA_Zoom;

	UPROPERTY(BlueprintReadOnly, Category = "Input", EditAnywhere)
	TObjectPtr<UInputAction> IA_Rotate;

	UPROPERTY(BlueprintReadOnly, Category = "Input", EditAnywhere)
	TObjectPtr<UInputMappingContext> IMC_Editor_Pawn;

	void OnMove(const FInputActionValue& Value);

	void OnLook(const FInputActionValue& Value);

	void OnZoom(const FInputActionValue& Value);

	void OnRotate(const FInputActionValue& Value);
};
