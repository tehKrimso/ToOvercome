// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MultiTriggerObserver.h"
#include "MultiTriggerObserver_Mover.generated.h"

/**
 * 
 */
UCLASS( ClassGroup=(MultiTriggerObserver), meta=(BlueprintSpawnableComponent) )
class TOOVERCOME_API UMultiTriggerObserver_Mover : public UMultiTriggerObserver
{
	GENERATED_BODY()
public:	
	// Sets default values for this component's properties
	UMultiTriggerObserver_Mover();
	
	
	//Is One Way?/Reversable?
	//Rootation separate?
private:
	FVector StartLocation;
	FVector EndLocation;
	FVector CurrentTargetLocation;
	
	void Move(float DeltaTime);
	
protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	UFUNCTION()
	void OnMultitriggerActivation(UMultiTriggerObserver* MultiTrigger, bool bIsActiveState);
	virtual void OnTriggerStateChange(AInteractableBase* ActivatedTrigger,bool IsActive) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector PositionOffset;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MoveSpeed = 500.0f;
};
