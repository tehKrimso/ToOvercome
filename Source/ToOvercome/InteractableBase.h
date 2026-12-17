// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "IInteractable.h"
#include "GameFramework/Actor.h"
#include "InteractableBase.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnActivationStateChange, AInteractableBase*, Trigger ,bool, IsActiveState);


UCLASS()
class TOOVERCOME_API AInteractableBase : public AActor, public IInteractable
{
	GENERATED_BODY()
	
	
public:	
	// Sets default values for this actor's properties
	AInteractableBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USceneComponent* Root;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	class UBoxComponent* BoxComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* Mesh;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	bool IsActive = false;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void OnInteractionStart() override;
	virtual void OnInteractionEnd() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintAssignable)
	FOnActivationStateChange OnActivationStateChange;

};
