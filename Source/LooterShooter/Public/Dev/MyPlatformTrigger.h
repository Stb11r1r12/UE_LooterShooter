// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/BoxComponent.h>
#include "MyPlatformTrigger.generated.h"


UCLASS()
class LOOTERSHOOTER_API AMyPlatformTrigger : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyPlatformTrigger();
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* BoxCollision;
	UFUNCTION(BlueprintImplementableEvent)
	void OnTriggerOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	//UFUNCTION(BlueprintImplementableEvent)
	//void OnTriggerOverlapEnd();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


};
