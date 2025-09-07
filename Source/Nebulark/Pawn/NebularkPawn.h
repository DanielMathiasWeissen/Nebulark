#pragma once

#include "CoreMinimal.h"
#include "DeterministicActor.h"
#include "NebularkPawn.quantum.h"
#include "NebularkPawn.generated.h"

UCLASS()
class NEBULARK_API ANebularkPawn : public ADeterministicActor
{
	GENERATED_BODY()
	QGENERATED_BODY(ANebularkPawn)

	ANebularkPawn();
	ANebularkPawn(const FObjectInitializer& ObjectInitializer);

protected:

	QREPLICATE(bool, bCanTakeDamage)

	virtual void DeterministicTick(const FDeterministicTickInfo& tick) override;
//
	
};