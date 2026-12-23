// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/PlayerCharacter.h"
#include "EnhancedInputComponent.h"

DEFINE_LOG_CATEGORY(PlayerCharacterLog);
APlayerCharacter::APlayerCharacter()
{
	//Super::ABaseCharacter();
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;


	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;


	//static ConstructorHelpers::FObjectFinder<UAnimMontage> MontageAsset(
	//	TEXT("Content/LooterShooter/Animation/ToSit_ToStand.uasset")
	//);

	//if (MontageAsset.Succeeded())
	//{
	//	MontageToPlay = MontageAsset.Object;
	//}
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Sitting
		EnhancedInputComponent->BindAction(SitAction, ETriggerEvent::Started, this, &APlayerCharacter::Sit);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);

		// Fire
		//EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &APlayerCharacter::OnStartFire);
		//EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &APlayerCharacter::OnCompleteFire);

		//Zoom
		EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Started, this, &APlayerCharacter::Zoom, true);
		EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Completed, this, &APlayerCharacter::Zoom, false);

		//Reload
		//EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Reload);


	}
	else
	{
		UE_LOG(LogBaseCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	//DoMove(MovementVector.X, MovementVector.Y);

	if (GetController() != nullptr)
	{
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void APlayerCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	//DoLook(LookAxisVector.X, LookAxisVector.Y);

	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void APlayerCharacter::OnDeath()
{
	Super::OnDeath();
	APlayerController* lPlayerController = Cast<APlayerController>(GetController());
	if (lPlayerController) {
		DisableInput(lPlayerController);
	}
}

void APlayerCharacter::Zoom(bool bIsZooming)
{
	if (bIsZooming) 
	{
		bUseControllerRotationYaw = true;
		FollowCamera->FieldOfView = 60.0f;
	}
	else
	{
		bUseControllerRotationYaw = false;
		FollowCamera->FieldOfView = 90.0f;
	}
}

void APlayerCharacter::Sit()
{
	USkeletalMeshComponent* InSkeletalMeshComponent = GetMesh();

	FVector lActualScale = InSkeletalMeshComponent->GetRelativeScale3D();
	//lActualScale.Set()
	UAnimInstance* AnimInstance = InSkeletalMeshComponent->GetAnimInstance();
	if (IsSitting)
	{
		float lDuration = MontageToPlay->GetPlayLength();
		AnimInstance->Montage_Play(MontageToPlay, -1.0f, EMontagePlayReturnType::MontageLength, lDuration);
		//InSkeletalMeshComponent->SetRelative
		//UE_LOG(LogBaseCharacter, Warning, TEXT("Montage duration: %f"), Duration);
	}
	else
	{
		AnimInstance->Montage_Play(MontageToPlay, 1.0f);
		
	}
}
