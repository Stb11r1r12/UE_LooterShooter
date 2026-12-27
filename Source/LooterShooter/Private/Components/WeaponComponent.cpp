// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/WeaponComponent.h"
#include "Weapons/BaseWeapon.h"

UWeaponComponent::UWeaponComponent()
{

	PrimaryComponentTick.bCanEverTick = false;

}

void UWeaponComponent::BeginPlay()
{
	Super::BeginPlay();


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




