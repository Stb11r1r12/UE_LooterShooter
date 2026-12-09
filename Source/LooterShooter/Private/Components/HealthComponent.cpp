#include "Components/HealthComponent.h"
DEFINE_LOG_CATEGORY(LogHealthComponent);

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
	UE_LOG(LogHealthComponent, Warning, TEXT("Health Component -> SetHealth()"))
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
	SetCurrentHealth(MaxHealth);
	Owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::GetDamage);
	UE_LOG(LogHealthComponent, Warning, TEXT ("Health Component Initialization"))
	
}



