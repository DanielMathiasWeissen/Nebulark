#pragma once


#include "QuantumObjectInterface.h"
#include "NebularkPawnMovement.quantum.h"
#include "NebularkPawnMovement.generated.h"

class ANebularkPawn;

UCLASS()
class NEBULARK_API UNebularkPawnMovement : public UActorComponent, public IQuantumObjectInterface
{
	GENERATED_BODY()
	QGENERATED_BODY(UNebularkPawnMovement)

	UPROPERTY()
	class ANebularkPawn* Pawn;

	QREPLICATE(FCVector3, Velocity)

	virtual void BeginPlay() override;
	virtual void DeterministicTick(const FDeterministicTickInfo& tick) override;
};