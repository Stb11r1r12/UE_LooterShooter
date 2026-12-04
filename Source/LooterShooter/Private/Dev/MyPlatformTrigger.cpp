// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/MyPlatformTrigger.h"
#include "Net/UnrealNetwork.h"

// Sets default values
AMyPlatformTrigger::AMyPlatformTrigger()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger_Box"));
	SetRootComponent(BoxCollision);
}

// Called when the game starts or when spawned
void AMyPlatformTrigger::BeginPlay()
{
	Super::BeginPlay();
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AMyPlatformTrigger::OnTriggerOverlapBegin);
	BoxCollision->OnComponentEndOverlap.AddDynamic(this, &AMyPlatformTrigger::OnTriggerOverlapEnd);
}

void AMyPlatformTrigger::SetIsActivated(bool bIsActivated_In) {
	bIsActivated = bIsActivated_In;
	if (OnTrigerActivated.IsBound()) {
		OnTrigerActivated.Broadcast(bIsActivated);
	}
}

void AMyPlatformTrigger::OnRep_IsActivated(bool bIsActivated_prev)
{
	SetIsActivated(bIsActivated);
}

void AMyPlatformTrigger::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMyPlatformTrigger, bIsActivated);
}

void AMyPlatformTrigger::OnTriggerOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APawn* OtherPawn = Cast<APawn> (OtherActor);
	if (!IsValid(OtherPawn))
		return;
	OverlapPawns.AddUnique(OtherPawn);
	if (!bIsActivated && OverlapPawns.Num() > 0) {
		SetIsActivated(true);
	}
}
	
void AMyPlatformTrigger::OnTriggerOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	APawn* OtherPawn = Cast<APawn>(OtherActor);
	if (!IsValid(OtherPawn))
		return;
	OverlapPawns.RemoveSingleSwap(OtherPawn);
	if (bIsActivated && OverlapPawns.Num() == 0) {
		SetIsActivated(false);
	}
}
