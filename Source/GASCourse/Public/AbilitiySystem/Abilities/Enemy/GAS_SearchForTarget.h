// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "AbilitiySystem/Abilities/GAS_GameplayAbility.h"
#include "GAS_SearchForTarget.generated.h"

namespace EPathFollowingResult
{
	enum Type : int;
}

class UAITask_MoveTo;
class AGAS_BaseCharacter;
class UAbilityTask_WaitDelay;
class UWaitGameplayEvent;
class AGAS_EnemyCharacter;
class AAIController;
/**
 * 
 */
UCLASS()
class GASCOURSE_API UGAS_SearchForTarget : public UGAS_GameplayAbility
{
	GENERATED_BODY()

public:
	UGAS_SearchForTarget();

	TWeakObjectPtr<AGAS_EnemyCharacter> OwningEnemy;
	TWeakObjectPtr<AAIController> OwningAIController;
	TWeakObjectPtr<AGAS_BaseCharacter> TargetBaseCharacter;
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo,
	                             const FGameplayEventData* TriggerEventData) override;

private:
	UPROPERTY()
	TObjectPtr<UWaitGameplayEvent> WaitGameplayEventTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> SearchForTargetEventTask;
	
	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> AttackEventTask;
	
	UPROPERTY()
	TObjectPtr<UAITask_MoveTo> MoveToLocationOrActor;
	void StartSearch();

	UFUNCTION()
	void EndAttackEventReceived(FGameplayEventData Payload);

	UFUNCTION()
	void Search();

	UFUNCTION()
	void MovetoTargetAndAttack();

	UFUNCTION()
	void AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController);
	
	UFUNCTION()
	void Attack();
	
	bool bSearchScheduled=false;
};
