// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/BaseController.h"
#include "EnhancedInputSubsystems.h"

void ABaseController::BeginPlay()
{
	Super::BeginPlay();
}

void ABaseController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (!IsLocalPlayerController())
		return;
	// Add Input Mapping Contexts
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
		{
				Subsystem->AddMappingContext(CurrentContext, 0);
		}
	}
}
