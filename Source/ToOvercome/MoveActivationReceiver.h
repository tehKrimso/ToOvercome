// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActivationReceiver.h"
#include "MoveActivationReceiver.generated.h"

/**
 * 
 */
UCLASS( ClassGroup=(ActivationReceiver), meta=(BlueprintSpawnableComponent) )
class TOOVERCOME_API UMoveActivationReceiver : public UActivationReceiver
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this component's properties
	UMoveActivationReceiver();
	
	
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
	

	virtual void OnTriggerStateChange(AInteractableBase* ActivatedTrigger,bool IsActive) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector PositionOffset;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MoveSpeed = 500.0f;
};
