// Fill out your copyright notice in the Description page of Project Settings.


#include "NebularkPlayerSpawner.h"

#include "SerializationHelper.h"
#include "JsonObjectConverter.h"
#include "QuantumGameInstance.h"
#include "NebularkPawn.h"


void UNebularkPlayerSpawner::OnPlayerAdded(ExitGames::Common::JArray<nByte>* data, int playerIndex)
{
	// decode player data
	FString json = SerializationHelper::JArrayToFString(*data);
	FRuntimePlayer runtimePlayer;
	
	if (FJsonObjectConverter::JsonObjectStringToUStruct(json, &runtimePlayer, 0, 0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Received RuntimePlayer: %s %d %f"), *runtimePlayer.Nick, runtimePlayer.Age, runtimePlayer.Test.asFloat());
	}

	UQuantumGameInstance* GameInstance = GetWorld()->GetGameInstance<UQuantumGameInstance>();

	auto playerObject = GameInstance->GetGame()->SpawnActor(PlayerClass.Get());

	if (ANebularkPawn* NebularkPawn = Cast<ANebularkPawn>(playerObject))
	{
		NebularkPawn->Transform->QState->Value.position = FCVector3(0, playerIndex * 4, 0);
		NebularkPawn->QState->Player = playerIndex;
		NebularkPawn->InitPawn();
	}
}

void UNebularkPlayerSpawner::AddPlayer() const
{
	FString json;
	if (FJsonObjectConverter::UStructToJsonObjectString(PlayerData, json))
	{
		auto data = SerializationHelper::FStringToJArray(json);
		UQuantumGameInstance* GameInstance = GetWorld()->GetGameInstance<UQuantumGameInstance>();

		GameInstance->AddLocalPlayerData(0, data);
	}
}

void UNebularkPlayerSpawner::StartQuantum(FString roomName)
{
	FString json;
	if (FJsonObjectConverter::UStructToJsonObjectString(RuntimeConfig, json))
	{
		auto data = SerializationHelper::FStringToJArray(json);
		UQuantumGameInstance* GameInstance = GetWorld()->GetGameInstance<UQuantumGameInstance>();

		GameInstance->JoinAndStart(roomName, data);
	}
}

void UNebularkPlayerSpawner::OnInit(ExitGames::Common::JArray<nByte>& runtimeConfigData)
{
	// decoding FRuntimeConfig
	FString json = SerializationHelper::JArrayToFString(runtimeConfigData);
	FRuntimeConfig runtimeConfig;
	if (FJsonObjectConverter::JsonObjectStringToUStruct(json, &runtimeConfig, 0, 0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Received RuntimeConfig: seed: %d number: %f"), runtimeConfig.RNGSeed, runtimeConfig.Number.asFloat());
	}
	AddPlayer();
}
