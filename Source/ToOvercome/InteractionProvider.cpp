// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractionProvider.h"

#include "Kismet/GameplayStatics.h"
#include "InteractableBase.h"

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
	
}


// Called every frame
void UInteractionProvider::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (OwnerController)
	{
		FVector PovLocation;
		FRotator PovRotation;
		OwnerController->GetPlayerViewPoint(PovLocation, PovRotation);
		
		FVector EndFocusLocation = PovLocation + PovRotation.Vector() * FocusingDistance;
		
		FCollisionQueryParams CollisionParams;
		CollisionParams.AddIgnoredActor(GetOwner());
		
		FHitResult HitResult;
		
		bool IsHit = GetWorld()->LineTraceSingleByChannel(HitResult, PovLocation, EndFocusLocation, ECC_GameTraceChannel2,CollisionParams);
		
		if (IsHit)
		{
			AInteractableBase* HitInteractable = Cast<AInteractableBase>(HitResult.GetActor());
			
			if (HitInteractable)
			{
				
				if (CurrentFocusedInteractable != HitInteractable)
				{
					if (CurrentFocusedInteractable)
					{
						CurrentFocusedInteractable->OnEndFocusing();
					}
					
					CurrentFocusedInteractable = HitInteractable;
					CurrentFocusedInteractable->OnStartFocusing();
				}
			}
		}
		else
		{
			if (CurrentFocusedInteractable)
			{
				CurrentFocusedInteractable->OnEndFocusing();
				CurrentFocusedInteractable = nullptr;
			}
		}
	}
}

void UInteractionProvider::SetHoldPoint(USceneComponent* HoldPointComp)
{
	HoldPoint = HoldPointComp;
}

bool UInteractionProvider::TryToInteract()
{
	if (!CurrentFocusedInteractable)
	{
		return false;
	}
		
	
	float Distance = FVector::Distance(GetOwner()->GetActorLocation(), CurrentFocusedInteractable->GetActorLocation());
	
	if (Distance >= InteractionDistance)
	{
		return false;
	}
	
	CurrentFocusedInteractable->OnInteractionStart();
	//CurrentFocusedInteractable->OnEndFocusing();
	
	//Temp
	//CurrentFocusedInteractable->AttachToComponent(HoldPoint, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	
	return true;
}

