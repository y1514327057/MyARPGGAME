// YtsCreate


#include "AbilitiySystem/Abilities/Player/GAS_Primary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Engine/OverlapResult.h"
#include "GameplayTags/GASTags.h"


void UGAS_Primary::SendHitReactEventToActors(const TArray<AActor*> ActorsHit)
{
	for (AActor* HitActor : ActorsHit)
	{
		//负载
		FGameplayEventData Payload;
		//攻击者是谁
		Payload.Instigator = GetAvatarActorFromActorInfo();
		//这里发送了一个 Tag标签的通知
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(HitActor, GASTags::Events::Enemy::HitReact, Payload);
	}
}

