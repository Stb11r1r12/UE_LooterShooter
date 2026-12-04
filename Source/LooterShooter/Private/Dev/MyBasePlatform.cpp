// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/MyBasePlatform.h"

// Sets default values
AMyBasePlatform::AMyBasePlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	Platform = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Platform"));
	SetRootComponent(Platform);

}

// Called when the game starts or when spawned
void AMyBasePlatform::BeginPlay()
{
	Super::BeginPlay();
	if (!IsValid(PlatoformTriger))
		return;
	PlatoformTriger->OnTrigerActivated.AddDynamic(this,&AMyBasePlatform::OnPlatformTriggerActivated);
	
}

void AMyBasePlatform::OnPlatformTriggerActivated(bool bIsActivated_In)
{
}

