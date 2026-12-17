// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayEffects.h"

#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"

UPlayEffects::UPlayEffects()
{
}

void UPlayEffects::BeginPlay()
{
	Super::BeginPlay();
	
	if (!SoundEffect)
	{
		UE_LOG(LogTemp, Warning, TEXT("No sound effect setup for PlayEffect component on %s!"), *GetOwner()->GetActorNameOrLabel());
	}
	
	if (!VisualEffect)
	{
		UE_LOG(LogTemp, Warning, TEXT("No visual effect setup for PlayEffect component on %s!"), *GetOwner()->GetActorNameOrLabel());
	}
}

void UPlayEffects::OnTriggerStateChange(AInteractableBase* ActivatedTrigger, bool IsActive)
{
	Super::OnTriggerStateChange(ActivatedTrigger, IsActive);
	
	//SeparateEffects for start or end?
	PlaySound();
	PlayVfx();
	//Trail or activatableComponent?
}

void UPlayEffects::PlaySound()
{
	if (!SoundEffect)
		return;
	
	UGameplayStatics::PlaySoundAtLocation(GetWorld(), SoundEffect, GetOwner()->GetActorLocation());
}

void UPlayEffects::PlayVfx()
{
	if (!VisualEffect)
		return;
	
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), VisualEffect, GetOwner()->GetActorLocation());
}
