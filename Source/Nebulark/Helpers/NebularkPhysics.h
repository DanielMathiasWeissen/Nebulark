#pragma once

#include "CoreMinimal.h"
#include "FixedDynamicCollider3dComponent.h"
#include "corium_Physics3d/queries/QueryHit3D.h"

struct FCQuat;
struct FCVector3;

class NEBULARK_API NebularkPhysics
{
private:
	static bool GetFirstNonSelfHit(const corium::PhysicsEngine3D& PhysicsEngine3D, corium::QueryHitCollection3D& allHits, const FCVector3& origin, const UFixedDynamicCollider3dComponent* MyCollider, corium::QueryHit3D& OutHit);
public:
	static FVector MoveSafe(const FCVector3& Delta, const FCQuat& NewRotation, bool bSweep, corium::QueryHitCollection3D& OutHit, ETeleportType Teleport);
	static bool LineTrace(const corium::PhysicsEngine3D& PhysicsEngine3D, const FCVector3& Start, const FCVector3& Direction, const FCReal& Length, const UFixedDynamicCollider3dComponent* MyCollider,corium::QueryHit3D& OutHit);
	static bool ShapeTrace(const corium::PhysicsEngine3D& PhysicsEngine3D, const FCVector3& Start, const FCVector3& Direction, const FCReal& Length, const UFixedDynamicCollider3dComponent* MyCollider,corium::QueryHit3D& OutHit);
}; 
