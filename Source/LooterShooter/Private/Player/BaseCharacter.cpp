// Fill out your copyright notice in the Description page of Project Settings.



#include "Player/BaseCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
DEFINE_LOG_CATEGORY(LogBaseCharacter)
ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;


	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}




//void ALooterShooterCharacter::DoMove(float Right, float Forward)
//{
//	if (GetController() != nullptr)
//	{
//		// find out which way is forward
//		const FRotator Rotation = GetController()->GetControlRotation();
//		const FRotator YawRotation(0, Rotation.Yaw, 0);
//
//		// get forward vector
//		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
//
//		// get right vector 
//		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
//
//		// add movement 
//		AddMovementInput(ForwardDirection, Forward);
//		AddMovementInput(RightDirection, Right);
//	}
//}

//void ALooterShooterCharacter::DoLook(float Yaw, float Pitch)
//{
//	if (GetController() != nullptr)
//	{
//		// add yaw and pitch input to controller
//		AddControllerYawInput(Yaw);
//		AddControllerPitchInput(Pitch);
//	}
//}