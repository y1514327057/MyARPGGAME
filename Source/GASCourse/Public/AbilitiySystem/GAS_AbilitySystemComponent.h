// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GAS_AbilitySystemComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GASCOURSE_API UGAS_AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	//管理技能的组件


public:
	virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;
	virtual void OnRep_ActivateAbilities() override;


	//等级设置
	UFUNCTION(BlueprintCallable, Category="Crash|Ability")
	void SetAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level);

	//能力等级
	UFUNCTION(BlueprintCallable, Category="Crash|Ability")
	void AddToAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level = 1);

private:
	void HandleAutoActivedAbility(const FGameplayAbilitySpec& AbilitySpec);
};
