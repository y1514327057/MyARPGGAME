// YtsCreate


#include "GASCourse/Public/Player/GAS_PlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Characters/GAS_BaseCharacter.h"
#include "Characters/GAS_PlayerCharacter.h"
#include "GameFramework/Character.h"
#include "GameplayTags/GASTags.h"

void AGAS_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	//设置角色上下文
	UEnhancedInputLocalPlayerSubsystem* InputLocalPlayerSubsystem = ULocalPlayer::GetSubsystem<
		UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (IsValid(InputLocalPlayerSubsystem))
	{
		for (auto& Context : InputMappingContexts)
		{
			InputLocalPlayerSubsystem->AddMappingContext(Context, 0);
		}
	}
	//Cast
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (!IsValid(EnhancedInputComponent))
	{
		return;
	}
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::Jump);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::StopJump);
	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::Look);

	//能力激活
	EnhancedInputComponent->BindAction(PrimaryAction, ETriggerEvent::Started, this, &ThisClass::Primary);
	EnhancedInputComponent->BindAction(SecondaryAction, ETriggerEvent::Started, this, &ThisClass::Secondary);
	EnhancedInputComponent->BindAction(TertiaryAction, ETriggerEvent::Started, this, &ThisClass::Tertiary);
}


void AGAS_PlayerController::Jump()
{
	if (!IsAlive())return; 
	if (!IsValid(GetCharacter()))return;
	GetCharacter()->Jump();
}

void AGAS_PlayerController::StopJump()
{
	if (!IsAlive())return; 
	if (!IsValid(GetCharacter()))return;
	GetCharacter()->StopJumping();
}

void AGAS_PlayerController::Move(const FInputActionValue& Value)
{
	if (!IsAlive())return; 
	if (!IsValid(GetPawn()))return;
	const FVector2D MovementVector = Value.Get<FVector2D>();
	//Find which way is forward 
	const FRotator YawControlRotator(0.f, GetControlRotation().Yaw, 0.f);
	//X表示前方在3维系统中
	const FVector ForwardDirection = FRotationMatrix(YawControlRotator).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawControlRotator).GetUnitAxis(EAxis::Y);

	GetPawn()->AddMovementInput(ForwardDirection, MovementVector.Y);
	GetPawn()->AddMovementInput(RightDirection, MovementVector.X);
}

void AGAS_PlayerController::Look(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	AddYawInput(LookVector.X);
	AddPitchInput(LookVector.Y);
}

void AGAS_PlayerController::Primary()
{
	//按标签激活能力
	ActivateAbility(GASTags::GASAbilities::Primary);
}

void AGAS_PlayerController::Secondary()
{
	ActivateAbility(GASTags::GASAbilities::Secondary);
}

void AGAS_PlayerController::Tertiary()
{
	ActivateAbility(GASTags::GASAbilities::Tertiary);
}

//按Tag激活能力
void AGAS_PlayerController::ActivateAbility(const FGameplayTag& Ability) const
{
	if (!IsAlive())return; 
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	if (!IsValid(ASC))return;
	ASC->TryActivateAbilitiesByTag(Ability.GetSingleTagContainer());
}

bool AGAS_PlayerController::IsAlive() const
{
	AGAS_BaseCharacter* Agas_BaseCharacter = Cast<AGAS_BaseCharacter>(GetPawn());
	if (!IsValid(Agas_BaseCharacter))return false;
	return Agas_BaseCharacter->IsAlive();
}
