// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapons/TS_BaseWeapon.h"
#include "Components/BoxComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "TS_GameplayTags.h"

ATS_BaseWeapon::ATS_BaseWeapon()
{
	PrimaryActorTick.bCanEverTick = false;

	SetReplicates(true);
	SetReplicateMovement(false);

	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>("WeaponMesh");
	SetRootComponent(WeaponMesh);
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	WeaponBoxCollision = CreateDefaultSubobject<UBoxComponent>("WeaponBoxCollision");
	WeaponBoxCollision->SetupAttachment(GetRootComponent());
	WeaponBoxCollision->SetBoxExtent(FVector(20.f));
	WeaponBoxCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ATS_BaseWeapon::BeginPlay()
{
	Super::BeginPlay();

	WeaponBoxCollision->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::OnBeginOverlap);
}

void ATS_BaseWeapon::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!GetOwner()) return;
	AActor* WeaponOwner = GetOwner();

	if (!WeaponOwner || OtherActor == this || OtherActor == WeaponOwner)
	{
		return;
	}

	// 아군은 때릴 수 없음
	//if (WeaponOwner->ActorHasTag(FName("Player")) && OtherActor->ActorHasTag(FName("Player")))
	//{
	//	return;
	//}

	// 이미 때린 적은 패스
	if (OverlappedActors.Contains(OtherActor))
	{
		return;
	}

	OverlappedActors.AddUnique(OtherActor);

	FGameplayEventData Payload;
	Payload.Instigator = WeaponOwner;
	Payload.Target = OtherActor;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OtherActor, GameplayTags::Events::Shared::HitReact, Payload);
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(WeaponOwner, GameplayTags::Events::Player::Attack, Payload);
}

void ATS_BaseWeapon::ToggleWeaponCollision(bool bEnabled)
{
	if (bEnabled)
	{
		GetWeaponBoxCollision()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	else
	{
		GetWeaponBoxCollision()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		OverlappedActors.Empty();
	}
}
