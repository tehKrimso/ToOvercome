// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableTriggerZone.h"
#include "ActorsCollectorTriggerZone.generated.h"

/**
 * 
 */
UCLASS()
class TOOVERCOME_API AActorsCollectorTriggerZone : public AInteractableTriggerZone
{
	GENERATED_BODY()
	
public:
	AActorsCollectorTriggerZone();
	
protected:
	
	//virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult) override;
	
	//virtual void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interactable")
	FName AcceptableTag;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interactable")
	bool WithDestruction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interactable")
	int ActorsAmountToActivate;
	
public:
	virtual void OnInteractionStart() override;
	virtual void OnInteractionEnd() override;
};
