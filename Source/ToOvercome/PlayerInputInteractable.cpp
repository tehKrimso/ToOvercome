// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerInputInteractable.h"
#include "PlayerFocus.h"
#include "Components/BoxComponent.h"

APlayerInputInteractable::APlayerInputInteractable()
{
	PlayerFocusComp = CreateDefaultSubobject<UPlayerFocus>("PlayerFocus");
}

void APlayerInputInteractable::Grab(USceneComponent* AttachmentPoint)
{
	Root->SetSimulatePhysics(false);
	AttachToComponent(AttachmentPoint, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
}

void APlayerInputInteractable::Drop()
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Root->SetSimulatePhysics(true);
}

void APlayerInputInteractable::ThrowWithImpulse(FVector Impulse)
{
	UE_LOG(LogTemp, Warning, TEXT("ThrowWithImpulse"));
	Root->AddImpulse(Impulse);
}

void APlayerInputInteractable::OnInteractionStart()
{
	if (!IsInteractionAllowed)
		return;
	
	Super::OnInteractionStart();
	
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
