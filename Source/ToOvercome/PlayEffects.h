// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActivationReceiver.h"

#include "NiagaraComponent.h"

#include "PlayEffects.generated.h"

/**
 * 
 */
UCLASS( ClassGroup=(ActivationReceiver), meta=(BlueprintSpawnableComponent) )
class TOOVERCOME_API UPlayEffects : public UActivationReceiver
{
	GENERATED_BODY()
public:
	UPlayEffects();
	
	//Sound Component
	//VFX Component 

protected:
	
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USoundBase* SoundEffect;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UNiagaraSystem* VisualEffect;
	
	void PlaySound();
	void PlayVfx();
	
	virtual void OnTriggerStateChange(AInteractableBase* ActivatedTrigger, bool IsActive) override;
	
};
