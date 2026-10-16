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
	if (bDrawDebugs)GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("Search For Target")));
	if (!OwningEnemy.IsValid())return;
	const float SearchDelay = FMath::RandRange(OwningEnemy->MinAttackDelay, OwningEnemy->MaxAttackDelay);
	SearchForTargetEventTask = UAbilityTask_WaitDelay::WaitDelay(this, SearchDelay);
	SearchForTargetEventTask->OnFinish.AddDynamic(this, &UGAS_SearchForTarget::Search);
	SearchForTargetEventTask->Activate();
}

void UGAS_SearchForTarget::EndAttackEventReceived(FGameplayEventData Payload)
{
	StartSearch();
}

void UGAS_SearchForTarget::Search()
{
	FVector SearchOrigin = GetAvatarActorFromActorInfo()->GetActorLocation();
	FClosestActorWithTagResult FindClosestActorWithTagResult = UGAS_BlueprintLibrary::FindClosestActorWithTagResult(
		this, SearchOrigin, GASCourseTags::Player);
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
	}
	else
	{
		MovetoTargetAndAttack();
	}
	//Move to target && attack
}

void UGAS_SearchForTarget::MovetoTargetAndAttack()
{
	if (!OwningEnemy.IsValid() || !OwningAIController.IsValid()||!TargetBaseCharacter->IsAlive())
	{
		StartSearch();
		return;
	}
	if (!OwningEnemy->IsAlive())
	{
		return;
	}
	
	MoveToLocationOrActor = UAITask_MoveTo::AIMoveTo(OwningAIController.Get(), FVector(), TargetBaseCharacter.Get(),
	                                                 OwningEnemy->AcceptanceRadius);
	MoveToLocationOrActor->OnMoveTaskFinished.AddUObject(this, &ThisClass::AttackTarget);
	//任务满足条件时进行移动
	MoveToLocationOrActor->ConditionalPerformMove();
}

void UGAS_SearchForTarget::AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController)
{
	OwningEnemy->RotateToTarget(TargetBaseCharacter.Get());
	AttackEventTask = UAbilityTask_WaitDelay::WaitDelay(this, OwningEnemy->GetTimelineLength());
	AttackEventTask->OnFinish.AddDynamic(this, &UGAS_SearchForTarget::Attack);
	AttackEventTask->Activate();
}

void UGAS_SearchForTarget::Attack()
{
	const FGameplayTag AttackTag = GASTags::GASAbilities::Enemy::Attack;
	GetAbilitySystemComponentFromActorInfo()->TryActivateAbilitiesByTag(AttackTag.GetSingleTagContainer());
}
