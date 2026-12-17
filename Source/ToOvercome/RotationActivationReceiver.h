// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActivationReceiver.h"
#include "RotationActivationReceiver.generated.h"

/**
 * 
 */
UCLASS( ClassGroup=(ActivationReceiver), meta=(BlueprintSpawnableComponent) )
class TOOVERCOME_API URotationActivationReceiver : public UActivationReceiver
{
	GENERATED_BODY()
	
private:
	FRotator StartRotation;
	FRotator EndRotation;
	FRotator CurrentTargetRotation;
	
	void Rotate(float DeltaTime);
	
protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	

	virtual void OnTriggerStateChange(AInteractableBase* ActivatedTrigger, bool IsActive) override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FRotator RotationOffset;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float RotationSpeed = 500.0f;
};
