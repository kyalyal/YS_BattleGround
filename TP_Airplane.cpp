// Fill out your copyright notice in the Description page of Project Settings.


#include "TP_Airplane.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ATP_Airplane::ATP_Airplane()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATP_Airplane::BeginPlay()
{
	Super::BeginPlay();

	
	
}

// Called every frame
void ATP_Airplane::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ATP_Airplane::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

