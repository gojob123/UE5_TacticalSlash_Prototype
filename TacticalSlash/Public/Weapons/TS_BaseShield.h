// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TS_BaseShield.generated.h"

UCLASS()
class TACTICALSLASH_API ATS_BaseShield : public AActor
{
	GENERATED_BODY()
	
public:	
	ATS_BaseShield();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Slash|Shield")
	TObjectPtr<UStaticMeshComponent> ShieldMesh;

};
