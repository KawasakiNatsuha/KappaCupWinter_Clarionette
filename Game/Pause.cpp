#include "stdafx.h"
#include "Pause.h"
#include "Player.h"
#include "Game.h"
#include "UI.h"
#include "Enemy.h"
#include "StageSelect.h"

Pause::Pause()
{
	back.Init("Assets/sprite/Pause_back.DDS", 1920.0f, 1080.0f);
	car.Init("Assets/sprite/Pause_car.DDS", 1920.0f, 1080.0f);
	mode[0].Init("Assets/sprite/Pause_mirrerON.DDS", 1920.0f, 1080.0f);
	mode[1].Init("Assets/sprite/Pause_mirrerOFF.DDS", 1920.0f, 1080.0f);
	mirrer[0].Init("Assets/sprite/mirrer.DDS", 1920.0f, 1080.0f);
	mirrer[1].Init("Assets/sprite/mirrer_car.DDS", 1920.0f, 1080.0f);
	player = FindGO<Player>("player");
	game = FindGO<Game>("game");
}

void Pause::Update()
{
	if (player->isPause == false)
	{
		return;
	}
	if (isMirrer == true)
	{
		ui = FindGO<UI>("ui");

		if (g_pad[0]->IsTrigger(enButtonStart))
		{
			player->isWait = false;
			player->isPause = false;
		}

		if (g_pad[0]->IsTrigger(enButtonUp))
		{
			carPosNumber -= 1;
		}

		if (g_pad[0]->IsTrigger(enButtonDown))
		{
			carPosNumber += 1;
		}

		if (carPosNumber < 0)
		{
			carPosNumber = 2;
		}

		if (carPosNumber > 2)
		{
			carPosNumber = 0;
		}

		switch (carPosNumber)
		{
		case 0:
			if (g_pad[0]->IsTrigger(button))
			{
				button = enButtonB;
				player->jumpButton = enButtonB;
				player->dashButton = enButtonA;
				ui->chooseButton = enButtonB;
				ConfigMode = 0;
			}
			carPos = { 0.0f,0.0f,0.0f };
			break;
		case 1:
			if (g_pad[0]->IsTrigger(button))
			{
				button = enButtonA;
				player->jumpButton = enButtonA;
				player->dashButton = enButtonB;
				ui->chooseButton = enButtonA;
				ConfigMode = 1;
			}
			carPos = { 0.0f,-80.0f,0.0f };
			break;
		case 2:
			if (g_pad[0]->IsTrigger(button))
			{
				carPosNumber = 3;
				isMirrer = false;
			}
			carPos = { 0.0f,-160.0f,0.0f };
			break;
		default:
			break;
		}

		mirrer[1].SetPosition(carPos);
		mirrer[1].Update();
		return;
	}

	if (g_pad[0]->IsTrigger(enButtonUp))
	{
		carPosNumber -= 1;
	}

	if (g_pad[0]->IsTrigger(enButtonDown))
	{
		carPosNumber += 1;
	}

	if (carPosNumber < 0)
	{
		carPosNumber = 3;
	}

	if (carPosNumber > 3)
	{
		carPosNumber = 0;
	}

	switch (carPosNumber)
	{
	case 0:
		if (g_pad[0]->IsTrigger(button))
		{
			player->isWait = false;
			player->isPause = false;
		}
		carPos = { 0.0f,0.0f,0.0f };
		break;
	case 1:
		if (g_pad[0]->IsTrigger(button))
		{
			player->isWait = false;
			player->isPause = false;
			game->ReSet();
		}
		carPos = { 0.0f,-115.0f,0.0f };
		break;
	case 2:
		if (g_pad[0]->IsTrigger(button))
		{
			player->isWait = false;
			player->isPause = false;
			game->ReSet();
			NewGO<StageSelect>(0,"stageSelect");
			Enemy* enemy = FindGO<Enemy>("enemy");
			DeleteGO(enemy);
			game->isInGame = false;
			player->isInGame = false;
			DeleteGO(this);
		}
		carPos = { 0.0f,-230.0f,0.0f };
		break;
	case 3:
		if (g_pad[0]->IsTrigger(button))
		{
			carPosNumber = 0;
			isMirrer = true;
		}
		carPos = { 0.0f,-345.0f,0.0f };
		break;
	default:
		break;
	}

	car.SetPosition(carPos);
	car.Update();
}

void Pause::Render(RenderContext& rc)
{
	if (player->isPause == false)
	{
		return;
	}

	back.Draw(rc);
	car.Draw(rc);
	mode[ConfigMode].Draw(rc);
	if (isMirrer == true)
	{
		mirrer[0].Draw(rc);
		mirrer[1].Draw(rc);
	}
}