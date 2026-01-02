#include "SDK/BP_PieceChar_classes.hpp"

using namespace SDK;

class cheat_manager {
private:
	UWorld** _UWorld;
	UWorld* gWorld;
	APlayerController* PlayerController;
	ULocalPlayer* LocalPlayer;
	UGameInstance* OwningGameInstance;
	UGameViewportClient* GameViewportClient;
	AGameStateBase* GameState;
	AActor* obj;
	UGameplayStatics* UGStatics;
	UKismetSystemLibrary* KismetSystemLib;
	APawn* MyPlayer;
	ABP_PieceChar_C* BaseClass; //change a class for each game
	UKismetMathLibrary* MathLib;
	int x, y = 0;
	void aimbot();
public:
	void cheat_thread();
};