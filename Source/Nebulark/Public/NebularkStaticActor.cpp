#include "NebularkStaticActor.h"

#include "FixedBoxCollider3dComponent.h"

ANebularkStaticActor::ANebularkStaticActor()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Box = CreateDefaultSubobject<UFixedBoxCollider3dComponent>("BoxCollider");
	Transform = CreateDefaultSubobject<UFixedTransformComponent>("Transform");

	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);

	Transform->QState = nullptr;
	Box->QState = nullptr;
}
