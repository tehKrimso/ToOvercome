// Fill out your copyright notice in the Description page of Project Settings.


#include "MultiTriggerObserver_Mover.h"

UMultiTriggerObserver_Mover::UMultiTriggerObserver_Mover()
{
}

void UMultiTriggerObserver_Mover::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetOwner()->GetActorLocation();
	EndLocation = StartLocation + PositionOffset;
	CurrentTargetLocation = StartLocation;
	
	OnActivationStateChange.AddDynamic(this, &UMultiTriggerObserver_Mover::OnMultitriggerActivation);
}


void UMultiTriggerObserver_Mover::TickComponent(float DeltaTime, ELevelTick TickType,
                                                FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	Move(DeltaTime);
}

void UMultiTriggerObserver_Mover::OnMultitriggerActivation(UMultiTriggerObserver* MultiTrigger, bool bIsActiveState)
{
	if (CurrentTargetLocation == EndLocation)
	{
		CurrentTargetLocation = StartLocation;
	}
	else
	{
		CurrentTargetLocation = EndLocation;
	}
}

void UMultiTriggerObserver_Mover::Move(float DeltaTime)
{
	FVector ActorLocation = GetOwner()->GetActorLocation();
	if (!ActorLocation.Equals(CurrentTargetLocation))
	{
		FVector newLocation = FMath::VInterpConstantTo(ActorLocation, CurrentTargetLocation, DeltaTime, MoveSpeed);
		GetOwner()->SetActorLocation(newLocation);
	}
}

void UMultiTriggerObserver_Mover::OnTriggerStateChange(AInteractableBase* ActivatedTrigger, bool IsActive)
{
	Super::OnTriggerStateChange(ActivatedTrigger, IsActive);
}
