// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableBase.h"
#include "PlayerGrabbableInteractable.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReleaseRequested);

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
	UPROPERTY(BlueprintAssignable)
	FOnReleaseRequested OnReleaseRequested;
	
	void ThrowWithImpulse(FVector Impulse);
	
	UBoxComponent* GetRoot();
	
	virtual void OnInteractionStart() override;
	virtual void OnInteractionEnd() override;
	
	UFUNCTION(BlueprintCallable)
	void RequestRelease();
};
