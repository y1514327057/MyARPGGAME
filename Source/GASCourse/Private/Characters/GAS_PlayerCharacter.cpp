// YtsCreate


#include "GASCourse/Public/Characters/GAS_PlayerCharacter.h"

#include "AbilitySystemComponent.h"
#include "AbilitiySystem/GAS_AttributeSet.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Player/GAS_PlayerState.h"


// Sets default values
AGAS_PlayerCharacter::AGAS_PlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);
	//上下
	bUseControllerRotationPitch = false;
	//左右
	bUseControllerRotationYaw = false;
	//侧翻
	bUseControllerRotationRoll = false;

	//朝自己面向走
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	//空中控制能力
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	//手柄慢推
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	//减速
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;


	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("Camera");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 600.0f;
	CameraBoom->bUsePawnControlRotation = true;


	FollowCamera = CreateDefaultSubobject<UCameraComponent>("FollowCamera");
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	
	Tags.Add(GASCourseTags::Player);
}

UAbilitySystemComponent* AGAS_PlayerCharacter::GetAbilitySystemComponent() const
{
	//转换
	AGAS_PlayerState* Agas_PlayerState = Cast<AGAS_PlayerState>(GetPlayerState());
	if (!IsValid(Agas_PlayerState))return nullptr;
	//绑定ASC
	return Agas_PlayerState->GetAbilitySystemComponent();
}

UAttributeSet* AGAS_PlayerCharacter::GetAttributeSet() const
{
	AGAS_PlayerState* Agas_PlayerState = Cast<AGAS_PlayerState>(GetPlayerState());
	if (!IsValid(Agas_PlayerState))return nullptr;
	return Agas_PlayerState->GetAttributeSet();
}

//服务器端
void AGAS_PlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	//判断是不是在服务器运行
	if (!IsValid(GetAbilitySystemComponent())||!HasAuthority())return;
	//初始化ASC,AS
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(),this);
	//需要进行委托广播
	OnAscInitialized.Broadcast(GetAbilitySystemComponent(),GetAttributeSet());
	GiveStartupAbilities();
	InitializeAttributes();
	
	UGAS_AttributeSet* Ugas_AttributeSet = Cast<UGAS_AttributeSet>(GetAttributeSet());
	if (!IsValid(Ugas_AttributeSet))return;
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(Ugas_AttributeSet->GetHealthAttribute()).AddUObject(this,&ThisClass::OnHealthChanged);

}

//客户端提供
void AGAS_PlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	if (!IsValid(GetAbilitySystemComponent()))return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(),this);
	OnAscInitialized.Broadcast(GetAbilitySystemComponent(),GetAttributeSet());
	
	
	UGAS_AttributeSet* Ugas_AttributeSet = Cast<UGAS_AttributeSet>(GetAttributeSet());
	if (!IsValid(Ugas_AttributeSet))return;
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(Ugas_AttributeSet->GetHealthAttribute()).AddUObject(this,&ThisClass::OnHealthChanged);

}
