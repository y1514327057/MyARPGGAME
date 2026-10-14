// YtsCreate

#include "AbilitiySystem/GAS_AbilitySystemComponent.h"

#include "GameplayTags/GASTags.h"


void UGAS_AbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);
	HandleAutoActivedAbility(AbilitySpec);
}

void UGAS_AbilitySystemComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();

	FScopedAbilityListLock AcAbilityListLock(*this);
	for (const auto& AbilitySpec : GetActivatableAbilities())
	{
		HandleAutoActivedAbility(AbilitySpec);
	}
}

//设置等级->覆盖
void UGAS_AbilitySystemComponent::SetAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level)
{
	if (IsValid(GetAvatarActor()) && !GetAvatarActor()->HasAuthority())return;
	if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromClass(AbilityClass))
	{
		AbilitySpec->Level = Level;
		MarkAbilitySpecDirty(*AbilitySpec);
	}
}
//添加等级
void UGAS_AbilitySystemComponent::AddToAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level)
{
	if (IsValid(GetAvatarActor()) && !GetAvatarActor()->HasAuthority())return;
	if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromClass(AbilityClass))
	{
		AbilitySpec->Level += Level;
		MarkAbilitySpecDirty(*AbilitySpec);
	}
}

void UGAS_AbilitySystemComponent::HandleAutoActivedAbility(const FGameplayAbilitySpec& AbilitySpec)
{
	if (!IsValid(AbilitySpec.Ability))return;
	for (const FGameplayTag& Tag : AbilitySpec.Ability->GetAssetTags())
	{
		if (Tag.MatchesTagExact(GASTags::GASAbilities::ActivateOnGiven))
		{
			//获得后自动启动，并且持续存在。 被动技能
			TryActivateAbility(AbilitySpec.Handle);
			return;
		}
	}
}
