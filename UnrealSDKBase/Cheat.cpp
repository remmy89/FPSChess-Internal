#include "pch.h"

void cheat_manager::cheat_thread()
{
	auto& io = ImGui::GetIO();

	gWorld = UWorld::GetWorld();
	if (!gWorld) return;

	OwningGameInstance = gWorld->OwningGameInstance;
	if (!OwningGameInstance) return;

	LocalPlayer = OwningGameInstance->LocalPlayers[0];
	if (!LocalPlayer) return;

	GameViewportClient = LocalPlayer->ViewportClient;
	if (!GameViewportClient) return;

	PlayerController = LocalPlayer->PlayerController;
	if (!PlayerController) return;

	PlayerController->GetViewportSize(&x, &y);

	MyPlayer = PlayerController->K2_GetPawn();
	if (!MyPlayer) return;

	// Toggle noclip when the bound key is pressed
	if (GetAsyncKeyState(cfg->noclip_key) & 1)
		cfg->noclip = !cfg->noclip;

	if (MyPlayer->IsA(ABP_PieceChar_C::StaticClass()))
	{
		auto MyChar = (ABP_PieceChar_C*)MyPlayer;

		if (cfg->god_mode)
			MyChar->Health = MyChar->MaxHealth;

		if (cfg->rapid_fire)
			MyChar->ShootDelay = 0.001f;
		else
		{
			auto DefaultChar = ABP_PieceChar_C::GetDefaultObj();
			if (DefaultChar && MyChar->ShootDelay == 0.001f)
				MyChar->ShootDelay = DefaultChar->ShootDelay;
		}

		if (cfg->one_hit_kill)
			MyChar->ShootDamage = 1000.0f;
		else
		{
			auto DefaultChar = ABP_PieceChar_C::GetDefaultObj();
			if (DefaultChar && MyChar->ShootDamage == 1000.0f)
				MyChar->ShootDamage = DefaultChar->ShootDamage;
		}

		if (cfg->remove_spread)
			MyChar->Accuracy = 1.0f;
		else
		{
			auto DefaultChar = ABP_PieceChar_C::GetDefaultObj();
			if (DefaultChar && MyChar->Accuracy == 1.0f)
				MyChar->Accuracy = DefaultChar->Accuracy;
		}

		if (cfg->penetration)
			MyChar->BulletStrength = 1000.0f;
		else
		{
			auto DefaultChar = ABP_PieceChar_C::GetDefaultObj();
			if (DefaultChar && MyChar->BulletStrength == 1000.0f)
				MyChar->BulletStrength = DefaultChar->BulletStrength;
		}

		if (cfg->no_cooldown)
		{
			MyChar->MainAbilityCooldown = 0.0f;
			MyChar->MovementAbilityCooldown = 0.0f;
		}

		if (cfg->disable_vfx)
		{
			if (MyChar->TrailVFX) MyChar->TrailVFX = nullptr;
			if (MyChar->FireVFX) MyChar->FireVFX = nullptr;
		}
		else
		{
			auto DefaultChar = ABP_PieceChar_C::GetDefaultObj();
			if (DefaultChar)
			{
				if (!MyChar->TrailVFX) MyChar->TrailVFX = DefaultChar->TrailVFX;
				if (!MyChar->FireVFX) MyChar->FireVFX = DefaultChar->FireVFX;
			}
		}

		if (cfg->remove_arrow_drop)
		{
			if (MyPlayer->IsA(ABP_KnightChar_C::StaticClass()))
			{
				auto Knight = (ABP_KnightChar_C*)MyPlayer;
				Knight->MinimumArrowPullTime = 0.01f;
			}
			else
			{
				// Restore default if we switch characters or disable the cheat? 
				// Since we are in a loop, we can't easily restore unless we track state.
				// But for now, let's just set it when enabled.
			}

			TArray<AActor*> Arrows;
			UGStatics->GetAllActorsOfClass(gWorld, ABP_Arrow_C::StaticClass(), &Arrows);
			for (int i = 0; i < Arrows.Num(); i++)
			{
				if (Arrows.IsValidIndex(i) && Arrows[i])
				{
					auto Arrow = (ABP_Arrow_C*)Arrows[i];
					auto ProjectileMovement = (UProjectileMovementComponent*)Arrow->GetComponentByClass(UProjectileMovementComponent::StaticClass());
					if (ProjectileMovement)
					{
						ProjectileMovement->ProjectileGravityScale = 0.0f;
						ProjectileMovement->InitialSpeed = 5000.0f;
						ProjectileMovement->MaxSpeed = 5000.0f;
					}
				}
			}

			TArray<AActor*> LArrows;
			UGStatics->GetAllActorsOfClass(gWorld, ABP_L_Arrow_C::StaticClass(), &LArrows);
			for (int i = 0; i < LArrows.Num(); i++)
			{
				if (LArrows.IsValidIndex(i) && LArrows[i])
				{
					auto Arrow = (ABP_L_Arrow_C*)LArrows[i];
					auto ProjectileMovement = (UProjectileMovementComponent*)Arrow->GetComponentByClass(UProjectileMovementComponent::StaticClass());
					if (ProjectileMovement)
					{
						ProjectileMovement->ProjectileGravityScale = 0.0f;
						ProjectileMovement->InitialSpeed = 5000.0f;
						ProjectileMovement->MaxSpeed = 5000.0f;
					}
				}
			}
		}
		else
		{
			if (MyPlayer->IsA(ABP_KnightChar_C::StaticClass()))
			{
				auto Knight = (ABP_KnightChar_C*)MyPlayer;
				auto DefaultKnight = ABP_KnightChar_C::GetDefaultObj();
				if (DefaultKnight && Knight->MinimumArrowPullTime == 0.01f)
					Knight->MinimumArrowPullTime = DefaultKnight->MinimumArrowPullTime;
			}
		}

		if (cfg->infinite_jump)
			MyChar->JumpMaxCount = 1000;
		else
			MyChar->JumpMaxCount = 1;

		if (cfg->invisibility)
			MyChar->SetActorHiddenInGame(true);
		else
			MyChar->SetActorHiddenInGame(false);

		if (MyChar->CharacterMovement)
		{
			if (cfg->speed_hack)
				MyChar->CharacterMovement->MaxWalkSpeed = cfg->speed_value;
			else
				MyChar->CharacterMovement->MaxWalkSpeed = MyChar->DefaultWalkSpeed;

			if (cfg->noclip)
			{
				MyChar->CharacterMovement->SetMovementMode(EMovementMode::MOVE_Flying, 0);
				MyChar->CharacterMovement->MaxFlySpeed = cfg->noclip_speed;
			}
			else if (MyChar->CharacterMovement->MovementMode == EMovementMode::MOVE_Flying)
				MyChar->CharacterMovement->SetMovementMode(EMovementMode::MOVE_Walking, 0);
		}
	}

	if (MyPlayer->IsA(ABP_Player_C::StaticClass()))
	{
		auto ChessPlayer = (ABP_Player_C*)MyPlayer;

		bool bIsReplaying = false;
		if (gWorld->GameState && gWorld->GameState->IsA(AFPSChessGameState_C::StaticClass()))
		{
			auto GameState = (AFPSChessGameState_C*)gWorld->GameState;
			if (GameState->KillcamSystem && GameState->KillcamSystem->Playing)
			{
				bIsReplaying = true;
			}
		}

		if (!bIsReplaying && cfg->every_move_valid && ChessPlayer->SelectedPiece && ChessPlayer->chessboard)
		{
			if (ChessPlayer->ValidMoves.Num() < 64)
			{
				for (int i = 0; i < 8; i++)
				{
					for (int j = 0; j < 8; j++)
					{
						FVector2D idx;
						idx.X = (float)i;
						idx.Y = (float)j;

						ABP_Square_C* outSquare = nullptr;
						bool outLocked = false;

						ChessPlayer->AddSquareToValidMovesFromIndex(idx, &outSquare, &outLocked);
					}
				}
			}
		}
	}

	TArray<AActor*> Player;

	UGStatics = (SDK::UGameplayStatics*)SDK::UGameplayStatics::StaticClass();
	if (!UGStatics) return;

	if (cfg->disable_vfx)
	{
		TArray<AActor*> Decals;
		UGStatics->GetAllActorsOfClass(gWorld, ADecalActor::StaticClass(), &Decals);
		for (int i = 0; i < Decals.Num(); i++)
		{
			if (Decals.IsValidIndex(i) && Decals[i])
				Decals[i]->SetActorHiddenInGame(true);
		}

		TArray<AActor*> Emitters;
		UGStatics->GetAllActorsOfClass(gWorld, AEmitter::StaticClass(), &Emitters);
		for (int i = 0; i < Emitters.Num(); i++)
		{
			if (Emitters.IsValidIndex(i) && Emitters[i])
				Emitters[i]->SetActorHiddenInGame(true);
		}

		TArray<AActor*> NiagaraActors;
		UGStatics->GetAllActorsOfClass(gWorld, ANiagaraActor::StaticClass(), &NiagaraActors);
		for (int i = 0; i < NiagaraActors.Num(); i++)
		{
			if (NiagaraActors.IsValidIndex(i) && NiagaraActors[i])
				NiagaraActors[i]->SetActorHiddenInGame(true);
		}
	}

	//some games GetAllActorOfClass is STATIC_GetAllActorsOfClass
	UGStatics->GetAllActorsOfClass(gWorld, ABP_PieceChar_C::StaticClass(), &Player);

	//class to math operations
	MathLib = (UKismetMathLibrary*)UKismetMathLibrary::StaticClass();
	if (!MathLib) return;

	float closest_dist = FLT_MAX;
	AActor* best_target = nullptr;
	FVector best_target_loc;

	for (int i = 0; i < Player.Num(); i++)
	{
		if (!Player.IsValidIndex(i)) continue;

		obj = Player[i];
		if (!obj) continue;
		if (obj == MyPlayer) continue;
		BaseClass = (ABP_PieceChar_C*)obj;
		if (!BaseClass) continue;

		// Team check for aimbot
		bool is_enemy = false;
		if (MyPlayer && MyPlayer->IsA(ABP_PieceChar_C::StaticClass())) {
			is_enemy = BaseClass->Black != ((ABP_PieceChar_C*)MyPlayer)->Black;
		}

		//check if is dead

		if (BaseClass->Dead)
			continue;

		if (is_enemy)
		{
			auto DefaultChar = (ABP_PieceChar_C*)BaseClass->Class->ClassDefaultObject;
			if (DefaultChar)
			{
				// Block Shoot
				if (cfg->block_shoot)
				{
					BaseClass->ShootDelay = 10000.0f;
					BaseClass->ShootDamage = 0.0f;
				}
				else
				{
					if (BaseClass->ShootDelay == 10000.0f) BaseClass->ShootDelay = DefaultChar->ShootDelay;
					if (BaseClass->ShootDamage == 0.0f) BaseClass->ShootDamage = DefaultChar->ShootDamage;
				}

				// Block Move
				if (cfg->block_move)
				{
					if (BaseClass->CharacterMovement)
						BaseClass->CharacterMovement->MaxWalkSpeed = 0.0f;
				}
				else
				{
					if (BaseClass->CharacterMovement && BaseClass->CharacterMovement->MaxWalkSpeed == 0.0f)
						BaseClass->CharacterMovement->MaxWalkSpeed = BaseClass->DefaultWalkSpeed;
				}

				// Block Abilities
				if (cfg->block_abilities)
				{
					BaseClass->MainAbilityCooldown = 10000.0f;
					BaseClass->MovementAbilityCooldown = 10000.0f;
				}
				else
				{
					if (BaseClass->MainAbilityCooldown == 10000.0f) BaseClass->MainAbilityCooldown = DefaultChar->MainAbilityCooldown;
					if (BaseClass->MovementAbilityCooldown == 10000.0f) BaseClass->MovementAbilityCooldown = DefaultChar->MovementAbilityCooldown;
				}

				// Disable AI
				if (BaseClass->Controller && BaseClass->Controller->IsA(AAIController::StaticClass()))
				{
					auto AIController = (AAIController*)BaseClass->Controller;
					if (AIController->BrainComponent)
					{
						if (cfg->disable_ai)
						{
							if (AIController->BrainComponent->IsRunning())
								AIController->BrainComponent->StopLogic(L"Cheat Disable");
						}
						else
						{
							if (!AIController->BrainComponent->IsRunning())
								AIController->BrainComponent->RestartLogic();
						}
					}
				}
			}
		}

		FVector Location = BaseClass->K2_GetActorLocation();

		if (PlayerController)
			PlayerController->FOV(cfg->fov_changer ? cfg->fov_value : 90); //Simple fov changer

		// auto PlayerName = BaseClass->PlayerState->PlayerNamePrivate;
		bool IsVisible = PlayerController->LineOfSightTo(obj, { 0,0,0 }, false); //visible check

		if (cfg->box || cfg->names)
		{
			FVector Origin, BoxExtent;
			if (BaseClass->CapsuleComponent)
			{
				float Radius, HalfHeight;
				BaseClass->CapsuleComponent->GetScaledCapsuleSize(&Radius, &HalfHeight);
				BoxExtent = FVector(Radius, Radius, HalfHeight);
				Origin = BaseClass->K2_GetActorLocation();
			}
			else
			{
				BaseClass->GetActorBounds(false, &Origin, &BoxExtent, false);
			}

			FVector Top = Origin;
			Top.Z += BoxExtent.Z;

			FVector Bottom = Origin;
			Bottom.Z -= BoxExtent.Z;

			FVector2D TopScreen, BottomScreen;
			if (PlayerController->ProjectWorldLocationToScreen(Top, &TopScreen, false) && PlayerController->ProjectWorldLocationToScreen(Bottom, &BottomScreen, false))
			{
				if (cfg->box)
				{
					float Height = abs(BottomScreen.Y - TopScreen.Y);
					float Width = Height * ((BoxExtent.X > BoxExtent.Y ? BoxExtent.X : BoxExtent.Y) / BoxExtent.Z);

					ImColor boxColor = IsVisible
						? ImColor(cfg->esp_color_visible[0], cfg->esp_color_visible[1], cfg->esp_color_visible[2], cfg->esp_color_visible[3])
						: ImColor(cfg->esp_color_invisible[0], cfg->esp_color_invisible[1], cfg->esp_color_invisible[2], cfg->esp_color_invisible[3]);
					draw->DrawBox(TopScreen.X - (Width / 2), TopScreen.Y, Width, Height, boxColor, 1.0f);
				}

				if (cfg->names)
				{
					if (BaseClass->PlayerState)
					{
						FString name = BaseClass->PlayerState->GetPlayerName();
						if (name.IsValid())
						{
							std::string s_name = name.ToString();
							ImVec2 textSize = ImGui::CalcTextSize(s_name.c_str());
							ImGui::GetOverlayDrawList()->AddText(ImVec2(TopScreen.X - (textSize.x / 2), TopScreen.Y - 20.0f), ImColor(255, 255, 255), s_name.c_str());
						}
					}
				}
			}
		}

		//example how to draw without bones in relative location
		FVector2D Screen;
		if (PlayerController->ProjectWorldLocationToScreen(Location, &Screen, false))
		{
			ImVec2 Pos(Screen.X, Screen.Y);

			if (cfg->lines)
				ImGui::GetOverlayDrawList()->AddLine(ImVec2(static_cast<float>(io.DisplaySize.x / 2), static_cast<float>(io.DisplaySize.y)), Pos, ImColor(255, 255, 255), 0.7);
		}

		if (cfg->aimbot && is_enemy && !BaseClass->Dead)
		{
			FVector HeadLoc;
			if (BaseClass->HeadHitbox)
				HeadLoc = BaseClass->HeadHitbox->K2_GetComponentLocation();
			else
				HeadLoc = BaseClass->K2_GetActorLocation();

			FVector2D ScreenPos;
			if (PlayerController->ProjectWorldLocationToScreen(HeadLoc, &ScreenPos, false))
			{
				float dist = MathLib->Distance2D({ (float)x / 2, (float)y / 2 }, ScreenPos);

				if (dist < cfg->aimbot_fov * 5 && dist < closest_dist)
				{
					if (!cfg->aimbot_vis_check || IsVisible)
					{
						closest_dist = dist;
						best_target = obj;
						best_target_loc = HeadLoc;
					}
				}
			}
		}
	}

	if (cfg->aimbot && best_target && (GetAsyncKeyState(cfg->aimbot_key) & 0x8000))
	{
		FRotator CurrentRot = PlayerController->GetControlRotation();
		FRotator TargetRot = MathLib->FindLookAtRotation(PlayerController->PlayerCameraManager->GetCameraLocation(), best_target_loc);

		if (cfg->aimbot_smooth)
		{
			TargetRot = MathLib->RInterpTo(CurrentRot, TargetRot, ImGui::GetIO().DeltaTime, cfg->aimbot_smooth_speed);
		}

		PlayerController->SetControlRotation(TargetRot);
	}
}


