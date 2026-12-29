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

	Weapons.Empty();
	CurrentWeapon = nullptr;

	SpawnWeapon();

	if (Weapons.IsEmpty())
		return;
	EquipWeapon(CurrentWeaponIndex);


}

void UWeaponComponent::AttachWeaponToSocket(ABaseWeapon* lSpawnedWeapon, bool bEquipTo)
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

		EWeaponType lWeaponType = lSpawnedWeapon->GetWeaponType();
		if (!bEquipTo)
		{
			switch (lWeaponType) {
			case EWeaponType::None:
				UE_LOG(LogWeaponComponent, Warning, TEXT(" EWeaponType=None"));
				break;
			case EWeaponType::Pistol:
				WeaponSocketName = "SMGSocket";
				break;
			case EWeaponType::Rifle:
				WeaponSocketName = "RifleSocket";
				break;
			case EWeaponType::GrenadeLauncher:
				WeaponSocketName = "GrenadeSocket";
				break;
			case EWeaponType::Knife:
				WeaponSocketName = "KnifeSocket";
				break;
				//case EWeaponType::CurrentWeapon:
				//	WeaponSocketName = "WeaponSocket";
				//	break;
			default:
				break;
			}

			lSpawnedWeapon->AttachToComponent(lCharacterMesh, lAttachemntRules, WeaponSocketName);
		}
		else
			lSpawnedWeapon->AttachToComponent(lCharacterMesh, lAttachemntRules, "WeaponSocket");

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
		AttachWeaponToSocket(lSpawnedWeapon, false);
		Weapons.Add(lSpawnedWeapon);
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
	if (Weapons.IsEmpty())
		return;

	CurrentWeaponIndex = (CurrentWeaponIndex + 1) % Weapons.Num();
	EquipWeapon(CurrentWeaponIndex);
}

void UWeaponComponent::EquipWeapon(int32 WeaponIndex)
{
	if (Weapons.IsEmpty() || !Weapons.IsValidIndex(WeaponIndex))
		return;

	ABaseWeapon* lNewWeapon = Weapons[WeaponIndex];
	if (!lNewWeapon)
		return;

	if(IsValid(CurrentWeapon) && CurrentWeapon != lNewWeapon)
	{
		CurrentWeapon->StopFire();
		AttachWeaponToSocket(CurrentWeapon, false);
	}
	//lNewWeapon->SetWeaponType()
	CurrentWeapon = lNewWeapon;
	//lNewWeapon->SetWeaponType(EWeaponType::CurrentWeapon);
	AttachWeaponToSocket(CurrentWeapon, true);
	CurrentWeaponIndex = WeaponIndex;
}




