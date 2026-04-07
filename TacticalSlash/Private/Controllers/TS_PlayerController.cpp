// Fill out your copyright notice in the Description page of Project Settings.


#include "Controllers/TS_PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Characters/TS_PlayerCharacter.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/TS_AbilitySystemComponent.h"
#include "TS_GameplayTags.h"
#include "UI/TS_PlayerWidget.h"
#include "AbilitySystem/TS_AttributeSet.h"

void ATS_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!Subsystem) return;

	for (const auto& MappingContext : InputMappingContexts)
	{
		Subsystem->AddMappingContext(MappingContext, 0);
	}

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EnhancedInputComponent) return;

	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::Jump);
	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::Look);
	EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Started, this, &ThisClass::Pause);
	EnhancedInputComponent->BindAction(LightAttackAction, ETriggerEvent::Started, this, &ThisClass::LightAttack);
	EnhancedInputComponent->BindAction(BuffAction, ETriggerEvent::Started, this, &ThisClass::Buff);
	EnhancedInputComponent->BindAction(StabAction, ETriggerEvent::Started, this, &ThisClass::Stab);
}

void ATS_PlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	AddPlayerWidget();
}

void ATS_PlayerController::AcknowledgePossession(APawn* P)
{
	Super::AcknowledgePossession(P);

	AddPlayerWidget();
}

void ATS_PlayerController::Jump()
{
	if (!GetCharacter() || !GetAbilitySystemComponent() || GetAbilitySystemComponent()->HasMatchingGameplayTag(GameplayTags::Abilities::Player::BlockCharacterJump))
	{
		return;
	}
	GetCharacter()->Jump();
}

void ATS_PlayerController::Move(const FInputActionValue& Value)
{
	if (!GetPawn()) return;

	const FVector2D MovementVector = Value.Get<FVector2D>();

	const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
	const FVector ForwardVector = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightVector = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	GetPawn()->AddMovementInput(ForwardVector, MovementVector.Y);
	GetPawn()->AddMovementInput(RightVector, MovementVector.X);
}

void ATS_PlayerController::Look(const FInputActionValue& Value)
{
	if (!GetPawn()) return;

	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	AddYawInput(LookAxisVector.X);
	AddPitchInput(LookAxisVector.Y);
}

void ATS_PlayerController::Pause()
{
	if (!PauseWidgetClass) return;

	if (!PauseWidget)
	{
		PauseWidget = CreateWidget<UUserWidget>(this, PauseWidgetClass);
	}

	if (PauseWidget)
	{
		bPauseWidgetOpen = !bPauseWidgetOpen;
		if (bPauseWidgetOpen)
		{
			PauseWidget->AddToViewport();
			FInputModeGameAndUI InputMode;
			InputMode.SetWidgetToFocus(PauseWidget->TakeWidget());
			SetInputMode(InputMode);
			bShowMouseCursor = true;
		}
		else
		{
			PauseWidget->RemoveFromParent();
			FInputModeGameOnly InputMode;
			SetInputMode(InputMode);
			bShowMouseCursor = false;
		}
	}
}

void ATS_PlayerController::LightAttack()
{
	ActivateAbility(GameplayTags::Abilities::Player::LightAttack);
}

void ATS_PlayerController::Buff()
{
	ActivateAbility(GameplayTags::Abilities::Player::Buff);
}

void ATS_PlayerController::Stab()
{
	ActivateAbility(GameplayTags::Abilities::Player::Stab);
}

void ATS_PlayerController::ActivateAbility(const FGameplayTag& AbilityTag) const
{
	if (!GetAbilitySystemComponent()) return;
	
	GetAbilitySystemComponent()->TryActivateAbilitiesByTag(AbilityTag.GetSingleTagContainer());
}

UAbilitySystemComponent* ATS_PlayerController::GetAbilitySystemComponent() const
{
	if (!AbilitySystemComponent)
	{
		AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	}

	return AbilitySystemComponent;
}

void ATS_PlayerController::AddPlayerWidget()
{
	// PlayerWidget은 각 로컬에서만 생성!
	if (!IsLocalPlayerController() || !PlayerWidgetClass) return;

	if (!PlayerWidget)
	{
		PlayerWidget = CreateWidget<UTS_PlayerWidget>(this, PlayerWidgetClass);
	}

	ATS_PlayerCharacter* PlayerCharacter = Cast<ATS_PlayerCharacter>(GetPawn());
	if (!PlayerCharacter) return;

	UTS_AttributeSet* AttributeSet = PlayerCharacter->GetAttributeSet();
	if (!AttributeSet) return;

	PlayerWidget->InitializePlayerWidget(GetAbilitySystemComponent(), AttributeSet);

	PlayerWidget->AddToViewport();
}
