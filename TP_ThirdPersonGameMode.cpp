// Copyright Epic Games, Inc. All Rights Reserved.

#include "TP_ThirdPersonGameMode.h"
#include "TP_ThirdPersonCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "TP_Airplane.h"
#include "TP_PlayerController.h"
#include "TP_GameState.h"


void ATP_ThirdPersonGameMode::PrintString(FString string, float time)
{
	GEngine->AddOnScreenDebugMessage(-1, time, FColor::Green, string);
}


ATP_ThirdPersonGameMode::ATP_ThirdPersonGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/CppKYS/BP_TP_ThirdPersonCharacter.BP_TP_ThirdPersonCharacter_C"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

	static ConstructorHelpers::FClassFinder<ATP_PlayerController> MyController(TEXT("/Script/YS_BattleGround.TP_PlayerController"));
	if (MyController.Succeeded())
	{
		PlayerControllerClass = MyController.Class;
	}

	static ConstructorHelpers::FClassFinder<ATP_GameState> MyGameState(TEXT("/Script/YS_BattleGround.TP_GameState"));
	if (MyGameState.Succeeded())
	{
		GameStateClass = MyGameState.Class;
	}

}


void ATP_ThirdPersonGameMode::BeginPlay()
{
	Super::BeginPlay();


	//월드에서 비행기 가져오기
	TObjectPtr<AActor> L_Airplane = UGameplayStatics::GetActorOfClass(GetWorld(), ATP_Airplane::StaticClass());
	if (IsValid(L_Airplane))
	{
		Airplane = StaticCast<ATP_Airplane*>(L_Airplane);

		//메인 타이머 시작
		GetWorld()->GetTimerManager().SetTimer(MainTimerHandle, [this]() { MainTimer(); }, 1.f, true);

	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("No Airplane"));
	}

	TP_GS = Cast<ATP_GameState>(UGameplayStatics::GetGameState(GetWorld()));

}

void ATP_ThirdPersonGameMode::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);
	
	ATP_PlayerController* CurrentPC = StaticCast<ATP_PlayerController*>(NewPlayer);
	if (IsValid(CurrentPC))
	{
		if (PlayingState == EPlayingState::Waiting)
		{
			AlivePC.Add(CurrentPC);
			CurrentPC->NotificationFromServer = TEXT("Hello!!");
		}
		else
		{
			CurrentPC->Destroy();
		}
	}

}


void ATP_ThirdPersonGameMode::SayToAll(FString Message)
{
	for (ATP_PlayerController* PC : AlivePC)
	{
		PC->NotificationFromServer = Message;
	}

	for (ATP_PlayerController* PC : DeadPC)
	{
		PC->NotificationFromServer = Message;
	}
}

void ATP_ThirdPersonGameMode::OnCharacterDeath(ATP_PlayerController* PC)
{
	//사망 화면 보여주기
	PC->ShowDeathResult();

	//죽으면 살아있는 목록에서 제거후 죽은목록 추가
	AlivePC.Remove(PC);
	DeadPC.Add(PC);
}



//메인 타이머 흐름
void ATP_ThirdPersonGameMode::MainTimer()
{
	PrintString("Timer..", 0.5f);

	switch (PlayingState)
	{
	case EPlayingState::Waiting:

		//플레이어 수 충족
		if (AlivePC.Num() >= MinimumPlayerCount)
		{
			GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Yellow, TEXT("Welcome User"));

			//충족 후 대기시간 흐르기
			RemainTimeToStart -= 1;


			//대기시간 충족후
			if (RemainTimeToStart <= 0)
			{
				PlayingState = EPlayingState::Battle;

				//대기시엔 데미지 안들어가게끔
				TP_GS->bDamageAvailable = true;


				//메세지 날리기
				SayToAll(TEXT("GameStart"));


				//비행기 태우기
				for (ATP_PlayerController* PC : AlivePC)
				{
					if (IsValid(PC))
					{
						PC->RideInAirplane(Airplane);
					}
				}

				//시작했다고 알려주기
				Airplane->bStarted = true;

				//메세지 지우기
				FTimerHandle TimerHandle;
				GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]() {SayToAll(""); }, 5.f, false);
			}
			else
			{
				FString TimerMassage = (TEXT("전투시작 까지") + FString::FromInt(RemainTimeToStart));
				SayToAll(TimerMassage);
			}

		}
		else
		{
			//충족 안되면 다시 초기화
			RemainTimeToStart = WaitingTime;
			

			SayToAll(TEXT("Waiting Player"));
			GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Yellow, TEXT("Waiting User"));
		}


		break;
	case EPlayingState::Battle:

		//살아있는 생존자 수 게임스테이트에 넘기기
		TP_GS->SetAliveCount(AlivePC.Num());

		//한명만 살아남았다면 위너화면 보여주기
		if (TP_GS->GetAliveCount() <= 1)
		{
			AlivePC[0]->ShowWinnerResult();
			PlayingState = EPlayingState::Ceremony;
		}
		

		break;
	case EPlayingState::Ceremony:

		RemainTimeofCeremony = RemainTimeofCeremony - 1;
		if (RemainTimeofCeremony <= 0)
		{
			GetWorld()->GetTimerManager().ClearTimer(MainTimerHandle);

			for (ATP_PlayerController* PC : AlivePC)
			{
				PC->BackToLobby();
			}

			for (ATP_PlayerController* PC : DeadPC)
			{
				PC->BackToLobby();
			}


			//서버 초기화하기
			FString CurrentLevelName = GetWorld()->GetCurrentLevel()->GetOutermost()->GetName();
			FString LevelNameToOpen = "/Game/Maps/" + CurrentLevelName;

			FString Options = TEXT("?listen");

			UGameplayStatics::OpenLevel(GetWorld(), FName(*LevelNameToOpen), true, Options);

		}
		else
		{
			SayToAll(FString::FromInt(RemainTimeofCeremony) + "Later go to Lobby");
		}

		break;
	case EPlayingState::End:
		break;
	default:
		break;
	}

}
