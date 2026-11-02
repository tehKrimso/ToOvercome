// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableBase.h"
#include "PlayerInputInteractable.generated.h"

/**
 * 
 */
UCLASS()
class TOOVERCOME_API APlayerInputInteractable : public AInteractableBase
{
	GENERATED_BODY()
	
public:
	APlayerInputInteractable();
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class UPlayerFocus* PlayerFocusComp;
	
public:
	UPROPERTY(EditAnywhere)
	bool IsGrabbable;
	
	void Grab(USceneComponent* AttachmentPoint);
	void Drop();
	void ThrowWithImpulse(FVector Impulse);
};
