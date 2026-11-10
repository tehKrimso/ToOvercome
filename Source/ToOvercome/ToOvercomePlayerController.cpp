// Copyright Epic Games, Inc. All Rights Reserved.


#include "ToOvercomePlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "ToOvercomeCameraManager.h"
#include "Blueprint/UserWidget.h"
#include "ToOvercome.h"
#include "Widgets/Input/SVirtualJoystick.h"

AToOvercomePlayerController::AToOvercomePlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = AToOvercomeCameraManager::StaticClass();
}

void AToOvercomePlayerController::BeginPlay()
{
	Super::BeginPlay();

	
	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController() && ShouldUseTouchControls())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogToOvercome, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
	
	HUDWidget = CreateWidget<UToOvercome_UI>(this, HUDWidgetClass);
	if (HUDWidget)
	{
		UE_LOG(LogToOvercome, Warning, TEXT("Spawn HUD Widget."));
		HUDWidget->AddToPlayerScreen();
	} 
	else
	{
		UE_LOG(LogToOvercome, Warning, TEXT("Cant spawn HUD Widget."));
	}
}

void AToOvercomePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
	
}

bool AToOvercomePlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}
