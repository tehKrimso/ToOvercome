// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableTriggerZone.h"

#include "Components/BoxComponent.h"


AInteractableTriggerZone::AInteractableTriggerZone()
{
	TriggerZone = CreateDefaultSubobject<UBoxComponent>(FName("TriggerZone"));
	TriggerZone->SetupAttachment(Root);
	
	TriggerZone->OnComponentBeginOverlap.AddDynamic(this, &AInteractableTriggerZone::OnOverlapBegin);
	TriggerZone->OnComponentEndOverlap.AddDynamic(this, &AInteractableTriggerZone::OnOverlapEnd);
	
}

void AInteractableTriggerZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	OnInteractionStart();
}

void AInteractableTriggerZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	OnInteractionEnd();
}

void AInteractableTriggerZone::OnInteractionStart()
{
	InteractionActorsCount++;
	
	Super::OnInteractionStart(); //IsActive = true
}

void AInteractableTriggerZone::OnInteractionEnd()
{
	InteractionActorsCount--;
	if (InteractionActorsCount <= 0)
	{
		Super::OnInteractionEnd(); //IsActive = false
	}
}
