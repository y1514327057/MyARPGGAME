// YtsCreate


#include "Utils/GAS_BlueprintLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AssetTypeCategories.h"
#include "AbilitiySystem/GAS_AttributeSet.h"
#include "Characters/GAS_BaseCharacter.h"
#include "Characters/GAS_EnemyCharacter.h"
#include "Characters/GAS_PlayerCharacter.h"
#include "Engine/OverlapResult.h"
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

FClosestActorWithTagResult UGAS_BlueprintLibrary::FindClosestActorWithTagResult(UObject* WorldContextObject,
	const FVector& Origin, const FName& Tag,float SearchRange)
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
		
		if (AGAS_BaseCharacter* EnemyBaseCharacter=Cast<AGAS_BaseCharacter>(WorldContextObject);IsValid(EnemyBaseCharacter))
		{
			if (Distance>EnemyBaseCharacter->SearchRange)continue;
		}
		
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
                                                    float Damage, const FGameplayTag& OverrideTag,
                                                    UObject* OptionalParticleSystem)
{
	AGAS_BaseCharacter* BaseCharacter = Cast<AGAS_BaseCharacter>(Target);
	if (!BaseCharacter)return;
	if (!BaseCharacter->IsAlive())return;
	FGameplayTag EventTag;
	if (!OverrideTag.MatchesTagExact(GASTags::NoneTag))
	{
		EventTag = OverrideTag;
	}
	else
	{
		//受击/死亡Tag
		UGAS_AttributeSet* Attributes = Cast<UGAS_AttributeSet>(BaseCharacter->GetAttributeSet());
		if (!Attributes)return;
		const bool bLethal = Attributes->GetHealth() - Damage <= 0.0f;
		EventTag = bLethal ? GASTags::Events::Player::Death : GASTags::Events::Player::HitReact;
	}
	//粒子系统
	Payload.OptionalObject = OptionalParticleSystem;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(BaseCharacter, EventTag, Payload);

	UAbilitySystemComponent* TargetASC = BaseCharacter->GetAbilitySystemComponent();
	if (!TargetASC)return;
	FGameplayEffectContextHandle GameplayEffectContextHandle = TargetASC->MakeEffectContext();
	FGameplayEffectSpecHandle GameplayEffectSpecHandle = TargetASC->MakeOutgoingSpec(
		DamageEffect, 1.f, GameplayEffectContextHandle);

	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(GameplayEffectSpecHandle, DamageTag, -Damage);
	TargetASC->ApplyGameplayEffectSpecToSelf(*GameplayEffectSpecHandle.Data.Get());
}

void UGAS_BlueprintLibrary::SendDamageEventToPlayers(TArray<AActor*> Targets,
                                                     const TSubclassOf<UGameplayEffect>& DamageEffect,
                                                     FGameplayEventData& Payload, const FGameplayTag& Tag,
                                                     float Damage, const FGameplayTag& OverrideTag,
                                                     UObject* OptionalParticleSystem)
{
	for (AActor* Target : Targets)
	{
		SendDamageEventToPlayer(Target, DamageEffect, Payload, Tag, Damage, OverrideTag, OptionalParticleSystem);
	}
}

TArray<AActor*> UGAS_BlueprintLibrary::HitBoxOverlapTest(AActor* AvatarActor, float HitBoxRadius,
                                                         float HitBoxForwardOffset, float HitBoxElevationOffset,
                                                         bool bDrawDebugs)
{
	//忽略数组
	TArray<AActor*> ActorsIgnore;
	ActorsIgnore.Add(AvatarActor);
	//查询碰撞参数
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActors(ActorsIgnore);
	//碰撞相应规则
	FCollisionResponseParams ResponseParams;
	ResponseParams.CollisionResponse.SetAllChannels(ECR_Ignore);
	ResponseParams.CollisionResponse.SetResponse(ECC_Pawn, ECR_Block);
	//保存检测结果
	TArray<FOverlapResult> OverlapResults;
	FCollisionShape Shape = FCollisionShape::MakeSphere(HitBoxRadius);
	//计算Debug球的位置  偏移量+球心
	const FVector Forward = AvatarActor->GetActorForwardVector() * HitBoxForwardOffset;
	const FVector HitBoxLocation = AvatarActor->GetActorLocation() + Forward + FVector(
		0.f, 0.f, HitBoxElevationOffset);
	//碰撞检测  ->放到结果里面
	UWorld* World = GEngine->GetWorldFromContextObject(AvatarActor, EGetWorldErrorMode::ReturnNull);
	if (!IsValid(World))return {};
	World->OverlapMultiByChannel(OverlapResults, HitBoxLocation, FQuat::Identity, ECC_Visibility, Shape,
	                             QueryParams, ResponseParams);

	TArray<AActor*> ActorsHit;
	for (const FOverlapResult& Result : OverlapResults)
	{
		//转换成基类角色
		AGAS_BaseCharacter* Agas_BaseCharacter = Cast<AGAS_BaseCharacter>(Result.GetActor());
		if (!IsValid(Agas_BaseCharacter))continue;
		if (!Agas_BaseCharacter)continue;
		ActorsHit.AddUnique(Agas_BaseCharacter);
	}
	if (bDrawDebugs)
	{
		DrawDebugSphere(World, HitBoxLocation, HitBoxRadius, 30, FColor::Green, false, false);
		DrawHitBoxOverlapDeubgSpheres(AvatarActor, OverlapResults, HitBoxLocation, HitBoxRadius, bDrawDebugs);
	}
	return ActorsHit;
}

//受击命中的敌人
void UGAS_BlueprintLibrary::DrawHitBoxOverlapDeubgSpheres(const UObject* WorldContextObject,
                                                          const TArray<FOverlapResult>& OverlapResults,
                                                          const FVector& HitBoxLocation,
                                                          const float HitBoxRadius,
                                                          bool bDrawDebugs)

{
	auto World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
	if (!IsValid(World))return;


	if (bDrawDebugs)
	{
		for (const FOverlapResult& Result : OverlapResults)
		{
			FVector DebugLocation = Result.GetActor()->GetActorLocation();
			DebugLocation.Z += 100.f;
			DrawDebugSphere(World, DebugLocation, 30.f, 10, FColor::Green, false, 3.f);
		}
	}
}

TArray<AActor*> UGAS_BlueprintLibrary::ApplyKnockback(AActor* AvatarActor, const TArray<AActor*>& HitActors,
                                                      float InnerRadius,
                                                      float OuterRadius, float LaunchForceMagnitude,
                                                      float RotationAngle,
                                                      bool bDrawDebugs)
{
	for (auto& HitActor : HitActors)
	{
		ACharacter* HitCharacter = Cast<ACharacter>(HitActor);
		if (!IsValid(HitCharacter) || !IsValid(AvatarActor))return {};
		const FVector HitCharacterLocation = HitCharacter->GetActorLocation();
		const FVector AvatarLocation = AvatarActor->GetActorLocation();
		//角色->敌人
		const FVector ToTarget = HitCharacterLocation - AvatarLocation;
		const float Distance = FVector::Dist(HitCharacterLocation, AvatarLocation);

		float LaunchForce = 0.f;
		if (Distance > OuterRadius)continue;
		if (Distance <= InnerRadius)
		{
			LaunchForce = LaunchForceMagnitude;
		}
		else
		{
			const FVector2D FallofRange(InnerRadius, OuterRadius); //input x
			const FVector2D LaunchForceRange(LaunchForceMagnitude, 0.f); //input y
			LaunchForce = FMath::GetMappedRangeValueClamped(FallofRange, LaunchForceRange, Distance);
		}

		if (bDrawDebugs)
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green,
			                                 FString::Printf(TEXT("Launch %f"), LaunchForce));

		//获取 向量 去除z方向
		FVector KnockbackForce = ToTarget.GetSafeNormal();
		KnockbackForce.Z = 0.f;
		//右手定则
		const FVector Right = KnockbackForce.RotateAngleAxis(90.f, FVector::UpVector);
		KnockbackForce = KnockbackForce.RotateAngleAxis(-RotationAngle, Right) * LaunchForce;
		if (bDrawDebugs)
		{
			UWorld* WorldFromContextObject = GEngine->GetWorldFromContextObject(
				AvatarActor, EGetWorldErrorMode::ReturnNull);
			DrawDebugDirectionalArrow(WorldFromContextObject, HitCharacterLocation,
			                          HitCharacterLocation + KnockbackForce, 100.f,
			                          FColor::Red);
		}
		if (AGAS_EnemyCharacter* Agas_EnemyCharacter = Cast<AGAS_EnemyCharacter>(HitCharacter); IsValid(
			Agas_EnemyCharacter))
		{
			Agas_EnemyCharacter->StopMovementUntilLaunched();
		}
		//对角色施加一个瞬时的速度，实现击飞、弹射、跳跃等效果
		HitCharacter->LaunchCharacter(KnockbackForce, true, true);
	}
	return HitActors;
}
