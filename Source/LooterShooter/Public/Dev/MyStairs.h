// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <vector>
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyStairs.generated.h"

UCLASS()
class LOOTERSHOOTER_API AMyStairs : public AActor
{
	GENERATED_BODY()
	
private:

protected:
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	float HeightBetweenStep = 100.0f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	float Radius = 500.0f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	int32 NumberOfTurns = 3;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	int32 StepsPerTurn = 5;
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	//UStaticMeshComponent* lstep;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	//std::vector<UStaticMeshComponent> lsteps;
	TArray<UStaticMeshComponent*> lsteps;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	UStaticMesh* StepMesh;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stairs")
	bool bIsClockwise = true;




	virtual void BeginPlay() override;


public:	
	AMyStairs();
	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;

};
