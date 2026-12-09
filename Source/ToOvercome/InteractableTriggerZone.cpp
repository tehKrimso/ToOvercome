// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableTriggerZone.h"

#include "Components/BoxComponent.h"


AInteractableTriggerZone::AInteractableTriggerZone()
{
	BoxComp->OnComponentBeginOverlap.AddDynamic(this, &AInteractableTriggerZone::OnOverlapBegin);
	BoxComp->OnComponentEndOverlap.AddDynamic(this, &AInteractableTriggerZone::OnOverlapEnd);
}

void AInteractableTriggerZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("[AInteractableTriggerZone] overlap begin on %s"), *GetActorNameOrLabel());
	OnInteractionStart();
}

void AInteractableTriggerZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	UE_LOG(LogTemp, Warning, TEXT("[AInteractableTriggerZone] overlap end on %s"), *GetActorNameOrLabel());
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
