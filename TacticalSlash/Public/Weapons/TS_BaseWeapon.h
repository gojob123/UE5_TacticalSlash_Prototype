// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TS_BaseWeapon.generated.h"

class UBoxComponent;

UCLASS()
class TACTICALSLASH_API ATS_BaseWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	ATS_BaseWeapon();

	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable, Category = "Slash|Weapon")
	void ToggleWeaponCollision(bool bEnabled);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Slash|Weapon")
	TObjectPtr<UStaticMeshComponent> WeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Slash|Weapon")
	TObjectPtr<UBoxComponent> WeaponBoxCollision;

private:
	UPROPERTY()
	TArray<AActor*> OverlappedActors;

public:
	FORCEINLINE UBoxComponent* GetWeaponBoxCollision() const { return WeaponBoxCollision; }

};
