// Fill out your copyright notice in the Description page of Project Settings.


#include "TP_PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "TP_Airplane.h"
#include "TP_GameState.h"
#include "TP_UW_ClientMain.h"
#include "Net/UnrealNetwork.h"
#include "TP_FlyingViewer.h"

ATP_PlayerController::ATP_PlayerController()
{
	
	static ConstructorHelpers::FClassFinder<UUserWidget>ClientMain(TEXT("/Game/KYS/Blueprint/UMG/WBP_ClientMain.WBP_ClientMain_C"));
	if (ClientMain.Succeeded())
	{
		TP_UW_ClientMain_ClassRef = ClientMain.Class;
	}


	bReplicates = true;

}

void ATP_PlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ATP_PlayerController, NotificationFromServer);
}

void ATP_PlayerController::ShowWinnerResult_Implementation()
{
}

void ATP_PlayerController::ShowDeathResult_Implementation()
{
}


//비행기 탑승
void ATP_PlayerController::RideInAirplane_Implementation(ATP_Airplane* Airplane)
{


	if (APawn* ControlledPawn = GetPawn())
	{
		ControlledPawn->Destroy();
	}
	UnPossess();

	//탑승 스폰 파라미터
	FActorSpawnParameters ActorSpawnParam;
	ActorSpawnParam.Owner = this;
	UClass* FlyingViewerRef = ATP_FlyingViewer::StaticClass();
	
	//비행기 스폰 및 탑승
	AActor* SpawnActor = GetWorld()->SpawnActor(FlyingViewerRef, &Airplane->GetActorTransform(), ActorSpawnParam);
	
	//형변환 
	ATP_FlyingViewer* FlyingViewer = Cast<ATP_FlyingViewer>(SpawnActor);
	this->OnPossess(FlyingViewer);

	// 어태치
	FAttachmentTransformRules AttachRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepRelative,true);
	FlyingViewer->AttachToActor(Airplane, AttachRules);
	
		
}

void ATP_PlayerController::BackToLobby_Implementation()
{
}

void ATP_PlayerController::BeginPlay()
{
	Super::BeginPlay();

	AActor* CurrentAirpalne = UGameplayStatics::GetActorOfClass(GetWorld(), ATP_Airplane::StaticClass());
	if (IsValid(CurrentAirpalne))
	{
		Airplane_Ref = StaticCast<ATP_Airplane*>(CurrentAirpalne);
	}

	//인풋모드 마우스 처리
	SetInputMode(FInputModeGameOnly());
	SetShowMouseCursor(false);


	if (HasAuthority()) { }
	else
	{
		AGameStateBase* CurrentGameState = UGameplayStatics::GetGameState(GetWorld());
		if (CurrentGameState)
		{
			//게임스테이트 래퍼런스 받기
			TP_GameState_Ref = StaticCast<ATP_GameState*>(CurrentGameState);

			//클라이언트메인 위젯 래퍼런스 받기
			TP_UW_ClientMain_Ref = CreateWidget<UTP_UW_ClientMain>(this, TP_UW_ClientMain_ClassRef);
			if (TP_UW_ClientMain_Ref)
			{
				//게임스테이트 넘겨주기.
				TP_UW_ClientMain_Ref->TP_GameState_Ref = TP_GameState_Ref;

				//플레이어컨트롤러 넘겨주기.
				TP_UW_ClientMain_Ref->TP_PlayerController_Ref = this;

				//화면 출력
				TP_UW_ClientMain_Ref->AddToViewport();
			}
		}
	}
}

