// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActivationReceiver.h"

#include "NiagaraComponent.h"

#include "PlayEffects.generated.h"

/**
 * 
 */
UCLASS()
class TOOVERCOME_API UPlayEffects : public UActivationReceiver
{
	GENERATED_BODY()
public:
	UPlayEffects();
	
	//Sound Component
	//VFX Component 
	// is OneTime?
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USoundBase* SoundEffect;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UNiagaraSystem* VfxComponent;

public:
	void PlaySound();
	void PlayVfx();
};
