// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableTriggerZone.h"

#include "Components/BoxComponent.h"


AInteractableTriggerZone::AInteractableTriggerZone()
{
	TriggerZone = CreateDefaultSubobject<UBoxComponent>(FName("TriggerZone"));
	TriggerZone->SetupAttachment(Root);
	
}

void AInteractableTriggerZone::OnInteractionStart()
{
	Super::OnInteractionStart();
}

void AInteractableTriggerZone::OnInteractionEnd()
{
	Super::OnInteractionEnd();
}
