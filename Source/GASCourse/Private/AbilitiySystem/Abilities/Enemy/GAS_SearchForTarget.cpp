// YtsCreate


#include "AbilitiySystem/Abilities/Enemy/GAS_SearchForTarget.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "Abilities/Async/AbilityAsync_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "AbilitiySystem/Abilities/AbilityTask/WaitGameplayEvent.h"
#include "Characters/GAS_EnemyCharacter.h"
#include "GameplayTags/GASTags.h"
#include "Tasks/AITask_MoveTo.h"
#include "Utils/GAS_BlueprintLibrary.h"

UGAS_SearchForTarget::UGAS_SearchForTarget()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UGAS_SearchForTarget::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                           const FGameplayAbilityActorInfo* ActorInfo,
                                           const FGameplayAbilityActivationInfo ActivationInfo,
                                           const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	//Cache BaseChacterEnemy && AIController
	OwningEnemy = Cast<AGAS_EnemyCharacter>(GetAvatarActorFromActorInfo());
	check(OwningEnemy.IsValid());
	OwningAIController = Cast<AAIController>(OwningEnemy->GetController());
	check(OwningAIController.IsValid());

	//First Init To Search
	StartSearch();

	//Wait for attack event
	WaitGameplayEventTask = UWaitGameplayEvent::WaitGameplayEventToActorProxy(
		GetAvatarActorFromActorInfo(), GASTags::Events::Enemy::EndAttack);
	WaitGameplayEventTask->EventReceived.AddDynamic(this, &ThisClass::EndAttackEventReceived);
	WaitGameplayEventTask->StartActivation();
}


void UGAS_SearchForTarget::StartSearch()
{
	if (!OwningEnemy.IsValid() ||
		!OwningEnemy->IsAlive())
	{
		return;
	}
	if (!OwningEnemy.IsValid())return;
	const float SearchDelay = FMath::RandRange(OwningEnemy->MinAttackDelay, OwningEnemy->MaxAttackDelay);
	SearchForTargetEventTask = UAbilityTask_WaitDelay::WaitDelay(this, SearchDelay);
	SearchForTargetEventTask->OnFinish.AddDynamic(this, &UGAS_SearchForTarget::Search);
	SearchForTargetEventTask->Activate();
}

void UGAS_SearchForTarget::EndAttackEventReceived(FGameplayEventData Payload)
{
	if (OwningEnemy.IsValid() && !OwningEnemy->bIsBeingLaunched)
	{
		StartSearch();
	}
}

void UGAS_SearchForTarget::Search()
{
	// 必须放在函数最前面。
	// bSearchScheduled = false;
	SearchForTargetEventTask = nullptr;
	if (!OwningEnemy.IsValid())return;
	FVector SearchOrigin = GetAvatarActorFromActorInfo()->GetActorLocation();
	FClosestActorWithTagResult FindClosestActorWithTagResult = UGAS_BlueprintLibrary::FindClosestActorWithTagResult(
		GetAvatarActorFromActorInfo(), SearchOrigin, GASCourseTags::Player, OwningEnemy->SearchRange);
	TargetBaseCharacter = Cast<AGAS_BaseCharacter>(FindClosestActorWithTagResult.Actor);
	if (!TargetBaseCharacter.IsValid())
	{
		StartSearch();
		return;
	}
	//make sure Target is Alive & attack
	if (!TargetBaseCharacter->IsAlive())
	{
		StartSearch();
		return;
	}
	MovetoTargetAndAttack();
	//Move to target && attack
}

void UGAS_SearchForTarget::MovetoTargetAndAttack()
{
	if (!OwningEnemy.IsValid() || !OwningAIController.IsValid())
	{
		return;
	}
	if (!OwningEnemy->IsAlive())
	{
		return;
	}
	if (!TargetBaseCharacter.IsValid() ||
		!TargetBaseCharacter->IsAlive())
	{
		StartSearch();
		return;
	}
	MoveToLocationOrActor = UAITask_MoveTo::AIMoveTo(OwningAIController.Get(), FVector(), TargetBaseCharacter.Get(),
	                                                 OwningEnemy->AcceptanceRadius);
	MoveToLocationOrActor->OnMoveTaskFinished.AddUObject(this, &ThisClass::AttackTarget);
	//任务满足条件时进行移动
	// MoveToLocationOrActor->ConditionalPerformMove();
	MoveToLocationOrActor->ReadyForActivation();
}

void UGAS_SearchForTarget::AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController)
{
	if (!OwningEnemy.IsValid() ||
		!OwningEnemy->IsAlive())
	{
		return;
	}

	if (!TargetBaseCharacter.IsValid() ||
		!TargetBaseCharacter->IsAlive())
	{
		StartSearch();
		return;
	}
	if (Result != EPathFollowingResult::Success)
	{
		StartSearch();
		return;
	}
	OwningEnemy->RotateToTarget(TargetBaseCharacter.Get());
	AttackEventTask = UAbilityTask_WaitDelay::WaitDelay(this, OwningEnemy->GetTimelineLength());
	AttackEventTask->OnFinish.AddDynamic(this, &UGAS_SearchForTarget::Attack);
	AttackEventTask->Activate();
}

void UGAS_SearchForTarget::Attack()
{
	if (!OwningEnemy.IsValid() ||
		!OwningEnemy->IsAlive())
	{
		return;
	}

	if (!TargetBaseCharacter.IsValid() ||
		!TargetBaseCharacter->IsAlive())
	{
		StartSearch();
		return;
	}
	const FGameplayTag AttackTag = GASTags::GASAbilities::Enemy::Attack;
	bool bTryActivateAbilitiesByTag = GetAbilitySystemComponentFromActorInfo()->TryActivateAbilitiesByTag(
		AttackTag.GetSingleTagContainer());
	//BUG修复 这里不能是只有攻击成功时才寻找
	if (!bTryActivateAbilitiesByTag)
	{
		StartSearch();
	}
}
