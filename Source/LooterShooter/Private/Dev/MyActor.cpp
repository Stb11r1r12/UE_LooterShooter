// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	//MySimpleDeligate.	
	MyBPDelegate.Broadcast(10.0f);
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	PrintActorData();
}


float AMyActor::MSBuff_Implementation(float multiply)
{
	return movementSpeed * multiply;
}

float AMyActor::Buff(int buff, int debuff)
{
	return (float)baseDamage * buff / debuff;
}



