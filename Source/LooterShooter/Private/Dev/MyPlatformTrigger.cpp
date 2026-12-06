// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/MyPlatformTrigger.h"
#include "Net/UnrealNetwork.h"

// Sets default values
AMyPlatformTrigger::AMyPlatformTrigger()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetNetUpdateFrequency(10.0f);
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger_Box"));
	SetRootComponent(BoxCollision);
}

void AMyPlatformTrigger::Server_SetIsActivated_Implementation(bool bIsActivated_In)
{
	SetIsActivated(bIsActivated_In);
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

bool AMyPlatformTrigger::Multicast_SetIsActivated_Validate(bool bIsActivated_In)
{
	return false;
}

void AMyPlatformTrigger::Multicast_SetIsActivated_Implementation(bool bIsActivated_In)
{
	bIsActivated = bIsActivated_In;
	if (OnTrigerActivated.IsBound()) {
		OnTrigerActivated.Broadcast(bIsActivated);
	}
}

void AMyPlatformTrigger::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams RepParams;

	RepParams.RepNotifyCondition = REPNOTIFY_Always;
	//DOREPLIFETIME_WITH_PARAMS(AMyPlatformTrigger, bIsActivated, RepParams);
}

void AMyPlatformTrigger::OnTriggerOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	APawn* OtherPawn = Cast<APawn> (OtherActor);
	if (!IsValid(OtherPawn))
		return;
	OverlapPawns.AddUnique(OtherPawn);
	//if (OtherPawn->IsLocallyControlled() || GetLocalRole() == ROLE_Authority) {
	//if (GetLocalRole() == ROLE_Authority) {
	if (OtherPawn->IsLocallyControlled()) {
		if (!bIsActivated && OverlapPawns.Num() > 0) {
			//bIsActivated = true;
			//Multicast_SetIsActivated(true);
			Server_SetIsActivated(true);
			
		}
	}
}
	
void AMyPlatformTrigger::OnTriggerOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	APawn* OtherPawn = Cast<APawn>(OtherActor);
	if (!IsValid(OtherPawn))
		return;
	OverlapPawns.RemoveSingleSwap(OtherPawn);
	//if (OtherPawn->IsLocallyControlled() || GetLocalRole() == ROLE_Authority) {
	//if (GetLocalRole() == ROLE_Authority) {
	if (OtherPawn->IsLocallyControlled()){
		if (bIsActivated && OverlapPawns.Num() == 0) {
			//bIsActivated = false;
			//Multicast_SetIsActivated(false);
			Server_SetIsActivated(false);
		}
	}
	
}
