// YtsCreate


#include "Player/GAS_PlayerState.h"
#include "AbilitySystemComponent.h"
#include "AbilitiySystem/GAS_AbilitySystemComponent.h"
#include "AbilitiySystem/GAS_AttributeSet.h"

AGAS_PlayerState::AGAS_PlayerState()
{
	//1/100= 10ms更新
	SetNetUpdateFrequency(100.f);

	AbilitySystemComponent = CreateDefaultSubobject<UGAS_AbilitySystemComponent>("AbilitySystemComponent");
	//启用网络复制
	AbilitySystemComponent->SetIsReplicated(true);
	//复制模式
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	
	//添加属性集
	Attribute = CreateDefaultSubobject<UGAS_AttributeSet>("Attribute");
}

UAbilitySystemComponent* AGAS_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAttributeSet* AGAS_PlayerState::GetAttributeSet() const
{
	return Attribute;
}
