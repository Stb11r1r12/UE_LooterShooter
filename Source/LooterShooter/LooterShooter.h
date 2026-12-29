// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "LooterShooter.generated.h"
/** Main log category used across the project */
DECLARE_LOG_CATEGORY_EXTERN(LogLooterShooter, Log, All);

//                    Health Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedSignature, float, CurrentHealth, float, DeltaHealth);

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	None,
	Pistol,
	Rifle,
	GrenadeLauncher,
	Knife
	//CurrentWeapon
};

UINTERFACE(BlueprintType)
class LOOTERSHOOTER_API UInteractableInterface :public UInterface 
{
	GENERATED_BODY()
};

class LOOTERSHOOTER_API IInteractableInterface {
	GENERATED_BODY()
public:
	UFUNCTION()
	virtual void InteractWith() = 0;

	//UFUNCTION(BlueprintCallable)
	//virtual void InteractReaction() = 0;

};