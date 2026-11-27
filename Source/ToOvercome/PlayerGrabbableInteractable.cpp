// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerGrabbableInteractable.h"
#include "PlayerFocus.h"
#include "Components/BoxComponent.h"

APlayerGrabbableInteractable::APlayerGrabbableInteractable()
{
	Root = CreateDefaultSubobject<UBoxComponent>("Root");
	SetRootComponent(Root);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("Mesh"));
	Mesh->SetupAttachment(Root);
	
	
	PlayerFocusComp = CreateDefaultSubobject<UPlayerFocus>("PlayerFocus");
}

void APlayerGrabbableInteractable::ThrowWithImpulse(FVector Impulse)
{
	Root->AddImpulse(Impulse);
}

UBoxComponent* APlayerGrabbableInteractable::GetRoot()
{
	return Root;
}

void APlayerGrabbableInteractable::OnInteractionStart()
{
	
}

void APlayerGrabbableInteractable::OnInteractionEnd()
{
	
}

void APlayerGrabbableInteractable::RequestRelease()
{
	if (OnReleaseRequested.IsBound())
		OnReleaseRequested.Broadcast();
	
}
