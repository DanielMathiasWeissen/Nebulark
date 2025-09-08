#pragma once

#include "CoreMinimal.h"

struct FCQuat;
struct FCVector3;

class NEBULARK_API NebularkMath
{
public:
	static FVector ToFVector(const FCVector3& value);
	static FQuat ToFQuat(const FCQuat& value);
	static FVector ToDirectionFVector(const FCVector3& value);
};
