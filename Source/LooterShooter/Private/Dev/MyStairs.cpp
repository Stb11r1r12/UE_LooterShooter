// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/MyStairs.h"

// Sets default values
AMyStairs::AMyStairs()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	int32 ltotalSteps = NumberOfTurns * StepsPerTurn;
	float ltotalStairsheight = ltotalSteps * HeightBetweenStep;
	USceneComponent* StairsRoot = CreateDefaultSubobject<USceneComponent>(TEXT("StairsRoot"));
	SetRootComponent(StairsRoot);
	for (int32 i = 0; i < ltotalSteps;++i) {
		FString lName = FString::Printf(TEXT("Step %d"), i);
		UStaticMeshComponent* lstep = CreateDefaultSubobject<UStaticMeshComponent>(*lName);
		//lstep->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
		lstep->SetupAttachment(RootComponent);
		//lsteps.Append(lstep);
		lsteps.Add(lstep);
	}
	//UStaticMeshComponent* lstep = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Step"));
	//lstep = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Step %d"));
	//lstep->SetStaticMesh(StepMesh);
	//lstep->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

// Called when the game starts or when spawned
void AMyStairs::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyStairs::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

