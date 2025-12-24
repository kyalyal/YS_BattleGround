// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TP_ThirdPersonGameMode.generated.h"



UENUM(BlueprintType)
enum class EPlayingState : uint8
{
	Waiting,
	Battle,
	Ceremony,
	End
};


UCLASS(minimalapi)
class ATP_ThirdPersonGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATP_ThirdPersonGameMode();
	
protected:
	virtual void BeginPlay() override;

	virtual void OnPostLogin(AController* NewPlayer) override;


public:

	//프로그래밍 관리
	void PrintString(FString string, float time);

	

private:

	//클라이언트 관리
	void SayToAll(FString Message);

	UFUNCTION()
	void OnCharacterDeath(ATP_PlayerController* PC);


	//타이머
	UFUNCTION()
	void MainTimer();
	
	FTimerHandle MainTimerHandle;

	EPlayingState PlayingState;

	class ATP_GameState* TP_GS;

private:


	TObjectPtr<class ATP_Airplane> Airplane;


	TArray<class ATP_PlayerController*> AlivePC;
	TArray<class ATP_PlayerController*> DeadPC;

	int32 MinimumPlayerCount = 3;
	int32 RemainTimeToStart = 15;
	int32 WaitingTime = 15;
	int32 RemainTimeofCeremony= 10;

};



