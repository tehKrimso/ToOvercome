// Fill out your copyright notice in the Description page of Project Settings.


#include "MultiTriggerObserver.h"

#include "InteractableBase.h"

// Sets default values for this component's properties
UMultiTriggerObserver::UMultiTriggerObserver()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UMultiTriggerObserver::BeginPlay()
{
	Super::BeginPlay();

	if (Triggers.Num() <= 0)
	{
		UE_LOG(LogTemp, Error, TEXT("Triggers array is EMPTY at %s"), *GetOwner()->GetActorNameOrLabel());
		return;
	}
	
	for (AInteractableBase* Trigger : Triggers)
	{
		Trigger->OnActivationStateChange.AddDynamic(this, &UMultiTriggerObserver::OnTriggerStateChange);
		TriggersStateMap.Add(Trigger, false);
	}
	
	
}


void UMultiTriggerObserver::OnTriggerStateChange(AInteractableBase* ActivatedTrigger, bool IsActive)
{
	if (!Triggers.Contains(ActivatedTrigger))
		return;
	
	if (!TriggersStateMap.Contains(ActivatedTrigger))
		return;
	
	if (*TriggersStateMap.Find(ActivatedTrigger) == IsActive)
		return;
	
	
	
	UE_LOG(LogTemp, Display, TEXT("%s triggered from %s with value: %d"), *GetOwner()->GetActorNameOrLabel(), *ActivatedTrigger->GetActorNameOrLabel(), IsActive);
	*TriggersStateMap.Find(ActivatedTrigger) = IsActive;
	
	if (IsActive)
	{
		CurrentActivationCount++;
	}
	else
	{
		CurrentActivationCount--;
	}
	
	if (CurrentActivationCount >= TriggerCountToActivate)
	{
		if (!IsTriggered)
		{
			IsTriggered = true;
			if (OnActivationStateChange.IsBound())
			{
				OnActivationStateChange.Broadcast(this, IsTriggered);
			}
		}
			
		
		if (IsOneTimeActivation)
		{
			for (AInteractableBase* Trigger : Triggers)
			{
				Trigger->OnActivationStateChange.RemoveDynamic(this, &UMultiTriggerObserver::OnTriggerStateChange);
			}
			TriggersStateMap.Empty();
		}
		
		
	}
	else
	{
		if (IsTriggered)
		{
			IsTriggered = false;
			if (OnActivationStateChange.IsBound())
			{
				OnActivationStateChange.Broadcast(this, IsTriggered);
			}
		}
	}
	
	
	
	
}

// Called every frame
void UMultiTriggerObserver::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

