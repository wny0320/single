// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemStateComponent.h"

// Sets default values for this component's properties
UItemStateComponent::UItemStateComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UItemStateComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
}


// Called every frame
void UItemStateComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UItemStateComponent::ReceiveDamage(float Impulse)
{
	if (Impulse > StandardImpulse)
	{
		CurItemState.CurPrice -= DestroyWeight * Impulse * CurItemState.CurPrice;
		UE_LOG(LogTemp, Display, TEXT("%s Current Price : %f"), *(GetOwner()->GetName()), CurItemState.CurPrice);
	}
	
}

