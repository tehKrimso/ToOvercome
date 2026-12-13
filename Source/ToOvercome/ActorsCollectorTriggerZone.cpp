// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorsCollectorTriggerZone.h"
#include "Components/BoxComponent.h"
#include "PlayerGrabbableInteractable.h"

AActorsCollectorTriggerZone::AActorsCollectorTriggerZone()
{
}

// void AActorsCollectorTriggerZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
// 	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
// {
// 	UE_LOG(LogTemp, Warning,
// 	TEXT("%s | This: %p | Frame: %llu | OtherActor: %p | OtherComp: %p"),
// 	TEXT("BEGIN"), // В OnOverlapEnd замени на END
// 	this,
// 	GFrameCounter,
// 	OtherActor,
// 	OtherComp);
// 	
// 	UE_LOG(LogTemp, Warning,
// 	TEXT("SimPhysics: %d | Collision: %d | GenerateOverlap: %d"),
// 	OtherComp->IsSimulatingPhysics(),
// 	(int32)OtherComp->GetCollisionEnabled(),
// 	OtherComp->GetGenerateOverlapEvents());
// 	
// 	UE_LOG(LogTemp, Warning,
// 	TEXT("Velocity: %s | Location: %s"),
// 	*OtherComp->GetPhysicsLinearVelocity().ToString(),
// 	*OtherComp->GetComponentLocation().ToString());
// 	if (OtherActor->ActorHasTag(AcceptableTag))
// 	{
// 		
// 		InteractionActorsCount++;
// 		
// 		if (WithDestruction)
// 		{
// 			if (APlayerGrabbableInteractable* grabbable = Cast<APlayerGrabbableInteractable>(OtherActor))
// 			{
// 				grabbable->RequestRelease();
// 			}
// 			
// 			OtherActor->Destroy();
// 			// OtherActor->SetActorHiddenInGame(true);
// 			// OtherActor->SetActorEnableCollision(false);
// 		}
// 		
// 		//This Logic move to parent
// 		if (InteractionActorsCount >= ActorsAmountToActivate)
// 		{
// 			OnInteractionStart();
// 		}
// 	}
// }
//
// void AActorsCollectorTriggerZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
// 	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
// {
// 	UE_LOG(LogTemp, Warning,
// 	TEXT("%s | This: %p | Frame: %llu | OtherActor: %p | OtherComp: %p"),
// 	TEXT("END"), // В OnOverlapEnd замени на END
// 	this,
// 	GFrameCounter,
// 	OtherActor,
// 	OtherComp);
// 	
// 	UE_LOG(LogTemp, Warning,
// 	TEXT("SimPhysics: %d | Collision: %d | GenerateOverlap: %d"),
// 	OtherComp->IsSimulatingPhysics(),
// 	(int32)OtherComp->GetCollisionEnabled(),
// 	OtherComp->GetGenerateOverlapEvents());
// 	if (OtherActor->ActorHasTag(AcceptableTag))
// 	{
// 		if (WithDestruction)
// 			return;
// 		//in Super decrement and check if interaction actors is 0 logic
// 		OnInteractionEnd();
// 	}
// }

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
