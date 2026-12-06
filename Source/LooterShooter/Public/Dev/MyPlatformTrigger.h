// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/BoxComponent.h>
#include "MyPlatformTrigger.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTriggerActivated, bool, bIsActivated);

UCLASS()
class LOOTERSHOOTER_API AMyPlatformTrigger : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyPlatformTrigger();
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* BoxCollision;

	//UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	//UPROPERTY(Replicated) // счёт на тике
	//UPROPERTY(ReplicatedUsing = OnRep_IsActivated)
	bool bIsActivated = false;

	TArray<APawn*> OverlapPawns;

	UPROPERTY(BlueprintAssignable)
	FOnTriggerActivated OnTrigerActivated;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnTriggerOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnTriggerOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void SetIsActivated(bool bIsActivated_In);

	UFUNCTION()
	void OnRep_IsActivated(bool bIsActivated_prev);

	//RPC
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void Multicast_SetIsActivated(bool bIsActivated_In);

	UFUNCTION(Server, Reliable)
	void Server_SetIsActivated(bool bIsActivated_In);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


};
