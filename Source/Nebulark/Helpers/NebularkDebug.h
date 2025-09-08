#pragma once

#include "CoreMinimal.h"
#include "corium_Physics3d/queries/QueryHit3D.h"

struct FCQuat;
struct FCVector3;

class NEBULARK_API NebularkDebug
{
public:
	static void PrintToScreen(const int id, const FCReal TimeToDisplay, FColor Color, FString DebugMessage);
	static void Sphere(const UWorld* World, const FCVector3& Center, const FCReal Radius, FColor Color, bool bPersistent);
	static void Line(const UWorld* World, const FCVector3& LineStart, const FCVector3& LineEnd, FColor Color, bool bPersistent);
};
