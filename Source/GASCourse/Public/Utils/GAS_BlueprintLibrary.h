// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "GameplayTags/GASTags.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GAS_BlueprintLibrary.generated.h"

struct FGameplayTag;
struct FGameplayEventData;
class UGameplayEffect;

UENUM(BlueprintType)
enum class EHitDirection:uint8
{
	Left,
	Right,
	Forward,
	Back
};

USTRUCT(BlueprintType)
struct FClosestActorWithTagResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AActor> Actor;

	UPROPERTY(BlueprintReadWrite)
	float Distance{0.f};
};


UCLASS()
class GASCOURSE_API UGAS_BlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	//参数1：敌人当前面对的朝向、参数2：敌人和玩家之间的朝向
	UFUNCTION(BlueprintPure)
	static EHitDirection GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator);

	UFUNCTION(BlueprintPure)
	static FName GetHitDirectionName(const EHitDirection& HitDirection);


	UFUNCTION(BlueprintCallable)
	static FClosestActorWithTagResult FindClosestActorWithTagResult(UObject* WorldContextObject,
	                                                                const FVector& Origin, const FName& Tag,float SearchRange);

	UFUNCTION(BlueprintCallable)
	static void SendDamageEventToPlayer(AActor* Target, const TSubclassOf<UGameplayEffect>& DamageEffect,
	                                    UPARAM(ref) FGameplayEventData& Payload, const FGameplayTag& Tag, float Damage,
	                                    const FGameplayTag& OverrideTag,
	                                    UObject* OptionalParticleSystem = nullptr);
	UFUNCTION(BlueprintCallable)
	static void SendDamageEventToPlayers(TArray<AActor*> Targets, const TSubclassOf<UGameplayEffect>& DamageEffect,
	                                     UPARAM(ref) FGameplayEventData& Payload, const FGameplayTag& Tag, float Damage,
	                                     const FGameplayTag& OverrideTag,
	                                     UObject* OptionalParticleSystem = nullptr);
	UFUNCTION(BlueprintCallable, Category="Crash|Abilities")
	static TArray<AActor*> HitBoxOverlapTest(AActor* AvatarActor, float HitBoxRadius, float HitBoxForwardOffset = 0.f,
	                                         float HitBoxElevationOffset = 0.f, bool bDrawDebugs = false);

	static void DrawHitBoxOverlapDeubgSpheres(const UObject* WorldContextObject,
	                                          const TArray<FOverlapResult>& FOverlapResults,
	                                          const FVector& HitBoxLocation, float HitBoxRadius,
	                                          bool bDrawDebugs = false);

	UFUNCTION(BlueprintCallable, Category="Crash|Abilities")
	static TArray<AActor*> ApplyKnockback(AActor* Actor, const TArray<AActor*>& HitActors, float InnerRadius,
	                                      float OuterRadius,
	                                      float LaunchForceMagnitude, float RotationAngle, bool bDrawDebugs = false);
};
