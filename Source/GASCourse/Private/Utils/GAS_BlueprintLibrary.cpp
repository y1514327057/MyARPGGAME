// YtsCreate


#include "Utils/GAS_BlueprintLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitiySystem/GAS_AttributeSet.h"
#include "Characters/GAS_BaseCharacter.h"
#include "Characters/GAS_PlayerCharacter.h"
#include "GameplayTags/GASTags.h"
#include "Kismet/GameplayStatics.h"

EHitDirection UGAS_BlueprintLibrary::GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator)
{
	const float Dot = FVector::DotProduct(TargetForward, ToInstigator);
	if (Dot <= -0.5f)
	{
		return EHitDirection::Back;
	}
	if (Dot < 0.5f)
	{
		//Left/Right?
		//cross 叉积计算 左右/方向
		const FVector Cross = FVector::CrossProduct(TargetForward, ToInstigator);
		if (Cross.Z < 0.f)
		{
			return EHitDirection::Left;
		}
		return EHitDirection::Right;
	}
	return EHitDirection::Forward;
}

FName UGAS_BlueprintLibrary::GetHitDirectionName(const EHitDirection& HitDirection)
{
	switch (HitDirection)
	{
	case EHitDirection::Back: return FName("Back");
	case EHitDirection::Left: return FName("Left");
	case EHitDirection::Right: return FName("Right");
	case EHitDirection::Forward: return FName("Forward");
	default: return FName("None");
	}
}

FClosestActorWithTagResult UGAS_BlueprintLibrary::FindClosestActorWithTagResult(const UObject* WorldContextObject,
	const FVector& Origin, const FName& Tag)
{
	//找带标签的最近actor
	TArray<AActor*> ActorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(WorldContextObject, Tag, ActorsWithTag);
	float ClosestDistance = TNumericLimits<float>::Max();
	AActor* ClosestActor = nullptr;
	for (auto actor : ActorsWithTag)
	{
		if (!IsValid(actor))continue;
		AGAS_BaseCharacter* Agas_BaseCharacter = Cast<AGAS_BaseCharacter>(actor);
		if (!IsValid(Agas_BaseCharacter) || !Agas_BaseCharacter->IsAlive())continue;
		const float Distance = FVector::Dist(Origin, Agas_BaseCharacter->GetActorLocation());
		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			ClosestActor = Agas_BaseCharacter;
		}
	}
	//运行完循环得知最近的
	FClosestActorWithTagResult ClosestActorWithTagResult;
	ClosestActorWithTagResult.Distance = ClosestDistance;
	ClosestActorWithTagResult.Actor = ClosestActor;
	return ClosestActorWithTagResult;
}

void UGAS_BlueprintLibrary::SendDamageEventToPlayer(AActor* Target, const TSubclassOf<UGameplayEffect>& DamageEffect,
                                                   FGameplayEventData& Payload, const FGameplayTag& DamageTag,
                                                    float Damage,UObject*OptionalParticleSystem)
{
	AGAS_PlayerCharacter* PlayerCharacter = Cast<AGAS_PlayerCharacter>(Target);
	if (!PlayerCharacter)return;
	if (!PlayerCharacter->IsAlive())return;
	UGAS_AttributeSet* Attributes = Cast<UGAS_AttributeSet>(PlayerCharacter->GetAttributeSet());
	if (!Attributes)return;

	const bool bLethal = Attributes->GetHealth() - Damage <= 0.0f;
	//HitReact Or Death
	const FGameplayTag EventTag = bLethal ? GASTags::Events::Player::Death : GASTags::Events::Player::HitReact;

	Payload.OptionalObject=OptionalParticleSystem;
	
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(PlayerCharacter, EventTag, Payload);
	
	UAbilitySystemComponent* TargetASC = PlayerCharacter->GetAbilitySystemComponent();
	if (!TargetASC)return;
	FGameplayEffectContextHandle GameplayEffectContextHandle = TargetASC->MakeEffectContext();
	FGameplayEffectSpecHandle GameplayEffectSpecHandle = TargetASC->MakeOutgoingSpec(DamageEffect,1.f, GameplayEffectContextHandle);
	
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(GameplayEffectSpecHandle, DamageTag, -Damage);
	TargetASC->ApplyGameplayEffectSpecToSelf(*GameplayEffectSpecHandle.Data.Get());
}
