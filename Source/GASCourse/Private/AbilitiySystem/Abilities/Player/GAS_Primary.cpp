// YtsCreate


#include "AbilitiySystem/Abilities/Player/GAS_Primary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Engine/OverlapResult.h"
#include "GameplayTags/GASTags.h"

TArray<AActor*> UGAS_Primary::HitBoxOverlapTest()
{
	//忽略数组
	TArray<AActor*> ActorsIgnore;
	ActorsIgnore.Add(GetAvatarActorFromActorInfo());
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
	const FVector Forward = GetAvatarActorFromActorInfo()->GetActorForwardVector() * HitBoxForwardOffset;
	const FVector HitBoxLocation = GetAvatarActorFromActorInfo()->GetActorLocation() + Forward + FVector(
		0.f, 0.f, HitBoxElevationOffset);
	//碰撞检测  ->放到结果里面
	GetWorld()->OverlapMultiByChannel(OverlapResults, HitBoxLocation, FQuat::Identity, ECC_Visibility, Shape,
	                                  QueryParams, ResponseParams);

	TArray<AActor*> ActorsHit;
	for (const FOverlapResult& Result : OverlapResults)
	{
		if (!IsValid(Result.GetActor()))continue;
		ActorsHit.AddUnique(Result.GetActor());
	}
	if (bDrawDebugs)
	{
		DrawDebugSphere(GetWorld(), HitBoxLocation, HitBoxRadius, 16, FColor::Red, false, 3.f);
		DrawHitBoxOverlapDeubgSpheres(OverlapResults, HitBoxLocation);
	}
	return ActorsHit;
}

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

void UGAS_Primary::DrawHitBoxOverlapDeubgSpheres(const TArray<FOverlapResult>& OverlapResults,
                                                 const FVector& HitBoxLocation)
{
	DrawDebugSphere(GetWorld(), HitBoxLocation, HitBoxRadius, 16, FColor::Red, false, 3.f);

	if (bDrawDebugs)
	{
		for (const FOverlapResult& Result : OverlapResults)
		{
			FVector DebugLocation = Result.GetActor()->GetActorLocation();
			DebugLocation.Z += 100.f;
			DrawDebugSphere(GetWorld(), DebugLocation, 30.f, 10, FColor::Green, false, 3.f);
		}
	}
}
