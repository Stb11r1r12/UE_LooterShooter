// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageActor.generated.h"

UCLASS()
class LOOTERSHOOTER_API ADamageActor : public AActor
{
	GENERATED_BODY()

protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseDamage = 10.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DamageRadius = 500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UDamageType>  DamageTypeClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bDoFullDamage = false;
	int32 Segments = 12;

public:	

	ADamageActor();

protected:

	virtual void BeginPlay() override;

public:	

	virtual void Tick(float DeltaTime) override;

};
