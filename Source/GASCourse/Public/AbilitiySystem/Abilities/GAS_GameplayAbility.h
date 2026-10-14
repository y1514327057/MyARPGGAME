// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GAS_GameplayAbility.generated.h"

/**
 * 
 */
UCLASS()
class GASCOURSE_API UGAS_GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	 
	
	//技能本身
public:
	//基类重写
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Crash|Debug")
	bool bDrawDebugs = false;

	//添加通用的调试Debug红圈的能力
	virtual  void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
};
