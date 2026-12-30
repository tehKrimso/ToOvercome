// Fill out your copyright notice in the Description page of Project Settings.


#include "ImpulseTriggerZone.h"
#include "PlayerGrabbableInteractable.h"

void AImpulseTriggerZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnOverlapBegin(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	
	UE_LOG(LogTemp, Warning, TEXT("AImpulseTriggerZone::OnOverlapBegin"));
	
	if (APlayerGrabbableInteractable* playerInteractable = Cast<APlayerGrabbableInteractable>(OtherActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("AImpulseTriggerZone::Oberlaped grabbable"));
		playerInteractable->ThrowWithImpulse(Mesh->GetUpVector() * ThrowImpulseForce);
	}
}
