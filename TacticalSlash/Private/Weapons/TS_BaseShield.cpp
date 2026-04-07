// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapons/TS_BaseShield.h"

ATS_BaseShield::ATS_BaseShield()
{
	PrimaryActorTick.bCanEverTick = false;

	SetReplicates(true);
	SetReplicateMovement(false);

	ShieldMesh = CreateDefaultSubobject<UStaticMeshComponent>("ShieldMesh");
	SetRootComponent(ShieldMesh);
	ShieldMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
