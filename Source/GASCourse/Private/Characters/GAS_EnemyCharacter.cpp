// YtsCreate


#include "Characters/GAS_EnemyCharacter.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitiySystem/GAS_AbilitySystemComponent.h"
#include "AbilitiySystem/GAS_AttributeSet.h"
#include "GameplayTags/GASTags.h"
#include "Net/UnrealNetwork.h"
#include "Runtime/AIModule/Classes/AIController.h"


AGAS_EnemyCharacter::AGAS_EnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	AbilitySystemComponent = CreateDefaultSubobject<UGAS_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<UGAS_AttributeSet>("Attribute");
}

void AGAS_EnemyCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, bIsBeingLaunched);
}

void AGAS_EnemyCharacter::StopMovementUntilLaunched()
{
	bIsBeingLaunched = true;
	AController* CharacterController = GetController<AController>();
	if (!IsValid(CharacterController))return;
	CharacterController->StopMovement();
	//UE系统检测到落地就会触发这个事件
	if (!LandedDelegate.IsAlreadyBound(this, &ThisClass::EnableMovementOnLand))
	{
		LandedDelegate.AddDynamic(this, &ThisClass::EnableMovementOnLand);
	}
}

void AGAS_EnemyCharacter::EnableMovementOnLand(const FHitResult& Hit)
{
	bIsBeingLaunched = false;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, GASTags::Events::Enemy::EndAttack,
	                                                         FGameplayEventData());
	LandedDelegate.RemoveAll(this);
}

void AGAS_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (!IsValid(GetAbilitySystemComponent()))return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(this, this);
	//委托广播
	OnAscInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
	if (!HasAuthority())return;
	GiveStartupAbilities();
	InitializeAttributes();

	//检测生命值变化
	UGAS_AttributeSet* Ugas_AttributeSet = Cast<UGAS_AttributeSet>(GetAttributeSet());
	if (!IsValid(Ugas_AttributeSet))return;
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(Ugas_AttributeSet->GetHealthAttribute()).
	                             AddUObject(this, &ThisClass::OnHealthChanged);
}

void AGAS_EnemyCharacter::HandleDeath()
{
	Super::HandleDeath();
	AAIController* AIController = GetController<AAIController>();
	if (!IsValid(AIController))return;
	AIController->StopMovement();
}

UAbilitySystemComponent* AGAS_EnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAttributeSet* AGAS_EnemyCharacter::GetAttributeSet() const
{
	return AttributeSet;
}
