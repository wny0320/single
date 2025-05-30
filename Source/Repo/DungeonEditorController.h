// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "DungeonEditorController.generated.h"

class UInputAction;
class UInputMappingContext;
class ADungeonPartPreviewActor;

/**
 * 
 */
UCLASS()
class REPO_API ADungeonEditorController : public APlayerController
{
	GENERATED_BODY()

public:

	virtual void OnPossess(APawn* aPawn) override;

	virtual void OnUnPossess() override;

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	void OnRotate();

	void BuildPart();

	void SetUpInput();

	UPROPERTY(BlueprintReadOnly, Category = "Input", EditAnywhere)
	TObjectPtr<UInputAction> IA_Rotate;

	UPROPERTY(BlueprintReadOnly, Category = "Input", EditAnywhere)
	TObjectPtr<UInputAction> IA_ReleaseLM;

	UPROPERTY(BlueprintReadOnly, Category = "Input", EditAnywhere)
	TObjectPtr<UInputMappingContext> IMC_Editor;

	UPROPERTY(BlueprintReadWrite, Category = "SelectedActor", EditAnywhere)
	TSubclassOf<ADungeonPartPreviewActor> SelectedActorClass;

	UPROPERTY(BlueprintReadWrite, Category = "Select", EditAnywhere)
	TObjectPtr<ADungeonPartPreviewActor> SelectedActorInstance;

	UFUNCTION(BlueprintCallable, Category = "Editor")
	void ChoosePart(ADungeonPartPreviewActor* ClickedActor);
};
