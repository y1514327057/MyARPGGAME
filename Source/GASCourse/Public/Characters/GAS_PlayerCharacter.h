// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "GAS_BaseCharacter.h"
#include "GAS_PlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class GASCOURSE_API AGAS_PlayerCharacter : public AGAS_BaseCharacter
{
	GENERATED_BODY()

public:
	AGAS_PlayerCharacter();
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;
	
	//得知什么时候角色被控制 附身
	virtual void PossessedBy(AController* NewController) override;
	//网络复制
	virtual void OnRep_PlayerState() override;
private:
	UPROPERTY(VisibleAnywhere, Category="Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;
	UPROPERTY(VisibleAnywhere, Category="Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
	
};
