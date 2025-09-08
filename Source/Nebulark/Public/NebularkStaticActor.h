#pragma once

#include "CoreMinimal.h"
#include "DeterministicActor.h"
#include "NebularkStaticActor.quantum.h"
#include "NebularkStaticActor.generated.h"


class UFixedBoxCollider3dComponent;
class UFixedStaticCollider3dComponent;

UCLASS()
class NEBULARK_API ANebularkStaticActor : public ADeterministicActor
{
	GENERATED_BODY()
	QGENERATED_BODY(ANebularkStaticActor)

	ANebularkStaticActor();
	
	UPROPERTY(EditAnywhere) USceneComponent* Root;
	UPROPERTY(EditAnywhere) UStaticMeshComponent* Mesh;
	
	UPROPERTY(EditAnywhere) UFixedBoxCollider3dComponent* Box;
	UPROPERTY(EditAnywhere) UFixedTransformComponent* Transform;
};