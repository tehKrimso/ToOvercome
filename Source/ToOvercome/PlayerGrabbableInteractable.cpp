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

void APlayerGrabbableInteractable::Grab(USceneComponent* AttachmentPoint)
{
	Root->SetSimulatePhysics(false);
	AttachToComponent(AttachmentPoint, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
}

void APlayerGrabbableInteractable::Drop()
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Root->SetSimulatePhysics(true);
}

void APlayerGrabbableInteractable::ThrowWithImpulse(FVector Impulse)
{
	UE_LOG(LogTemp, Warning, TEXT("ThrowWithImpulse"));
	Root->AddImpulse(Impulse);
}

void APlayerGrabbableInteractable::OnInteractionStart()
{
	UE_LOG(LogTemp, Display, TEXT("Interacting start with grabbable: %s"), *GetActorNameOrLabel());
}

void APlayerGrabbableInteractable::OnInteractionEnd()
{
	UE_LOG(LogTemp, Display, TEXT("Interacting end with grabbable: %s"), *GetActorNameOrLabel());
}
