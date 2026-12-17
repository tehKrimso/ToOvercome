// Fill out your copyright notice in the Description page of Project Settings.


#include "RotationActivationReceiver.h"

void URotationActivationReceiver::BeginPlay()
{
	Super::BeginPlay();
	StartRotation = GetOwner()->GetActorRotation();
	EndRotation = StartRotation + RotationOffset;
	CurrentTargetRotation = StartRotation;
}

void URotationActivationReceiver::TickComponent(float DeltaTime, ELevelTick TickType,
                                                FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	Rotate(DeltaTime);
}

void URotationActivationReceiver::Rotate(float DeltaTime)
{
	FRotator CurrentActorRotation = GetOwner()->GetActorRotation();
	if (!CurrentActorRotation.Equals(CurrentTargetRotation))
	{
		FRotator interpolatedRotation = FMath::RInterpTo(
			CurrentActorRotation,
			CurrentTargetRotation,
			DeltaTime,
			RotationSpeed
		);
		
		GetOwner()->SetActorRotation(interpolatedRotation);
	}
}

void URotationActivationReceiver::OnTriggerStateChange(AInteractableBase* ActivatedTrigger, bool IsActive)
{
	Super::OnTriggerStateChange(ActivatedTrigger,IsActive);
	if (CurrentTargetRotation.Equals(EndRotation))
	{
		CurrentTargetRotation = StartRotation;
	}
	else
	{
		CurrentTargetRotation = EndRotation;
	}
}
