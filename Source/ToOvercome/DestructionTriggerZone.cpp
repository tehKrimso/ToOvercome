// Fill out your copyright notice in the Description page of Project Settings.


#include "DestructionTriggerZone.h"

void ADestructionTriggerZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag(AcceptableTag))
	{
		UE_LOG(LogTemp, Warning, TEXT("[OverlapTest] destruction overlap start on %s"), *GetActorNameOrLabel());
	}
	
	//Super::OnOverlapBegin(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
}

void ADestructionTriggerZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor->ActorHasTag(AcceptableTag))
	{
		UE_LOG(LogTemp, Warning, TEXT("[OverlapTest] destruction overlap end on %s"), *GetActorNameOrLabel());
	}
	
	//Super::OnOverlapEnd(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex);
}

void ADestructionTriggerZone::OnInteractionStart()
{
	//Super::OnInteractionStart();
}

void ADestructionTriggerZone::OnInteractionEnd()
{
	//Super::OnInteractionEnd();
}
