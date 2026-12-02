#include "stdafx.h"
#include "Result.h"
#include "UI.h"
#include "Game.h"
#include "FaseTime.h"

Result::Result()
{
	back[0].Init("Assets/sprite/black.DDS", 1920.0f, 1080.0f);
	back[1].Init("Assets/sprite/right.DDS", 1920.0f, 1080.0f);
	back[2].Init("Assets/sprite/left.DDS", 1920.0f, 1080.0f);
	back[3].Init("Assets/sprite/up.DDS", 1920.0f, 1080.0f);
	sentence.Init("Assets/sprite/sentence1.DDS", 1920.0f, 1080.0f);
	next.Init("Assets/sprite/sentence2.DDS", 1920.0f, 1080.0f);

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
			game->ReSet();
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

		if (phaseCount_keta == 2)
		{
			number[counts[0]].Draw(rc);
		}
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