// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/MyPlatformTrigger.h"

// Sets default values
AMyPlatformTrigger::AMyPlatformTrigger()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger_Box"));
	SetRootComponent(BoxCollision);
}

// Called when the game starts or when spawned
void AMyPlatformTrigger::BeginPlay()
{
	Super::BeginPlay();
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AMyPlatformTrigger::OnTriggerOverlapBegin);
}



