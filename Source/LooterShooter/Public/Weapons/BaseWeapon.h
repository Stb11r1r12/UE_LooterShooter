// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LooterShooter.h"
#include "BaseWeapon.generated.h"

UCLASS()
class LOOTERSHOOTER_API ABaseWeapon : public AActor
{
	GENERATED_BODY()
public:

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon")
	USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	EWeaponType WeaponType;

public:	

	ABaseWeapon();

	UFUNCTION()
	void StartFire();

	UFUNCTION()
	void StopFire();

	UFUNCTION()
	void Reload();

	UFUNCTION()
	EWeaponType GetWeaponType() {
		return WeaponType;
	}

	UFUNCTION()
	void SetWeaponType(EWeaponType newWeaponType) {
		WeaponType = newWeaponType;
	}


protected:

	virtual void BeginPlay() override;

private:	


};
