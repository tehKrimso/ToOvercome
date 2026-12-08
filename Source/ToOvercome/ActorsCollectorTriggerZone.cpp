// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorsCollectorTriggerZone.h"
#include "Components/BoxComponent.h"
#include "PlayerGrabbableInteractable.h"

AActorsCollectorTriggerZone::AActorsCollectorTriggerZone()
{
	BoxComp->OnComponentBeginOverlap.AddDynamic(this, &AActorsCollectorTriggerZone::OnOverlapBegin);
	BoxComp->OnComponentEndOverlap.AddDynamic(this, &AActorsCollectorTriggerZone::OnOverlapEnd);
}

void AActorsCollectorTriggerZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag(AcceptableTag))
	{
		InteractionActorsCount++;
		
		if (WithDestruction)
		{
			if (APlayerGrabbableInteractable* grabbable = Cast<APlayerGrabbableInteractable>(OtherActor))
			{
				grabbable->RequestRelease();
			}
			
			OtherActor->Destroy();
		}
		
		//This Logic move to parent
		if (InteractionActorsCount >= ActorsAmountToActivate)
		{
			OnInteractionStart();
		}
	}
}

void AActorsCollectorTriggerZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	
	if (OtherActor->ActorHasTag(AcceptableTag))
	{
		UE_LOG(LogTemp, Warning, TEXT("[AActorsCollectorTriggerZone] OnOverlapEnd"));
		
		if (WithDestruction)
			return;
		//in Super decrement and check if interaction actors is 0 logic
		OnInteractionEnd();
	}
}

void AActorsCollectorTriggerZone::OnInteractionStart()
{
	IsActive = true;
	
	if (OnActivationStateChange.IsBound()) //Separate function?
	{
		OnActivationStateChange.Broadcast(IsActive);
	}
}

void AActorsCollectorTriggerZone::OnInteractionEnd()
{
	Super::OnInteractionEnd();
}
