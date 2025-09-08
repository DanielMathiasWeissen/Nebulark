#include "NebularkPawn.h"

#include "FixedCapsuleCollider3dComponent.h"
#include "FixedTransformComponent.h"
#include "NebularkPawnMovement.h"
#include "QuantumGameInstance.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Nebulark/Helpers/NebularkDebug.h"
#include "Nebulark/Helpers/NebularkPhysics.h"
#include "Nebulark/Input/NebularkInput.h"

ANebularkPawn::ANebularkPawn()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	Capsule = CreateDefaultSubobject<UFixedCapsuleCollider3dComponent>(TEXT("Capsule"));
	Transform = CreateDefaultSubobject<UFixedTransformComponent>("Transform");
	Movement = CreateDefaultSubobject<UNebularkPawnMovement>("Movement");

	Capsule->QState = nullptr;
	Transform->QState = nullptr;
	Movement->QState = nullptr;
	QState = nullptr;

	PrimaryActorTick.bCanEverTick = true;
	
	SetupPawnMesh();
	SetupCamera();
}

void ANebularkPawn::SetupPawnMesh()
{
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	if (Mesh)
	{
		Mesh->bOwnerNoSee = false;
		Mesh->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPose;
		Mesh->bCastDynamicShadow = true;
		Mesh->bAffectDynamicIndirectLighting = true;
		Mesh->PrimaryComponentTick.TickGroup = TG_PrePhysics;
		Mesh->SetupAttachment(RootComponent);
		Mesh->SetCollisionProfileName(TEXT("Mesh"));
		Mesh->SetGenerateOverlapEvents(false);
		Mesh->SetCanEverAffectNavigation(false);
	}
}

void ANebularkPawn::SetupCamera()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 350.f;
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->SocketOffset = FVector(0.f, 0.f, 120.f);
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;
	Camera->FieldOfView = 95.f;
}

void ANebularkPawn::DeterministicTick(const FDeterministicTickInfo& tick)
{
	auto& physics = Physics3D();

	NebularkDebug::Line(GetWorld(), Transform->QState->Value.position, Transform->QState->Value.position + Transform->QState->Value.Forward()*corium::MathConsts::_10, FColor::Green, false);

	corium::QueryHit3D OutHit;
	
	if(NebularkPhysics::LineTrace(physics, Transform->QState->Value.position, Transform->QState->Value.Forward(), corium::MathConsts::_10, Capsule, OutHit))
	{
		FCVector3 hit = FCVector3{OutHit.GetPoint().x, OutHit.GetPoint().y, OutHit.GetPoint().z};
		NebularkDebug::Sphere(GetWorld(), hit, corium::MathConsts::_2, FColor::Red, false);
	}

	auto tickInput = tick.InputSet->Inputs[QState->Player];
	if (tickInput.Flags.playerNotPresent() == false && tickInput.Data->getSize() > 0)
	{
		FNebularkInput input = FNebularkInput(tickInput.Data);
		FCVector3 direction = FCVector3(input.Direction().x, input.Direction().y, 0);
		UE_LOG(LogTemp, Warning, TEXT("%f"), direction.x.asDouble());
	}
}

void ANebularkPawn::InitPawn()
{
	if(UQuantumGameInstance* GameInstance = GetWorld()->GetGameInstance<UQuantumGameInstance>())
	{
		if(GameInstance->IsLocalPlayer(QState->Player))
		{
			if (const auto PlayerController = GameInstance->GetPrimaryPlayerController(false))
			{
				PlayerController->SetViewTargetWithBlend(this);
			}
		}
	}
}
