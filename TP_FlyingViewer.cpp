#include "TP_FlyingViewer.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputSubsystemInterface.h"

// Sets default values
ATP_FlyingViewer::ATP_FlyingViewer()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	//ConstructorHelpers::FObjectFinder<UInputMappingContext> IMC(TEXT("/Game/ThirdPerson/Input/IMC_Default.IMC_Default"));
	//if (IMC.Succeeded())
	//{
	//	DefaultMappingContext = IMC.Object;  // 문제가 발생한 부분
	//}

	// Load InputAction for Look
	ConstructorHelpers::FObjectFinder<UInputAction> IA_Look(TEXT("/Game/ThirdPerson/Input/Actions/IA_Look.IA_Look"));
	if (IA_Look.Succeeded())
	{
		LookAction = IA_Look.Object;
	}
}

// Called when the game starts or when spawned
void ATP_FlyingViewer::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ATP_FlyingViewer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ATP_FlyingViewer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{ 

	// Add Input Mapping Context to Enhanced Input Subsystem
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);  // Add the mapping context at priority 0
		}
	}

	// Bind the Look action using Enhanced Input Component
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATP_FlyingViewer::Look);
	}
}

// Handle Look action
void ATP_FlyingViewer::Look(const FInputActionValue& Value)
{
	// Get input value as a FVector2D (look direction)
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// Apply yaw and pitch to the controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}
