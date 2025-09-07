#include "NebularkMath.h"

#include "QuantumGameInstance.h"

FVector NebularkMath::ToFVector(const FCVector3& value)
{
	const auto CoriumSettings = GetDefault<UCoriumSettings>();
	return FVector(value.x.asDouble(), value.y.asDouble(), value.z.asDouble()) * CoriumSettings->BakeViewScale;
}

FQuat NebularkMath::ToFQuat(const FCQuat& value)
{
	return FQuat(value.x.asDouble(), value.y.asDouble(), value.z.asDouble(), value.w.asDouble());
}

FVector NebularkMath::ToDirectionFVector(const FCVector3& value)
{
	return FVector(value.x.asDouble(), value.y.asDouble(), value.z.asDouble());
}
