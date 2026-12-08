// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include"LooterShooter.h"
#include "HealthComponent.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(LogHealthComponent, All, All);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LOOTERSHOOTER_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

private:

	float CurrentHealth = 0.0f;

protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth = 100.0f;

public:
	FOnHealthChangedSignature OnHealthChanged;
	FOnDeathSignature OnDeath;

public:	
	UHealthComponent();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetCurrentHealth()
	{
		return CurrentHealth;
	}

	UFUNCTION()
	void SetCurrentHealth(float newHealth);

	UFUNCTION()
	bool isDead() const {
		return FMath::IsNearlyZero(CurrentHealth);
	}

	UFUNCTION(BlueprintCallable)
	void GetDamage(AActor* DamagedActor, float BaseDamage, const class UDamageType* DamageType, AController* EventInstigator, AActor* DamageCauser);

	UFUNCTION()
	void AddHealth(float HealthToAdd);


protected:
	virtual void BeginPlay() override;

public:	


		
};
