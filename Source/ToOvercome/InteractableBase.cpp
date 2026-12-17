// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableBase.h"
#include "Components/BoxComponent.h"

// Sets default values
AInteractableBase::AInteractableBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	
	Root = CreateDefaultSubobject<USceneComponent>("Root");
	SetRootComponent(Root);
	
	BoxComp = CreateDefaultSubobject<UBoxComponent>(FName("BoxComponent"));
	BoxComp->SetupAttachment(Root);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("Mesh"));
	Mesh->SetupAttachment(BoxComp);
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

void AInteractableBase::OnInteractionStart()
{
	UE_LOG(LogTemp, Display, TEXT("Interacting start with: %s"), *GetActorNameOrLabel());
	IsActive = true;
	
	if (OnActivationStateChange.IsBound()) //Separate function?
	{
		OnActivationStateChange.Broadcast(this, IsActive);
	}
}

void AInteractableBase::OnInteractionEnd()
{
	UE_LOG(LogTemp, Display, TEXT("Interacting end with: %s"), *GetActorNameOrLabel());
	IsActive = false;
	
	if (OnActivationStateChange.IsBound())
	{
		OnActivationStateChange.Broadcast(this, IsActive);
	}
}

