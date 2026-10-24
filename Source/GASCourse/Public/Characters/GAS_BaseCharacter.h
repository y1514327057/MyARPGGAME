// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "GAS_BaseCharacter.generated.h"


namespace GASCourseTags
{
	extern GASCOURSE_API const FName Player;
}

struct FOnAttributeChangeData;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;


//委托类型   保存一组函数，然后在某个事件发生时调用这些函数        名字,参数两个              
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitialized, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);


UCLASS(Abstract)
class GASCOURSE_API AGAS_BaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AGAS_BaseCharacter();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const { return nullptr; }

	//委托成员
	UPROPERTY(BlueprintAssignable)
	FASCInitialized OnAscInitialized;

	bool IsAlive() const { return bAlive; }
	void SetAlive(bool bAliveStatus) { bAlive = bAliveStatus; }

	//敌人死亡重生逻辑
	UFUNCTION(BlueprintCallable, Category="Crash|Death")
	virtual void HandleRespawn();

	UFUNCTION(BlueprintCallable, Category="Crash|Attributes")
	void ResetAttribute();

	UFUNCTION(BlueprintImplementableEvent)
	void RotateToTarget(AActor* RotateTarget);
	
	UPROPERTY(EditAnywhere,Category="Crash|AI")
	float SearchRange{1000.f};
	
protected:
	void GiveStartupAbilities();
	void InitializeAttributes() const;

	//响应生命值变化的回调函数
	void OnHealthChanged(const FOnAttributeChangeData& AttributeChangeData);
	//处理角色死亡的可拓展逻辑
	virtual void HandleDeath();

private:
	//提供初始能力
	UPROPERTY(EditDefaultsOnly, Category="Crash|Ablities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
	//初始化属性
	UPROPERTY(EditDefaultsOnly, Category="Crash|Effect")
	TSubclassOf<UGameplayEffect> InitializeAttributesEffect;

	//恢复属性
	UPROPERTY(EditDefaultsOnly, Category="Crash|Effect")
	TSubclassOf<UGameplayEffect> ResetAttributesEffect;


	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess="true"), Replicated)
	bool bAlive = true;
};
