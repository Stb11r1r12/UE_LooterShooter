// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Dev/MyPlatformTrigger.h"
#include "GameFramework/Actor.h"
#include "MyBasePlatform.generated.h"

UCLASS()
class LOOTERSHOOTER_API AMyBasePlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Platform;

	AMyPlatformTrigger* PlatoformTriger;
	AMyBasePlatform();

	void OnPlatformTriggerActivated(bool bIsActivated_In);
protected:

	virtual void BeginPlay() override;

public:	

};
