// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/MyStairs.h"

// Sets default values
AMyStairs::AMyStairs()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	USceneComponent* StairsRoot = CreateDefaultSubobject<USceneComponent>(TEXT("StairsRoot"));
	SetRootComponent(StairsRoot);
	Steps = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Steps"));
	Steps->SetupAttachment(RootComponent);
	cilindr = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cilindr"));
	cilindr->SetupAttachment(RootComponent);
	//int32 ltotalSteps = NumberOfTurns * StepsPerTurn;
	//float ltotalStairsheight = ltotalSteps * HeightBetweenStep;
	//float lAngleStep = 360.0f / StepsPerTurn;
	//for (int32 i = 0; i < ltotalSteps;++i) {
	//	FString lName = FString::Printf(TEXT("Step %d"), i);
	//	UStaticMeshComponent* lstep = CreateDefaultSubobject<UStaticMeshComponent>(*lName);
	//	//lstep->CreationMethod = EComponentCreationMethod::UserConstructionScript;
	//	//lstep->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	//	lstep->SetupAttachment(RootComponent);
	//	float lAngle = FMath::DegreesToRadians(lAngleStep * i);

	//	float lX = FMath::Cos(lAngle) * Radius;
	//	float lY = FMath::Sin(lAngle) * Radius;
	//	float lZ = i * HeightBetweenStep;

	//	FVector lStepLocation;

	//	if (bIsClockwise)
	//	{
	//		lStepLocation = { lX, lY, lZ };
	//	}
	//	else
	//	{
	//		lStepLocation = { lY, lX, lZ };
	//	}

	//	lstep->AddRelativeLocation(lStepLocation);

	//	FRotator lStepRotation = { 0.0f, i * lAngleStep, 0.0f };
	//	lstep->AddRelativeRotation(lStepRotation);
	//	lstep->RegisterComponent();
	//	//lsteps.Append(lstep);
	//	lsteps.Add(lstep);
	//}
	//UStaticMeshComponent* lstep = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Step"));
	//lstep = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Step %d"));
	//lstep->SetStaticMesh(StepMesh);
	//lstep->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

//void AMyStairs::OnConstruction(const FTransform& Transform) 
//{
//	
//	Super::OnConstruction(Transform);
//	for (UStaticMeshComponent* Step : lsteps)
//	{
//		if (Step) Step->DestroyComponent();
//	}
//	lsteps.Empty();
//	int32 ltotalSteps = NumberOfTurns * StepsPerTurn;
//	UE_LOG(LogTemp, Warning, TEXT("Steps: %d"), ltotalSteps);
//	float ltotalStairsheight = ltotalSteps * HeightBetweenStep;
//	float lAngleStep = 360.0f / StepsPerTurn;
//	for (int32 i = 0; i < ltotalSteps;++i) {
//		FString lName = FString::Printf(TEXT("Step_%d"), i);
//		UStaticMeshComponent* lstep = NewObject<UStaticMeshComponent>(this, *lName);
//		lstep->CreationMethod = EComponentCreationMethod::UserConstructionScript;
//		lstep->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
//		 //lstep->SetupAttachment(RootComponent);
//		float lAngle = FMath::DegreesToRadians(lAngleStep * i);
//
//		float lX = FMath::Cos(lAngle) * Radius;
//		float lY = FMath::Sin(lAngle) * Radius;
//		float lZ = i * HeightBetweenStep;
//
//		FVector lStepLocation;
//
//		if (bIsClockwise)
//		{
//			lStepLocation = { lX, lY, lZ };
//		}
//		else
//		{
//			lStepLocation = { lY, lX, lZ };
//		}
//
//		lstep->AddRelativeLocation(lStepLocation);
//
//		FRotator lStepRotation = { 0.0f, i * lAngleStep, 0.0f };
//		lstep->AddRelativeRotation(lStepRotation);
//		lstep->RegisterComponent();
//		AddInstanceComponent(lstep);
//		//lsteps.Append(lstep);
//		lsteps.Add(lstep);
//	}
//}

void AMyStairs::OnConstruction(const FTransform& Transform)
{

	Super::OnConstruction(Transform);
	if (!Steps) return;

	Steps->ClearInstances();
	//cilindr->clear
	int32 ltotalSteps = NumberOfTurns * StepsPerTurn;
	//UE_LOG(LogTemp, Warning, TEXT("Steps: %d"), ltotalSteps);
	float ltotalStairsheight = ltotalSteps * StepHeight;
	float lAngleStep = 360.0f / StepsPerTurn;
	for (int32 i = 0; i < ltotalSteps;++i) {
		float lAngle = FMath::DegreesToRadians(lAngleStep * i);

		float lX = FMath::Cos(lAngle) * Radius;
		float lY = FMath::Sin(lAngle) * Radius;
		float lZ = i * StepHeight;

		FVector lStepLocation;

		if (bIsClockwise)
		{
			lStepLocation = { lX, lY, lZ };
		}
		else
		{
			lStepLocation = { lY, lX, lZ };
		}


		FRotator lStepRotation = { 0.0f, i * lAngleStep, 0.0f };
		FVector lStepScale = { StepWidth / 100.0f, StepLength / 100.0f, StepHeight / 100.0f };
		
		Steps->AddInstance(FTransform(lStepRotation, lStepLocation, lStepScale));
		//lsteps.Append(lstep);
	}
	FVector lCilindrLocation;
	//lX = Radius - StepWidth;
	//lY = Radius - StepLength;
	float lX = 0;
	float lY = 0;
	//float lZ = ltotalStairsheight / 2;
	float lZ = 0 - StepHeight/2;
	lCilindrLocation = { lX, lY, lZ };
	cilindr->SetRelativeLocation(lCilindrLocation);
	FVector lSCilindrScale;
	lX = (Radius - StepWidth / 2) / 50.0f;
	lY = (Radius - StepWidth / 2) / 50.0f;
	lZ = ltotalStairsheight / 100.0f;
	lSCilindrScale = { lX, lY, lZ };
	cilindr->SetRelativeScale3D(lSCilindrScale);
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

