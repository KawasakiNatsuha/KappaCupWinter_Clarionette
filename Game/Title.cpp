#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include <cmath>
#include "StageSelect.h"

Title::Title()
{
	first[0].Init("Assets/sprite/title_back1.DDS", 1920.0f, 1080.0f);
	first[1].Init("Assets/sprite/title_note.DDS", 1920.0f, 1080.0f);
	first[2].Init("Assets/sprite/title_sentence.DDS", 1920.0f, 1080.0f);
	all.Init("Assets/sprite/title_back2.DDS", 1920.0f, 2160.0f);
	after[0].Init("Assets/sprite/title_rogo.DDS", 1920.0f, 1080.0f);
	after[1].Init("Assets/sprite/title_start1.DDS", 1920.0f, 1080.0f);
	after[2].Init("Assets/sprite/title_config1.DDS", 1920.0f, 1080.0f);
	after[3].Init("Assets/sprite/title_start2.DDS", 1920.0f, 1080.0f);
	after[4].Init("Assets/sprite/title_config2.DDS", 1920.0f, 1080.0f);

	allPos.y = -540.0f;
	all.SetPosition(allPos);
	all.SetMulColor({ 1.0f,1.0f,1.0f,allColoer });

	game = FindGO<Game>("game");
}

Title::~Title()
{

}

void Title::Update()
{
	switch (titleState)
	{
	case wait:
		if (g_pad[0]->IsPressAnyKey())
		{
			titleState = move;
		}
		break;
	case move:
		if (g_pad[0]->IsPressAnyKey())
		{
			dopagakiButton = true;
		}
		else
		{
			dopagakiButton = false;
		}
		break;
	case title:
		if (g_pad[0]->IsTrigger(enButtonLeft) or g_pad[0]->IsTrigger(enButtonRight))
		{
			if (startON == false)
			{
				startON = true;
			}
			else
			{
				select = !select;
			}
		}

		if (g_pad[0]->IsTrigger(startButton))
		{
			if (startON == false)
			{
				return;
			}

			if (select == true)
			{
				//スタート
				game->ReSet();
				NewGO<StageSelect>(0, "stageSelect");
				DeleteGO(this);
			}
			else
			{
				//設定
			}
		}
		break;
	default:
		break;
	}

	SpriteUpdate();
}

void Title::SpriteUpdate()
{
	switch (titleState)
	{
	case wait:
		//音符の明滅
		if (noteRumine == true)
		{
			noteColoer += 0.01f;
		}
		else
		{
			noteColoer -= 0.01f;
		}
		if (noteColoer >= 0.5f)
		{
			noteRumine = false;
		}
		if (noteColoer <= 0.0f)
		{
			noteRumine = true;
		}
		//文字の明滅
		if (sentenceRumine == true)
		{
			sentenceColoer += 0.01f;
		}
		else
		{
			sentenceColoer -= 0.01f;
		}
		if (sentenceColoer >= 1.0f)
		{
			sentenceRumine = false;
		}
		if (sentenceColoer <= 0.0f)
		{
			sentenceRumine = true;
		}

		first[1].SetMulColor({ 1.0f,1.0f,1.0f,noteColoer });
		first[2].SetMulColor({ 1.0f,1.0f,1.0f,sentenceColoer });

		for (int i = 0;i < 3;i++)
		{
			first[i].Update();
		}

		break;
	case move:
		if (allColoer >= 1.0f)
		{
			moveSpeed = nowPos - std::abs(allPos.y);
			//ドパガキモード中は3倍速
			if (dopagakiButton == true)
			{
				allPos.y += moveSpeed * g_gameTime->GetFrameDeltaTime() * 3;
			}
			else
			{
				allPos.y += moveSpeed * g_gameTime->GetFrameDeltaTime();
			}
			all.SetPosition(allPos);

			if (allPos.y >= 540.0f)
			{
				for (int i = 0;i < 5;i++)
				{
					after[i].SetMulColor({ 1.0f,1.0f,1.0f,afterColoer });
					after[i].Update();
				}
				titleState = title;
			}
		}
		else
		{
			allColoer += 0.05f;
			all.SetMulColor({ 1.0f,1.0f,1.0f,allColoer });
		}
		all.Update();

		break;
	case title:
		if (afterColoer < 1.0f)
		{
			afterColoer += 0.05f;
			for (int i = 0;i < 5;i++)
			{
				after[i].SetMulColor({ 1.0f,1.0f,1.0f,afterColoer });
				after[i].Update();
			}
		}
		break;
	default:
		break;
	}
}

void Title::Render(RenderContext& rc)
{
	switch (titleState)
	{
	case wait:
		for (int i = 0;i < 3;i++)
		{
			first[i].Draw(rc);
		}
		break;
	case move:
		first[0].Draw(rc);
		all.Draw(rc);
		break;
	case title:
		all.Draw(rc);
		after[0].Draw(rc);
		if (startON == false)
		{
			after[1].Draw(rc);
			after[2].Draw(rc);
		}
		else
		{
			if (select == true)
			{
				after[3].Draw(rc);
				after[2].Draw(rc);
			}
			else
			{
				after[1].Draw(rc);
				after[4].Draw(rc);
			}
		}
		break;
	default:
		break;
	}
}