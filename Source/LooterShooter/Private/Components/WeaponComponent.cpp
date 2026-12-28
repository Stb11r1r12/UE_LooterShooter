// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/WeaponComponent.h"
#include <Player/BaseCharacter.h>
#include "Weapons/BaseWeapon.h"

DEFINE_LOG_CATEGORY(LogWeaponComponent);

UWeaponComponent::UWeaponComponent()
{

	PrimaryComponentTick.bCanEverTick = false;

}

void UWeaponComponent::BeginPlay()
{
	Super::BeginPlay();

	Owner = Cast<AActor>(GetOwner());

	if (!Owner) {
		UE_LOG(LogWeaponComponent, Warning, TEXT("Error Component has no Owner"));
		return;
	}

	SpawnWeapon();

}

void UWeaponComponent::AttachWeaponToSocket(ABaseWeapon* lSpawnedWeapon)
{
	if (!lSpawnedWeapon)
		return;
	auto lCharacter = Cast<ABaseCharacter>(Owner);
	if (lCharacter)
	{
		auto lCharacterMesh = lCharacter->GetMesh();

		if (!lCharacterMesh)
			return;

		FAttachmentTransformRules lAttachemntRules(EAttachmentRule::SnapToTarget, true);
		lSpawnedWeapon->AttachToComponent(lCharacterMesh, lAttachemntRules, WeaponSocketName);
		//lSpawnedWeapon->AttachToComponent(lCharacterMesh, FAttachmentTransformRules::KeepRelativeTransform, WeaponSocketName);
	}
		

}

void UWeaponComponent::SpawnWeapon()
{
	if (!GetWorld())
		return;

	for (auto lWeaponClass : WeaponClasses) {
		if (!lWeaponClass)
			continue;
		ABaseWeapon* lSpawnedWeapon = GetWorld()->SpawnActor<ABaseWeapon>(lWeaponClass);
		if (!lSpawnedWeapon)
			continue;

		lSpawnedWeapon->SetOwner(Owner);
		AttachWeaponToSocket(lSpawnedWeapon);
	}
}

void UWeaponComponent::StartFire()
{
	if (CurrentWeapon == nullptr)
		return;

	CurrentWeapon->StartFire();
}

void UWeaponComponent::StopFire()
{
	if (CurrentWeapon == nullptr)
		return;

	CurrentWeapon->StopFire();
}

void UWeaponComponent::Reload()
{
	if (CurrentWeapon == nullptr)
		return;

	CurrentWeapon->Reload();
}

void UWeaponComponent::NextWeapon()
{
}




