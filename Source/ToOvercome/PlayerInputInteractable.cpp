// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerInputInteractable.h"
#include "PlayerFocus.h"

APlayerInputInteractable::APlayerInputInteractable()
{
	PlayerFocusComp = CreateDefaultSubobject<UPlayerFocus>("PlayerFocus");
}

void APlayerInputInteractable::OnInteractionStart()
{
	if (!IsInteractionAllowed)
		return;
	
	IsActive = !IsActive;
	
	if (OnActivationStateChange.IsBound())
	{
		OnActivationStateChange.Broadcast(IsActive);
	}
	
	if (IsSingleActivation)
	{
		IsInteractionAllowed = false;
		PlayerFocusComp->SetActive(false);
	}
}

void APlayerInputInteractable::OnInteractionEnd()
{
	Super::OnInteractionEnd();
}
