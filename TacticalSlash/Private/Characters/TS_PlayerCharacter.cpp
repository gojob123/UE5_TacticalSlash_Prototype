// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/TS_PlayerCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "States/TS_PlayerState.h"
#include "AbilitySystem/TS_AbilitySystemComponent.h"
#include "AbilitySystem/TS_AttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameModeBase.h"

ATS_PlayerCharacter::ATS_PlayerCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 400.f;
	CameraBoom->SocketOffset = FVector(0.f, 0.f, 70.f);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>("FollowCamera");
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	Tags.Add(FName("Player"));
}

UAbilitySystemComponent* ATS_PlayerCharacter::GetAbilitySystemComponent() const
{
	ATS_PlayerState* PS = Cast<ATS_PlayerState>(GetPlayerState());
	if (!PS) return nullptr;

	return PS->GetAbilitySystemComponent();
}

UTS_AttributeSet* ATS_PlayerCharacter::GetAttributeSet() const
{
	ATS_PlayerState* PS = Cast<ATS_PlayerState>(GetPlayerState());
	if (!PS) return nullptr;

	return PS->GetAttributeSet();
}

void ATS_PlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// Only Server
	if (!GetAbilitySystemComponent() || !HasAuthority()) return;

	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);

	// GiveAbility는 Server에서만!
	GiveStartupAbilities();
	GiveStartupAttributes();

	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetAttributeSet()->GetCurrentHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
}

void ATS_PlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	// Only Client
	if (!GetAbilitySystemComponent()) return;

	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);

	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetAttributeSet()->GetCurrentHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
}

void ATS_PlayerCharacter::Death()
{
	Super::Death();

	if (!IsLocallyControlled() || !GameOverWidgetClass) return;

	if (!GameOverWidget)
	{
		GameOverWidget = CreateWidget<UUserWidget>(GetWorld(), GameOverWidgetClass);
	}

	GameOverWidget->AddToViewport();
}

void ATS_PlayerCharacter::RequestRespawn()
{
	ServerRespawn();
}

void ATS_PlayerCharacter::ServerRespawn_Implementation()
{
	bAlive = true;
	ResetAttributes();
	TeleportToPlayerStart();
	MulticastRespawn();
}

void ATS_PlayerCharacter::MulticastRespawn_Implementation()
{
	// Death Montage 취소!
	StopAnimMontage();

	if (GetCharacterMovement())
	{
		GetCharacterMovement()->GravityScale = 1.f;
	}

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ATS_PlayerCharacter::ResetAttributes()
{
	if (!GetAbilitySystemComponent() || !ResetAttributesEffect) return;

	FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(ResetAttributesEffect, 1.f, ContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

void ATS_PlayerCharacter::TeleportToPlayerStart()
{
	AGameModeBase* GameMode = UGameplayStatics::GetGameMode(this);
	if (!GameMode || !GetController()) return;

	AActor* PlayerStart = GameMode->FindPlayerStart(GetController());
	if (!PlayerStart) return;

	SetActorLocation(PlayerStart->GetActorLocation());
}
