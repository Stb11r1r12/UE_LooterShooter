// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Components/HealthComponent.h"
#include "Components/WeaponComponent.h"
#include "BaseCharacter.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogBaseCharacter, Log, All);

UCLASS()
class LOOTERSHOOTER_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UHealthComponent* HealthComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UWeaponComponent* WeaponComponent;

public:

	ABaseCharacter();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	const UHealthComponent* GetHealthComponent() {
		return HealthComponent;
	}
protected:

	virtual void BeginPlay() override;
	
	UFUNCTION()
	virtual void OnDeath();

	UFUNCTION()
	void HealthChanged(float CurrentHealth, float UpdatedHealth);
};
