// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableTriggerZone.h"
#include "ImpulseTriggerZone.generated.h"

/**
 * 
 */
UCLASS()
class TOOVERCOME_API AImpulseTriggerZone : public AInteractableTriggerZone
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ThrowImpulseForce = 1000.0f;
	
	virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
};
