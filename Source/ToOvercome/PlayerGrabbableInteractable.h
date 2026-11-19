// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableBase.h"
#include "PlayerGrabbableInteractable.generated.h"

/**
 * 
 */
UCLASS()
class TOOVERCOME_API APlayerGrabbableInteractable : public AActor, public IInteractable
{
	GENERATED_BODY()
public:
	APlayerGrabbableInteractable();
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class UPlayerFocus* PlayerFocusComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	class UBoxComponent* Root;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* Mesh;

public:
	void Grab(USceneComponent* AttachmentPoint);
	void Drop();
	void ThrowWithImpulse(FVector Impulse);
	
	virtual void OnInteractionStart() override;
	virtual void OnInteractionEnd() override;
};
