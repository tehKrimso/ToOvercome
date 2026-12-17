// Fill out your copyright notice in the Description page of Project Settings.


#include "MoveActivationReceiver.h"

UMoveActivationReceiver::UMoveActivationReceiver()
{
}

void UMoveActivationReceiver::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetOwner()->GetActorLocation();
	EndLocation = StartLocation + PositionOffset;
	CurrentTargetLocation = StartLocation;
}

void UMoveActivationReceiver::TickComponent(float DeltaTime, ELevelTick TickType,
                                            FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	Move(DeltaTime);
}

void UMoveActivationReceiver::Move(float DeltaTime)
{
	FVector ActorLocation = GetOwner()->GetActorLocation();
	if (!ActorLocation.Equals(CurrentTargetLocation))
	{
		FVector newLocation = FMath::VInterpConstantTo(ActorLocation, CurrentTargetLocation, DeltaTime, MoveSpeed);
		GetOwner()->SetActorLocation(newLocation);
	}
}

void UMoveActivationReceiver::OnTriggerStateChange(AInteractableBase* ActivatedTrigger,bool IsActive)
{
	Super::OnTriggerStateChange(ActivatedTrigger, IsActive);
	//if (IsTriggered)
	if (CurrentTargetLocation == EndLocation)
	{
		CurrentTargetLocation = StartLocation;
	}
	else
	{
		CurrentTargetLocation = EndLocation;
	}
}
