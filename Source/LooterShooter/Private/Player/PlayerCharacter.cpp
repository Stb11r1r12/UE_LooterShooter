// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/PlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/KismetSystemLibrary.h"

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

		// Lying
		EnhancedInputComponent->BindAction(LieAction, ETriggerEvent::Started, this, &APlayerCharacter::Lie);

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

// Sit scale 0.6
void APlayerCharacter::Sit()
{
	if (IsLying)
		return;
	float lSitScale = 0.6f;
	FVector lVectorScale = { 1.0f, 1.0f, lSitScale };
	USkeletalMeshComponent* InSkeletalMeshComponent = GetMesh();

	FVector lActualScale = InSkeletalMeshComponent->GetRelativeScale3D();
	UAnimInstance* AnimInstance = InSkeletalMeshComponent->GetAnimInstance();

	UCapsuleComponent* Capsule = GetCapsuleComponent();
	float OldHalfHeight = Capsule->GetUnscaledCapsuleHalfHeight();
	float NewHalfHeight;
	FVector lNewScale;
	if (IsSitting)
	{
		float lDuration = MontageToPlay->GetPlayLength();
		AnimInstance->Montage_Play(MontageToPlay, -1.0f, EMontagePlayReturnType::MontageLength, lDuration);

		lNewScale = lActualScale / lVectorScale;

		NewHalfHeight = OldHalfHeight / lSitScale;
	}
	else
	{
		AnimInstance->Montage_Play(MontageToPlay, 1.0f);

		lNewScale = lActualScale * lVectorScale;
		

		NewHalfHeight = OldHalfHeight * lSitScale;
	}
	//const UObject* WorldContextObject, ETraceTypeQuery TraceChannel, bool bTraceComplex, const TArray<AActor*>& ActorsToIgnore, EDrawDebugTrace::Type DrawDebugType, FHitResult& OutHit, bool bIgnoreSelf, FLinearColor TraceColor = FLinearColor::Red, FLinearColor TraceHitColor = FLinearColor::Green, float DrawTime = 5.0f);
	//InSkeletalMeshComponent->GetRelativeLocation() * 
	float Delta = OldHalfHeight - NewHalfHeight;
	FVector DeltaVector = { 0.0f, 0.0f, FMath::Abs( 2* NewHalfHeight) };
	FHitResult OutHit;
	if (!UKismetSystemLibrary::LineTraceSingle(GetWorld(), InSkeletalMeshComponent->GetComponentLocation(),
		InSkeletalMeshComponent->GetComponentLocation() + DeltaVector,
		ETraceTypeQuery::TraceTypeQuery1, false, TArray<AActor*>(),	EDrawDebugTrace::ForDuration, OutHit, true)) 
	{
		UE_LOG(LogBaseCharacter, Warning, TEXT("--------------------------"));

		UE_LOG(LogBaseCharacter, Warning, TEXT("Mesh Z: %f"),
			InSkeletalMeshComponent->GetRelativeLocation().Z);

		UE_LOG(LogBaseCharacter, Warning, TEXT("Mesh Scale Z: %f"),
			InSkeletalMeshComponent->GetRelativeScale3D().Z);

		UE_LOG(LogBaseCharacter, Warning, TEXT("Capsule HalfHeight: %f"),
			Capsule->GetUnscaledCapsuleHalfHeight());

		UE_LOG(LogBaseCharacter, Warning, TEXT("New HalfHeight: %f"),
			NewHalfHeight);
		
		InSkeletalMeshComponent->SetRelativeScale3D(lNewScale);
		Capsule->SetCapsuleHalfHeight(NewHalfHeight);
	//	Capsule->AddRelativeLocation({ 0.0f, 0.0f,-Delta });
		InSkeletalMeshComponent->AddRelativeLocation({ 0.0f, 0.0f,Delta });
		IsSitting = !IsSitting;
	}
}

void APlayerCharacter::Lie()
{
	if (!IsSitting)
		return;
	float lLieScaleZ = 0.5f;
	float lLieScaleX = 2.5f;
	FVector lVectorScale = {1.0f , lLieScaleX, lLieScaleZ };
	//FVector lVectorScale = {1.0f , 1.0f, lLieScaleZ };
	USkeletalMeshComponent* InSkeletalMeshComponent = GetMesh();

	FVector lActualScale = InSkeletalMeshComponent->GetRelativeScale3D();
	UAnimInstance* AnimInstance = InSkeletalMeshComponent->GetAnimInstance();

	UCapsuleComponent* Capsule = GetCapsuleComponent();
	float OldHalfHeight = Capsule->GetUnscaledCapsuleHalfHeight();
	float NewHalfHeight;
	float OldRadius = Capsule->GetUnscaledCapsuleRadius();
	float NewRadius;

	FVector lNewScale;
	if (IsLying)
	{
		float lDuration = MontageToPlay->GetPlayLength();
		AnimInstance->Montage_Play(MontageToPlay, -1.0f, EMontagePlayReturnType::MontageLength, lDuration);

		lNewScale = lActualScale / lVectorScale;

		NewHalfHeight = OldHalfHeight / lLieScaleZ;

		NewRadius = OldRadius / lLieScaleZ;


	}
	else
	{
		AnimInstance->Montage_Play(MontageToPlay, 1.0f);

		lNewScale = lActualScale * lVectorScale;

		NewHalfHeight = OldHalfHeight * lLieScaleZ;

		NewRadius = OldRadius * lLieScaleZ;
	}
	float Delta = (OldHalfHeight - NewHalfHeight);
	FVector DeltaVector = { 0.0f, 0.0f, FMath::Abs(2 * NewHalfHeight) };
	FHitResult OutHit;
	if (!UKismetSystemLibrary::LineTraceSingle(GetWorld(), InSkeletalMeshComponent->GetComponentLocation(),
		InSkeletalMeshComponent->GetComponentLocation() + DeltaVector,
		ETraceTypeQuery::TraceTypeQuery1, false, TArray<AActor*>(), EDrawDebugTrace::ForDuration, OutHit, true))
	{
		UE_LOG(LogBaseCharacter, Warning, TEXT("--------------------------"));

		UE_LOG(LogBaseCharacter, Warning, TEXT("Mesh Z: %f"),
			InSkeletalMeshComponent->GetRelativeLocation().Z);

		UE_LOG(LogBaseCharacter, Warning, TEXT("Mesh Scale Z: %f"),
			InSkeletalMeshComponent->GetRelativeScale3D().Z);

		UE_LOG(LogBaseCharacter, Warning, TEXT("Capsule HalfHeight: %f"),
			Capsule->GetUnscaledCapsuleHalfHeight());
		UE_LOG(LogBaseCharacter, Warning, TEXT("New HalfHeight: %f"),
			NewHalfHeight);

		Capsule->SetCapsuleRadius(NewRadius);
		InSkeletalMeshComponent->SetRelativeScale3D(lNewScale);
		Capsule->SetCapsuleHalfHeight(NewHalfHeight);
		//Capsule->AddRelativeLocation({ 0.0f, 0.0f,-Delta });
		InSkeletalMeshComponent->AddRelativeLocation({ 0.0f, 0.0f,Delta });
		IsLying = !IsLying;
	}
}
