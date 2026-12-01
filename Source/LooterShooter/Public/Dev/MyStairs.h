// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <vector>
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "MyStairs.generated.h"

UCLASS()
class LOOTERSHOOTER_API AMyStairs : public AActor
{
	GENERATED_BODY()
	
private:

protected:
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	float StepHeight = 100.0f; //высота

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	float StepLength = 100.0f; //длина

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	float StepWidth = 100.0f; // ширина

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	float Radius = 500.0f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	int32 NumberOfTurns = 3;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	int32 StepsPerTurn = 5;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stairs")
	UInstancedStaticMeshComponent* Steps;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	bool bIsClockwise = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cilindr")
	UStaticMeshComponent* cilindr;

	virtual void BeginPlay() override;


public:	
	AMyStairs();
	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;

};
