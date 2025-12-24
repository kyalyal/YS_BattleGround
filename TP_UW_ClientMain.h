// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TP_UW_ClientMain.generated.h"

/**
 * 
 */
UCLASS()
class YS_BATTLEGROUND_API UTP_UW_ClientMain : public UUserWidget
{
	GENERATED_BODY()



public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class ATP_PlayerController> TP_PlayerController_Ref;
	

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class ATP_GameState> TP_GameState_Ref;
};
