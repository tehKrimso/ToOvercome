// Fill out your copyright notice in the Description page of Project Settings.


#include "DestructionTriggerZone.h"
#include "PlayerGrabbableInteractable.h"

void ADestructionTriggerZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag(AcceptableTag))
	{
		UE_LOG(LogTemp, Warning, TEXT("[OverlapTest] destruction overlap start on %s"), *GetActorNameOrLabel());
		OnInteractionStart();
		
		if (WithDestruction)
		{
			if (APlayerGrabbableInteractable* PlayerGrabbable = Cast<APlayerGrabbableInteractable>(OtherActor))
			{
				PlayerGrabbable->RequestRelease();
			}
			
			OtherActor->Destroy();
		}
	}
	
	//Super::OnOverlapBegin(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
}

void ADestructionTriggerZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor->ActorHasTag(AcceptableTag))
	{
		UE_LOG(LogTemp, Warning, TEXT("[OverlapTest] destruction overlap end on %s"), *GetActorNameOrLabel());
		if (WithDestruction && OtherActor->IsActorBeingDestroyed())
			return;
		
		OnInteractionEnd();
	}
	
	//Super::OnOverlapEnd(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex);
}

void ADestructionTriggerZone::OnInteractionStart()
{
	//Super::OnInteractionStart();
	InteractionActorsCount++;
	
	if (InteractionActorsCount >= ActorsToActivate)
	{
		IsActive = true;
	
		if (OnActivationStateChange.IsBound()) //Separate function?
		{
			OnActivationStateChange.Broadcast(this, IsActive);
		}
	}
}

void ADestructionTriggerZone::OnInteractionEnd()
{
	//Super::OnInteractionEnd();
	InteractionActorsCount--;
	
	if (InteractionActorsCount < ActorsToActivate)
	{
		IsActive = false;
	
		if (OnActivationStateChange.IsBound()) //Separate function?
		{
			OnActivationStateChange.Broadcast(this, IsActive);
		}
	}
}
