// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TP_GameState.generated.h"

/**
 * 
 */



UCLASS()
class YS_BATTLEGROUND_API ATP_GameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:

	UPROPERTY()
	bool bDamageAvailable;


	FORCEINLINE int32 GetAliveCount() { return AliveCount; }
	FORCEINLINE void SetAliveCount(int32 NewCount) { AliveCount = NewCount; }

	UPROPERTY()
	int32 AliveCount;
};
