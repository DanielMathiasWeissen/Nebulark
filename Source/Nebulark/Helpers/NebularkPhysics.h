#pragma once

#include "CoreMinimal.h"
#include "corium_Physics3d/queries/QueryHit3D.h"

struct FCQuat;
struct FCVector3;

class NEBULARK_API NebularkPhysics
{
	static FVector MoveSafe(const FCVector3& Delta, const FCQuat& NewRotation, bool bSweep, corium::QueryHitCollection3D& OutHit, ETeleportType Teleport);
};
