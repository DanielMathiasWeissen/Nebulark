#pragma once

#include "CoreMinimal.h"
#include "DeterministicActor.h"
#include "NebularkPawn.quantum.h"
#include "NebularkPawn.generated.h"

class UNebularkPawnMovement;
class UFixedCapsuleCollider3dComponent;
class UFixedTransformComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class NEBULARK_API ANebularkPawn : public ADeterministicActor
{
	GENERATED_BODY()
	QGENERATED_BODY(ANebularkPawn)
	
	UPROPERTY(EditAnywhere) UFixedCapsuleCollider3dComponent* Capsule;
	UPROPERTY(EditAnywhere) UFixedTransformComponent* Transform;

	UPROPERTY(EditAnywhere) UNebularkPawnMovement* Movement;
	
	UPROPERTY(EditAnywhere) USkeletalMeshComponent* Mesh;
	UPROPERTY(EditAnywhere) USpringArmComponent* SpringArm;
	UPROPERTY(EditAnywhere) UCameraComponent* Camera;

	UPROPERTY(EditAnywhere) USceneComponent* Root;
	
	ANebularkPawn();

	void SetupPawnMesh();
	void SetupCamera();

	

protected:

	QPROPERTY()
	int PlayerPrototype;
	QREPLICATE(bool, bCanTakeDamage)

	virtual void DeterministicTick(const FDeterministicTickInfo& tick) override;

public:
	void InitPawn();
};