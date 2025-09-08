#include "NebularkDebug.h"

#include "NebularkMath.h"
#include "QuantumGameInstance.h"

void NebularkDebug::PrintToScreen(const int id, const FCReal TimeToDisplay, FColor Color, FString DebugMessage)
{
	GEngine->AddOnScreenDebugMessage(id, TimeToDisplay.asDouble(), Color, DebugMessage);
}

void NebularkDebug::Sphere(const UWorld* World, const FCVector3& Center, const FCReal Radius, FColor Color, bool bPersistent)
{
	FVector UnrealCenter = NebularkMath::ToFVector(Center);
	const auto CoriumSettings = GetDefault<UCoriumSettings>();
	if (World) DrawDebugSphere(World, UnrealCenter, Radius.asDouble() * CoriumSettings->BakeViewScale, 16, Color, bPersistent);
}

void NebularkDebug::Line(const UWorld* World, const FCVector3& LineStart, const FCVector3& LineEnd, FColor Color, bool bPersistent)
{
	FVector UnrealLineStart = NebularkMath::ToFVector(LineStart);
	FVector UnrealLineEnd = NebularkMath::ToFVector(LineEnd);
	if (World) DrawDebugLine(World, UnrealLineStart, UnrealLineEnd, Color, bPersistent);
}
