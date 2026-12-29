// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
//#include "Weapons/BaseWeapon.h"
//#include <Player/BaseCharacter.h>
#include "WeaponComponent.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(LogWeaponComponent, All, All);

class ABaseWeapon;
//class ABaseCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LOOTERSHOOTER_API UWeaponComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	ABaseWeapon* CurrentWeapon = nullptr;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	TArray<TSubclassOf<ABaseWeapon>> WeaponClasses;

	UPROPERTY(BlueprintReadOnly)
	//TArray<TSubclassOf<ABaseWeapon>> Weapons;
	TArray<ABaseWeapon*> Weapons;
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	AActor* Owner;

	UPROPERTY(EditDefaultsOnly)
	FName WeaponSocketName = "WeaponSocket";

	UPROPERTY(VisibleAnywhere)
	int32 CurrentWeaponIndex = 0;

public:	

	UWeaponComponent();

	UFUNCTION()
	void StartFire();

	UFUNCTION()
	void StopFire();

	UFUNCTION()
	void Reload();

	UFUNCTION()
	void NextWeapon();

	UFUNCTION()
	void EquipWeapon(int32 WeaponIndex);

protected:

	virtual void BeginPlay() override;

	UFUNCTION()
	void AttachWeaponToSocket(ABaseWeapon* lSpawnedWeapon, bool bEquipTo);

private:	

	UFUNCTION()
	void SpawnWeapon();


		
};
