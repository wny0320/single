// Fill out your copyright notice in the Description page of Project Settings.

#define PROJECTILE		ECC_GameTraceChannel1
#define PICKABLE		ECC_GameTraceChannel2
#define SAFEHOUSE		ECC_GameTraceChannel3
#define PICKED			ECC_GameTraceChannel4


#include "ItemBase.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

#include "ItemStateComponent.h"
#include "FirstPersonTest.h"

// Sets default values
AItemBase::AItemBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	RootComponent = BoxComponent;
	BoxComponent->SetBoxExtent(FVector(50.0f, 50.0f, 50.0f));
	BoxComponent->SetGenerateOverlapEvents(true);
	BoxComponent->SetSimulatePhysics(true);
	BoxComponent->SetCollisionProfileName(TEXT("Pickable"));
	OnActorBeginOverlap.AddDynamic(this, &AItemBase::OnItemOverlap);

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(BoxComponent);

	ItemStateComponent = CreateDefaultSubobject<UItemStateComponent>(TEXT("ItemStateComponent"));

}

// Called when the game starts or when spawned
void AItemBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AItemBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Velocity = GetVelocity();
}

bool AItemBase::TryGrabbed()
{

	return false;
}

bool AItemBase::TryReleased()
{
	return false;
}

void AItemBase::ReceiveDamage(FVector3d DamagedVelocity, float Impulse, AActor* DamageCauser)
{
	BoxComponent->AddImpulse(DamagedVelocity);
	ItemStateComponent->ReceiveDamage(Impulse);
}

bool AItemBase::TryGetIsDead() const
{
	return false;
}

void AItemBase::OnItemOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor && (OtherActor != this))
	{
		ImpulseAmount = Velocity.Length() * 100.0f;
		ReceiveDamage(Velocity, ImpulseAmount);
		ICanDamagedInterface* Target = Cast<ICanDamagedInterface>(OtherActor);

		if (Target)
		{
			Target->ReceiveDamage(-Velocity, ImpulseAmount);
		}
	}
}

