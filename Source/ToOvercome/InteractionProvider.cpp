// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractionProvider.h"

#include "Kismet/GameplayStatics.h"
#include "PlayerFocus.h"

// Sets default values for this component's properties
UInteractionProvider::UInteractionProvider()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UInteractionProvider::BeginPlay()
{
	Super::BeginPlay();
	
	OwnerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!OwnerController)
	{
		UE_LOG(LogTemp, Error, TEXT("[InteractionProcider] No player controller found"));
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
		
	bool IsHit = GetWorld()->LineTraceSingleByChannel(HitResult, PovLocation, EndFocusLocation, ECC_GameTraceChannel3,CollisionParams);
		
	if (IsHit)
	{
		if (UPlayerFocus* PlayerFocusComponent = HitResult.GetActor()->FindComponentByClass<UPlayerFocus>())
		{
				
			if (CurrentFocusedObject != PlayerFocusComponent)
			{
				if (CurrentFocusedObject)
				{
					CurrentFocusedObject->OnEndFocusing();
				}
					
				CurrentFocusedObject = PlayerFocusComponent;
				CurrentFocusedObject->OnStartFocusing();
			}
		}
	}
	else
	{
		if (CurrentFocusedObject)
		{
			CurrentFocusedObject->OnEndFocusing();
			CurrentFocusedObject = nullptr;
		}
	}
}

void UInteractionProvider::SetHoldPoint(USceneComponent* HoldPointComp)
{
	HoldPoint = HoldPointComp;
}

bool UInteractionProvider::TryToInteract()
{
	//for object grab
	//check if hands empty
	//Interactable TraceChannel = ECC_GameTraceChannel3
	
	
	if (!CurrentFocusedObject)
	{
		return false;
	}
	
	return true;
}

