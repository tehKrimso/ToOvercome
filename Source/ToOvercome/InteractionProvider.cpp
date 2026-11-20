// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractionProvider.h"

#include "Kismet/GameplayStatics.h"
#include "PlayerFocus.h"
#include "PlayerInputInteractable.h"
#include "PlayerGrabbableInteractable.h"
#include "ToOvercomePlayerController.h"
//#include "ToOvercome_UI.h"
#include "Math/UnitConversion.h"

// Sets default values for this component's properties
UInteractionProvider::UInteractionProvider()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UInteractionProvider::ReleaseHoldingObject()
{
	HoldingInteractable->Drop();
	HoldingInteractable->OnInteractionEnd();
	OwnerController->HUDWidget->SetHoldingObjectState(false);
}


// Called when the game starts
void UInteractionProvider::BeginPlay()
{
	Super::BeginPlay();
	
	OwnerController = Cast<AToOvercomePlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (!OwnerController)
	{
		UE_LOG(LogTemp, Error, TEXT("[InteractionProvider] No player controller found"));
	}
	
}


// Called every frame
void UInteractionProvider::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	CheckPlayerFocus();
}

void UInteractionProvider::CheckPlayerFocus()
{
	FVector PovLocation;
	FRotator PovRotation;
	OwnerController->GetPlayerViewPoint(PovLocation, PovRotation);
		
	FVector EndFocusLocation = PovLocation + PovRotation.Vector() * FocusingDistance;
		
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(GetOwner());
		
	FHitResult HitResult;

	if (GetWorld()->LineTraceSingleByChannel(HitResult, PovLocation, EndFocusLocation, ECC_GameTraceChannel3,CollisionParams))
	{
		if (UPlayerFocus* PlayerFocusComponent = HitResult.GetActor()->FindComponentByClass<UPlayerFocus>())
		{
			StartFocusingOnObject(PlayerFocusComponent);
		}
		
		if (FVector::Distance(GetOwner()->GetActorLocation(), HitResult.ImpactPoint) < InteractionDistance)
		{
			UE_LOG(LogTemp, Display, TEXT("[InteractionProvider] Interaction distance Checked"));
			
			if (HitResult.GetActor()->IsA(AInteractableBase::StaticClass()) ||
				HitResult.GetActor()->IsA(APlayerGrabbableInteractable::StaticClass()))
			{
				UE_LOG(LogTemp, Display, TEXT("[InteractionProvider] Allowed To Interact Actor"));
				OwnerController->HUDWidget->SetReadyToInteract(true);
			}
		}
		else
		{
			UE_LOG(LogTemp, Display, TEXT("[InteractionProvider] Allowed To Interact Actor FALSE!!!!!!!!!!!!!!"));
			OwnerController->HUDWidget->SetReadyToInteract(false);
		}
	}
	else
	{
		EndFocusingOnObject();
	}
}

void UInteractionProvider::StartFocusingOnObject(UPlayerFocus* PlayerFocus)
{
	if (CurrentFocusedObject != PlayerFocus)
	{
		EndFocusingOnObject();
					
		CurrentFocusedObject = PlayerFocus;
		CurrentFocusedObject->OnStartFocusing();
		OwnerController->HUDWidget->SetFocusedState(true);
	}
}

void UInteractionProvider::EndFocusingOnObject()
{
	if (CurrentFocusedObject)
	{
		CurrentFocusedObject->OnEndFocusing();
		OwnerController->HUDWidget->SetFocusedState(false);
		CurrentFocusedObject = nullptr;
	}
}

void UInteractionProvider::SetHoldPoint(USceneComponent* HoldPointComp)
{
	HoldPoint = HoldPointComp;
}

bool UInteractionProvider::TryToInteract()
{
	if (HoldingInteractable)
	{
		ReleaseHoldingObject();
		HoldingInteractable = nullptr;
		return true;
	}
	
	FVector PovLocation;
	FRotator PovRotation;
	OwnerController->GetPlayerViewPoint(PovLocation, PovRotation);
		
	FVector EndFocusLocation = PovLocation + PovRotation.Vector() * InteractionDistance;
		
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(GetOwner());
		
	FHitResult HitResult;

	if (GetWorld()->LineTraceSingleByChannel(HitResult, PovLocation, EndFocusLocation, ECC_GameTraceChannel2,CollisionParams))
	{
		if (APlayerInputInteractable* HitInteractable = Cast<APlayerInputInteractable>(HitResult.GetActor()))
		{
			HitInteractable->OnInteractionStart();
			
			return true;
		}
		
		if (APlayerGrabbableInteractable* HitInteractable = Cast<APlayerGrabbableInteractable>(HitResult.GetActor()))
		{
			if (!HoldingInteractable)
			{
				HoldingInteractable = HitInteractable;
				HoldingInteractable->Grab(HoldPoint);
				OwnerController->HUDWidget->SetHoldingObjectState(true);
				
				HitInteractable->OnInteractionStart();
				
				return true;
			}
		}
	}
	
	return false;
}

bool UInteractionProvider::TryToAlternativeInteract()
{
	if (HoldingInteractable)
	{
		
		ReleaseHoldingObject();
		HoldingInteractable->ThrowWithImpulse(HoldingInteractable->GetActorForwardVector() * ThrowImpulseForce);
		HoldingInteractable = nullptr;
		return true;
	}
	
	return false;
}

