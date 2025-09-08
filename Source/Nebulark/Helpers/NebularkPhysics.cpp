#include "NebularkPhysics.h"

#include "FixedDynamicCollider3dComponent.h"
#include "corium_Physics3d/queries/ShapeCast3D.h"

bool NebularkPhysics::GetFirstNonSelfHit(
	const corium::PhysicsEngine3D& PhysicsEngine3D,
	corium::QueryHitCollection3D& allHits,
	const FCVector3& origin,
	const UFixedDynamicCollider3dComponent* MyCollider,
	corium::QueryHit3D& OutHit
	)
{
	allHits.SortByDistanceTo(origin);
	for (int i = 0; i < allHits.GetCount(); i++)
	{
		bool bSelfHit = MyCollider == GetHitDynamicCollider(PhysicsEngine3D, allHits[i]);
		if (!bSelfHit)
		{
			OutHit = allHits[i];
			return true;
		}
	}
	return false;
}


FVector NebularkPhysics::MoveSafe(const FCVector3& Delta, const FCQuat& NewRotation, bool bSweep, corium::QueryHitCollection3D& OutHit, ETeleportType Teleport)
{
	//translation = vector from beginning to end
	return FVector::ZeroVector;
}

bool NebularkPhysics::LineTrace(
	const corium::PhysicsEngine3D& PhysicsEngine3D,
	const FCVector3& Start,
	const FCVector3& Direction,
	const FCReal& Length,
	const UFixedDynamicCollider3dComponent* MyCollider,
	corium::QueryHit3D& OutHit
	)
{
	auto& allHits = PhysicsEngine3D.RaycastAll(Start, Direction, Length);
	
	return GetFirstNonSelfHit(PhysicsEngine3D, allHits, FCVector3::zero(), MyCollider, OutHit);
}

bool NebularkPhysics::ShapeTrace(
	const corium::PhysicsEngine3D&
	PhysicsEngine3D,
	const FCVector3& Start,
	const FCVector3& Direction,
	const FCReal& Length,
	const UFixedDynamicCollider3dComponent* MyCollider,
	corium::QueryHit3D& OutHit
	)
{
//	PhysicsEngine3D.OverlapShape()
	//auto& allHits = PhysicsEngine3D.ShapeCastAll(Start, Direction, Length);

	//return GetFirstNonSelfHit(PhysicsEngine3D, allHits, FCVector3::zero(), MyCollider, OutHit);
	return false;
};
