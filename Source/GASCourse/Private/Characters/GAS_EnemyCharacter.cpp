// YtsCreate


#include "Characters/GAS_EnemyCharacter.h"

#include "AbilitySystemComponent.h"
#include "AbilitiySystem/GAS_AbilitySystemComponent.h"
#include "AbilitiySystem/GAS_AttributeSet.h"
#include "Runtime/AIModule/Classes/AIController.h"


AGAS_EnemyCharacter::AGAS_EnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	AbilitySystemComponent = CreateDefaultSubobject<UGAS_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<UGAS_AttributeSet>("Attribute");
}

void AGAS_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (!IsValid(GetAbilitySystemComponent()))return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(this, this);
	//委托广播
	OnAscInitialized.Broadcast(GetAbilitySystemComponent(),GetAttributeSet());
	if (!HasAuthority())return;
	GiveStartupAbilities();
	InitializeAttributes();
	
	//检测生命值变化
	UGAS_AttributeSet* Ugas_AttributeSet = Cast<UGAS_AttributeSet>(GetAttributeSet());
	if (!IsValid(Ugas_AttributeSet))return;
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(Ugas_AttributeSet->GetHealthAttribute()).AddUObject(this,&ThisClass::OnHealthChanged);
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
