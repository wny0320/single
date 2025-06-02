// Fill out your copyright notice in the Description page of Project Settings.


#include "GrabComponent.h"
#include "FirstPersonTest.h"

// Sets default values for this component's properties
UGrabComponent::UGrabComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UGrabComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UGrabComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool UGrabComponent::TryGrab(AActor* TargetActor)
{
	ICanGrabbedInterface* GrabInterface;
	GrabInterface = Cast<ICanGrabbedInterface>(TargetActor);
	if (GrabInterface)
	{
		if (GrabInterface->bCanGrab)
		{
			return GrabInterface->TryGrabbed();
		}
	}
	return false;
}

bool UGrabComponent::TryRelease()
{
	return false;
}

void UGrabComponent::UpdateGrabbedObjectTransform()
{
}

