// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GAS_MeleeAttack.generated.h"

/**
 * 
 */
UCLASS()
class GASCOURSE_API UGAS_MeleeAttack : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime,
	                        const FAnimNotifyEventReference& EventReference) override;


private:
	UPROPERTY(EditAnywhere, Category = "Crash|Debugs")
	bool bDrawDebugs = false;
	
	UPROPERTY(EditAnywhere, Category = "Crash|Socket")
	FName SocketName{"FX_Trail_01_R"};

	UPROPERTY(EditAnywhere, Category = "Crash|Socket")
	float SocketExtensionOffset{40.0f};

	UPROPERTY(EditAnywhere, Category = "Crash|Socket")
	float SphereTraceRadius{60.0f};

	TArray<FHitResult> PerformSphereTrace(USkeletalMeshComponent* MeshComp) const;

	void SendEventsToActors(TArray<FHitResult> HitResults, USkeletalMeshComponent* MeshComp) const;
};
