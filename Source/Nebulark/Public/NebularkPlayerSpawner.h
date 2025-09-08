// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DeterministicActorComponent.h"
#include "DeterministicActor.h"
#include "NebularkPlayerSpawner.quantum.h"
#include "NebularkPlayerSpawner.generated.h"


USTRUCT(BlueprintType)
struct NEBULARK_API FRuntimePlayer
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	FCReal Test;

	UPROPERTY(EditAnywhere)
	int Age;

	UPROPERTY(EditAnywhere)
	FString Nick;
};

USTRUCT(BlueprintType)
struct NEBULARK_API FSpawnPoint
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	FCVector3 Position;

	UPROPERTY(EditAnywhere)
	FCVector3 Rotation;
};

USTRUCT(BlueprintType)
struct NEBULARK_API FRuntimeConfig
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	FCReal Number;

	UPROPERTY(EditAnywhere)
	int RNGSeed;
};

UCLASS(BlueprintType, meta = (BlueprintSpawnableComponent))
class NEBULARK_API UNebularkPlayerSpawner : public UDeterministicActorComponent
{
	GENERATED_BODY()
	QGENERATED_BODY(UNebularkPlayerSpawner)

public:

	QPROPERTY()
	int PlayerPrototype;

	UPROPERTY(EditAnywhere, Category = "PlayerData")
	TSubclassOf<ADeterministicActor> PlayerClass;

	UPROPERTY(EditAnywhere, Category = "PlayerData")
	TArray<FSpawnPoint> SpawnPoints;

	UPROPERTY(EditAnywhere, Category = "PlayerData")
	FRuntimePlayer PlayerData;

	UPROPERTY(EditAnywhere, Category = "Game Data")
	FRuntimeConfig RuntimeConfig;

	UFUNCTION(BlueprintCallable, Category = "CoriumRunner")
	void StartQuantum(FString roomName);
	void AddPlayer() const;
	virtual void OnPlayerAdded(ExitGames::Common::JArray<nByte>* data, int playerIndex) override;
	virtual void OnInit(ExitGames::Common::JArray<nByte>& runtimeConfigData) override;
};
