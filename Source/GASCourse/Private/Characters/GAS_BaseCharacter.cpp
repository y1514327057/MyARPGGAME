// YtsCreate


#include "GASCourse/Public/Characters/GAS_BaseCharacter.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "GameplayAbilitySpec.h"
#include "AbilitiySystem/Abilities/Enemy/GAS_SearchForTarget.h"
#include "Net/UnrealNetwork.h"


namespace GASCourseTags
{
	const FName Player = FName("Player");
}

// Sets default values
AGAS_BaseCharacter::AGAS_BaseCharacter()
{
	//这个 Actor 不需要每帧执行 Tick。
	PrimaryActorTick.bCanEverTick = false;

	//不管 Mesh 是否可见，都继续更新动画 Pose，并刷新骨骼。
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
}

void AGAS_BaseCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, bAlive);

}

UAbilitySystemComponent* AGAS_BaseCharacter::GetAbilitySystemComponent() const
{
	return nullptr;
}



void AGAS_BaseCharacter::GiveStartupAbilities()
{
	if (!IsValid(GetAbilitySystemComponent()))return;
	//角色初始能力赋值
	for (const auto& Ability : StartupAbilities)
	{
		//什么技能，技能等级，谁拥有
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability);
		GetAbilitySystemComponent()->GiveAbility(AbilitySpec);
	}
}

void AGAS_BaseCharacter::InitializeAttributes() const
{
	checkf(IsValid(InitializeAttributesEffect), TEXT("InitializeAttribute not set."));
	FGameplayEffectContextHandle GameplayEffectContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	FGameplayEffectSpecHandle GameplayEffectSpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(
		InitializeAttributesEffect, 1.f, GameplayEffectContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*GameplayEffectSpecHandle.Data.Get());
}

void AGAS_BaseCharacter::ResetAttribute()
{
	checkf(IsValid(ResetAttributesEffect), TEXT("ResetAttributesEffect not set."));
	if (!IsValid(GetAbilitySystemComponent()))return;
	FGameplayEffectContextHandle GameplayEffectContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	FGameplayEffectSpecHandle GameplayEffectSpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(
		ResetAttributesEffect, 1.f, GameplayEffectContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*GameplayEffectSpecHandle.Data.Get());
}

void AGAS_BaseCharacter::OnHealthChanged(const FOnAttributeChangeData& AttributeChangeData)
{
	if (AttributeChangeData.NewValue <= 0.f)
	{
		//说明已死亡
		HandleDeath();
	}
}

void AGAS_BaseCharacter::HandleDeath()
{
	bAlive = false;
	//Debug
	// if (IsValid(GEngine))
	// {
	// 	GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("%s has died!"), *GetName()));
	// }
}

void AGAS_BaseCharacter::HandleRespawn()
{
	UE_LOG(LogTemp, Warning, TEXT("HandleRespawn called"));
	bAlive = true;
}
