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
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool IsInteractionAllowed = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool IsSingleActivation;

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool IsGrabbable;
	
	void Grab(USceneComponent* AttachmentPoint);
	void Drop();
	void ThrowWithImpulse(FVector Impulse);
	
	virtual void OnInteractionStart() override;
	virtual void OnInteractionEnd() override;
};
