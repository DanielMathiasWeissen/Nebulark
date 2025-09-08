#include "NebularkPawnMovement.h"

#include "FixedTransformComponent.h"
#include "NebularkPawn.h"

void UNebularkPawnMovement::BeginPlay()
{
	Super::BeginPlay();

	Pawn = Cast<ANebularkPawn>(GetOwner());
}

void UNebularkPawnMovement::DeterministicTick(const FDeterministicTickInfo& tick)
{
	
}

//void UNebularkPawnMovement::InitQState() const
//{
//	
//}
//
//void UNebularkPawnMovement::SetQStatePointer(void*)
//{
//	
//}
//
//FQStateMeta UNebularkPawnMovement::GetQStateMeta() const
//{
//	return FQStateMeta();
//}
