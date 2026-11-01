// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableBase.h"

// Sets default values
AInteractableBase::AInteractableBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(FName("Root"));
	SetRootComponent(Root);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("Mesh"));
	Mesh->SetupAttachment(Root);

}

// Called when the game starts or when spawned
void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AInteractableBase::OnStartFocusing()
{
	UE_LOG(LogTemp, Display, TEXT("Start Focusing on interactable: %s"), *GetActorNameOrLabel());
}

void AInteractableBase::OnEndFocusing()
{
	UE_LOG(LogTemp, Display, TEXT("End Focusing on interactable: %s"), *GetActorNameOrLabel());
}

void AInteractableBase::OnInteractionStart()
{
	UE_LOG(LogTemp, Display, TEXT("Interacting start with: %s"), *GetActorNameOrLabel());
	IsActive = true;
	
	if (OnActivationStateChange.IsBound()) //Separate function?
	{
		OnActivationStateChange.Broadcast(IsActive);
	}
}

void AInteractableBase::OnInteractionEnd()
{
	UE_LOG(LogTemp, Display, TEXT("Interacting end with: %s"), *GetActorNameOrLabel());
	IsActive = false;
	
	if (OnActivationStateChange.IsBound())
	{
		OnActivationStateChange.Broadcast(IsActive);
	}
}

