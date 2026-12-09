// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/DamageActor.h"
#include <Kismet/GameplayStatics.h>


ADamageActor::ADamageActor()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ADamageActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADamageActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	DrawDebugSphere(GetWorld(), GetActorLocation(), DamageRadius, Segments, FColor::Red);
	UGameplayStatics::ApplyRadialDamage(GetWorld(), BaseDamage, GetActorLocation(), DamageRadius, DamageTypeClass, {}, this, nullptr, bDoFullDamage, ECollisionChannel::ECC_Visibility);
}


