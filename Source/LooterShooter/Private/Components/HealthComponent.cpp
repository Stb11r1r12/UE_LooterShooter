// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/HealthComponent.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}

void UHealthComponent::SetCurrentHealth(float newHealth)
{
	//CurrentHealth = newHealth;
	float UpdatedHealth = FMath::Clamp(newHealth, 0.0f, MaxHealth);
	CurrentHealth = UpdatedHealth;
	OnHealthChanged.Broadcast(CurrentHealth, UpdatedHealth);
}

//DamagedActor, Damage, const class UDamageType*, DamageType, class AController*, InstigatedBy, AActor*, DamageCauser
void UHealthComponent::GetDamage(AActor* DamagedActor, float BaseDamage, const class UDamageType* DamageType, AController* EventInstigator, AActor* DamageCauser)
{
	if (BaseDamage <= 0.0f || isDead())
		return;
	//CurrentHealth -= BaseDamage;
	float NewHealth = CurrentHealth - BaseDamage;
	SetCurrentHealth(NewHealth);
	if (isDead()) {
		OnDeath.Broadcast();
	}

}

void UHealthComponent::AddHealth(float HealthToAdd)
{
	//CurrentHealth = newHealth;
	float UpdatedHealth = FMath::Clamp(HealthToAdd, 0.0f, MaxHealth);
	CurrentHealth = UpdatedHealth;
	OnHealthChanged.Broadcast(CurrentHealth, UpdatedHealth);
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();

	if (!Owner)
		return;

	Owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::GetDamage);
	
}



