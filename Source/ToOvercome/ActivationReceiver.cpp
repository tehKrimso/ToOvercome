// Fill out your copyright notice in the Description page of Project Settings.


#include "ActivationReceiver.h"

#include "InteractableBase.h"

// Sets default values for this component's properties
UActivationReceiver::UActivationReceiver()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UActivationReceiver::BeginPlay()
{
	Super::BeginPlay();

	if (!Trigger)
	{
		UE_LOG(LogTemp, Error, TEXT("Trigger is NULL at %s"), *GetOwner()->GetActorNameOrLabel());
		return;
	}
	
	Trigger->OnActivationStateChange.AddDynamic(this, &UActivationReceiver::OnTriggerStateChange);
}


void UActivationReceiver::OnTriggerStateChange(AInteractableBase* ActivatedTrigger, bool IsActive)
{
	if (Trigger != ActivatedTrigger)
		return;
	
	if (IsTriggered == IsActive)
		return;
	
	UE_LOG(LogTemp, Display, TEXT("%s triggered from %s with value: %d"), *GetOwner()->GetActorNameOrLabel(), *Trigger->GetActorNameOrLabel(), IsActive);
	IsTriggered = IsActive;
	if (IsOneTimeActivation)
	{
		Trigger->OnActivationStateChange.RemoveDynamic(this, &UActivationReceiver::OnTriggerStateChange);
	}
}

// Called every frame
void UActivationReceiver::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

