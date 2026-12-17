#include "stdafx.h"
#include "Result.h"
#include "UI.h"
#include "Game.h"
#include "FaseTime.h"
#include "Player.h"
#include "StageSelect.h"

Result::Result()
{
	back[0].Init("Assets/sprite/black.DDS", 1920.0f, 1080.0f);
	back[1].Init("Assets/sprite/right.DDS", 1920.0f, 1080.0f);
	back[2].Init("Assets/sprite/left.DDS", 1920.0f, 1080.0f);
	back[3].Init("Assets/sprite/up.DDS", 1920.0f, 1080.0f);
	sentence.Init("Assets/sprite/sentence1.DDS", 1920.0f, 1080.0f);
	next.Init("Assets/sprite/sentence2.DDS", 1920.0f, 1080.0f);

	for (int i = 0;i < 2;i++)
	{
		turnUI[i][0].Init("Assets/sprite/0.DDS", 74.0f, 91.0f);
		turnUI[i][1].Init("Assets/sprite/1.DDS", 74.0f, 91.0f);
		turnUI[i][2].Init("Assets/sprite/2.DDS", 74.0f, 91.0f);
		turnUI[i][3].Init("Assets/sprite/3.DDS", 74.0f, 91.0f);
		turnUI[i][4].Init("Assets/sprite/4.DDS", 74.0f, 91.0f);
		turnUI[i][5].Init("Assets/sprite/5.DDS", 74.0f, 91.0f);
		turnUI[i][6].Init("Assets/sprite/6.DDS", 74.0f, 91.0f);
		turnUI[i][7].Init("Assets/sprite/7.DDS", 74.0f, 91.0f);
		turnUI[i][8].Init("Assets/sprite/8.DDS", 74.0f, 91.0f);
		turnUI[i][9].Init("Assets/sprite/9.DDS", 74.0f, 91.0f);
	}

	position[0].x = 1000.0f;
	position[1].x = -1000.0f;

	back[1].SetPosition(position[0]);
	back[2].SetPosition(position[1]);

	back[1].Update();
	back[2].Update();

	game = FindGO<Game>("game");
	game->IsPlaySound(101);

	faseTime = FindGO<FaseTime>("faseTime");

	//経過ターンの桁を求める
	int count = faseTime->TurnCount;
	if (count >= 100)
	{
		count = 99;
	}
	if (count < 10)
	{
		phaseCount_keta = 1;
	}
	if (count >= 10)
	{
		phaseCount_keta = 2;
	}

	if (phaseCount_keta == 2)
	{
		counts[0] = (count / 10) % 10;
	}
	counts[1] = count % 10;

	Vector3 pos = { 0.0f,-50.0f,0.0f };
	turnUI[0][counts[0]].SetPosition(pos);
	turnUI[1][counts[1]].SetPosition(pos);
	turnUI[0][counts[0]].Update();
	turnUI[1][counts[1]].Update();
}

void Result::Update()
{
	if (isMoveFinish == false)
	{
		Move();
	}

	if (PorM == true)
	{
		coler += 0.05f;
	}
	else
	{
		coler -= 0.05f;
	}

	if (coler <= 0.0f)
	{
		PorM = true;
	}
	if (coler >= 1.0f)
	{
		PorM = false;
	}

	next.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, coler));
	next.Update();

	if (isMoveFinish == true)
	{
		if (g_pad[0]->IsPressAnyKey())
		{
			Player* player = FindGO<Player>("player");
			game->isInGame = false;
			player->isInGame = false;
			game->ReSet();
			NewGO<StageSelect>(0, "stageSelect");
			DeleteGO(this);
		}
	}
}

void Result::Render(RenderContext& rc)
{
	for (int i = 0;i < 3;i++)
	{
		back[i].Draw(rc);
	}
	if (isMoveFinish == true)
	{
		sentence.Draw(rc);
		next.Draw(rc);

		//経過ターン表示
		if (phaseCount_keta == 2)
		{
			turnUI[1][counts[0]].Draw(rc);
		}
		turnUI[0][counts[1]].Draw(rc);
	}
}

void Result::Move()
{
	position[0].x -= 1500.0f * g_gameTime->GetFrameDeltaTime();
	position[1].x += 1500.0f * g_gameTime->GetFrameDeltaTime();

	back[1].SetPosition(position[0]);
	back[2].SetPosition(position[1]);

	back[1].Update();
	back[2].Update();

	if (position[0].x <= 0.0f && position[1].x >= 0.0f)
	{
		isMoveFinish = true;
	}
}