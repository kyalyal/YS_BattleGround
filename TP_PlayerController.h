// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TP_PlayerController.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class YS_BATTLEGROUND_API ATP_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:

	ATP_PlayerController();

	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;

	//서버함수
	UFUNCTION(Server,Unreliable)
	void RideInAirplane(class ATP_Airplane* Airplane);

	UFUNCTION(Client,Unreliable)
	void ShowWinnerResult();

	UFUNCTION(Client, Unreliable)
	void ShowDeathResult();

	UFUNCTION(Client, Unreliable)
	void BackToLobby();


protected:

	virtual void BeginPlay() override;


public:



	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated)
	FString NotificationFromServer;


private:

	UPROPERTY()
	TObjectPtr<class ATP_Airplane> Airplane_Ref;

	UPROPERTY()
	TObjectPtr<class ATP_GameState> TP_GameState_Ref;


	//메인위젯 래퍼런스
	UPROPERTY()
	TSubclassOf<UUserWidget> TP_UW_ClientMain_ClassRef;

	UPROPERTY()
	TObjectPtr<class UTP_UW_ClientMain> TP_UW_ClientMain_Ref;


};
