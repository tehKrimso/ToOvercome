// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractionProvider.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TOOVERCOME_API UInteractionProvider : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInteractionProvider();

private:
	void ReleaseHoldingObject();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	class AToOvercomePlayerController* OwnerController;

	class UPlayerFocus* CurrentFocusedObject;
	USceneComponent* HoldPoint;
	class UPhysicsHandleComponent* AttachmentPhysicsHandle;
	
	UPROPERTY(VisibleAnywhere)
	class APlayerGrabbableInteractable* HoldingInteractable; 
	
	void CheckPlayerFocus();
	
	void StartFocusingOnObject(UPlayerFocus* PlayerFocus);
	void EndFocusingOnObject();
	
	UFUNCTION()
	void OnHoldingObjectDestruction(AActor* destructedActor);

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetHoldPoint(USceneComponent* HoldPointComp, UPhysicsHandleComponent* HoldingComponent);
	
	UPROPERTY(EditAnywhere, Category ="Input")
	float FocusingDistance = 1000.0f;

	UPROPERTY(EditAnywhere, Category ="Input")
	float InteractionDistance = 200.0f;
	
	UPROPERTY(EditAnywhere)
	float ThrowImpulseForce = 1000.0f;
	
	bool TryToInteract();
	bool TryToAlternativeInteract();
};
