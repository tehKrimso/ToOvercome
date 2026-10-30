// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableBase.h"
#include "InteractableTriggerZone.generated.h"

/**
 * 
 */
UCLASS()
class TOOVERCOME_API AInteractableTriggerZone : public AInteractableBase
{
	GENERATED_BODY()
	
public:
	AInteractableTriggerZone();
	
private:
	UPROPERTY(VisibleAnywhere, Category = "Interactable")
	int InteractionActorsCount;
	
protected:
	
	UPROPERTY(EditAnywhere)
	class UBoxComponent* TriggerZone;
	
public:
	virtual void OnInteractionStart() override;
	virtual void OnInteractionEnd() override;
	
	
};
