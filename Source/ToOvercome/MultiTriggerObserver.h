// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MultiTriggerObserver.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMultiTriggerActivation, UMultiTriggerObserver*, MultiTrigger ,bool, IsActiveState);
UCLASS( ClassGroup=(MultiTriggerObserver), meta=(BlueprintSpawnableComponent) )
class TOOVERCOME_API UMultiTriggerObserver : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMultiTriggerObserver();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category="TriggerSettings")
	bool IsTriggered;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="TriggerSettings")
	bool IsOneTimeActivation;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="TriggerSettings")
	int TriggerCountToActivate;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="TriggerSettings")
	TArray<class AInteractableBase*> Triggers;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category="TriggerSettings")
	TMap<AInteractableBase*, bool> TriggersStateMap;
	
	UFUNCTION()
	virtual void OnTriggerStateChange(AInteractableBase* ActivatedTrigger, bool IsActive);
	
private:
	int CurrentActivationCount;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintAssignable)
	FOnMultiTriggerActivation OnActivationStateChange;
};
