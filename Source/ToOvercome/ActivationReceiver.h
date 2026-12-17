// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ActivationReceiver.generated.h"


UCLASS( ClassGroup=(ActivationReceiver), meta=(BlueprintSpawnableComponent) )
class TOOVERCOME_API UActivationReceiver : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UActivationReceiver();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category="TriggerSettings")
	bool IsTriggered;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="TriggerSettings")
	bool IsOneTimeActivation;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="TriggerSettings")
	class AInteractableBase* Trigger;
	
	UFUNCTION()
	virtual void OnTriggerStateChange(AInteractableBase* ActivatedTrigger, bool IsActive);

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
