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
	
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
public:
	virtual void OnInteractionStart() override;
	virtual void OnInteractionEnd() override;
	
	
};
