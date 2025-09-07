#pragma once

#include "CoreMinimal.h"

struct FCQuat;
struct FCVector3;

class NEBULARK_API NebularkMath
{
	FORCEINLINE static FVector ToFVector(const FCVector3& value);
	FORCEINLINE static FQuat ToFQuat(const FCQuat& value);
	FORCEINLINE static FVector ToDirectionFVector(const FCVector3& value);
};
