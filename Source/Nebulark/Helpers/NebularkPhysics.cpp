#include "NebularkPhysics.h"

#include "corium_Physics3d/queries/ShapeCast3D.h"

FVector NebularkPhysics::MoveSafe(const FCVector3& Delta, const FCQuat& NewRotation, bool bSweep, corium::QueryHitCollection3D& OutHit, ETeleportType Teleport)
{
	//translation = vector from beginning to end
	return FVector::ZeroVector;
};