// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayEffects.h"

#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"

UPlayEffects::UPlayEffects()
{
	//?
}

void UPlayEffects::BeginPlay()
{
	Super::BeginPlay();
	if (!SoundEffect)
	{
		UE_LOG(LogTemp, Error, TEXT("No sound effect setup for PlayEffect component on %s!"), *GetOwner()->GetActorNameOrLabel());
	}
	
	if (!VisualEffect)
	{
		UE_LOG(LogTemp, Error, TEXT("No visual effect setup for PlayEffect component on %s!"), *GetOwner()->GetActorNameOrLabel());
	}
}

void UPlayEffects::OnTriggerStateChange(bool IsActive)
{
	Super::OnTriggerStateChange(IsActive);
	
	//SeparateEffects for start or end?
	UE_LOG(LogTemp, Error, TEXT("STATE CHANGE PlayEffect component on %s!"), *GetOwner()->GetActorNameOrLabel());
	//PlaySound();
	//PlayVfx();
	//Trail or activatableComponent?
}

void UPlayEffects::PlaySound()
{
	UGameplayStatics::PlaySoundAtLocation(GetWorld(), SoundEffect, GetOwner()->GetActorLocation());
}

void UPlayEffects::PlayVfx()
{
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), VisualEffect, GetOwner()->GetActorLocation());
}
