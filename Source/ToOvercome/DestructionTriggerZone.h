// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableTriggerZone.h"
#include "DestructionTriggerZone.generated.h"

/**
 * 
 */
UCLASS()
class TOOVERCOME_API ADestructionTriggerZone : public AInteractableTriggerZone
{
	GENERATED_BODY()
protected:
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName AcceptableTag;
	
	virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult) override;
	
	virtual void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int ActorsToActivate;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool WithDestruction;
	
public:
	virtual void OnInteractionStart() override;
	virtual void OnInteractionEnd() override;
};
