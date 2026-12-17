#include "stdafx.h"
#include "Loading.h"
#include "Player.h"
#include "Enemy.h"
#include "DebugStage.h"

Loading::Loading()
{
	back.Init("Assets/sprite/Loading/loading.DDS", 1920.0f, 1080.0f);
	finishBack.Init("Assets/sprite/Loading/Finishloading.DDS", 1920.0f, 1080.0f);
	topix[0].Init("Assets/sprite/Loading/topix1.DDS", 1920.0f, 1080.0f);
	topix[1].Init("Assets/sprite/Loading/topix2.DDS", 1920.0f, 1080.0f);
	topix[2].Init("Assets/sprite/Loading/topix3.DDS", 1920.0f, 1080.0f);
	topix[3].Init("Assets/sprite/Loading/topix4.DDS", 1920.0f, 1080.0f);
	topix[4].Init("Assets/sprite/Loading/topix5.DDS", 1920.0f, 1080.0f);
	topix[5].Init("Assets/sprite/Loading/topix6.DDS", 1920.0f, 1080.0f);
	topix[6].Init("Assets/sprite/Loading/topix7.DDS", 1920.0f, 1080.0f);
	topix[7].Init("Assets/sprite/Loading/topix8.DDS", 1920.0f, 1080.0f);
	topix[8].Init("Assets/sprite/Loading/topix9.DDS", 1920.0f, 1080.0f);
	topix[9].Init("Assets/sprite/Loading/topix10.DDS", 1920.0f, 1080.0f);

	player = FindGO<Player>("player");

	enemy = NewGO<Enemy>(0, "enemy");
	enemy->Deactivate();
	debugStage = NewGO<DebugStage>(0, "debugstage");
}

Loading::~Loading()
{

}

void Loading::Update()
{
	allDeltaTime += g_gameTime->GetFrameDeltaTime();
	topixDeltaTime += g_gameTime->GetFrameDeltaTime();

	if (topixDeltaTime >= 5.0f)
	{
		topixIndex += 1;
		if (topixIndex >= 10)
		{
			topixIndex = 0;
		}
		topixDeltaTime = 0.0f;
	}

	enemy->Activate();

	switch (stageNumber)
	{
	case 0:
		enemy->modelNumber = 0;
		enemy->Init(100, 10, 0.1f, 100.0f, 1.0f);
		break;
	case 1:
		enemy->modelNumber = 1;
		enemy->Init(200, 15, 0.05f, 150.0f, 0.5f);
		break;
	case 2:
		enemy->modelNumber = 2;
		enemy->Init(300, 20, 0.025f, 180.0f, 0.25f);
		break;
	default:
		break;
	}

	if (allDeltaTime >= 6.0f)
	{
		if (g_pad[0]->IsPressAnyKey() == true)
		{
			player->isInGame = true;
			player->position = { 0.0f,0.0f,0.0f };
			player->rotation.SetRotationDegY(0.0f);

			//ローディング画面を初期化して非アクティブへ
			stageNumber = 0;
			allDeltaTime = 0;
			topixDeltaTime = 0;
			this->Deactivate();
		}
	}
}

void Loading::Render(RenderContext& rc)
{
	if (allDeltaTime < 5.0f)
	{
		back.Draw(rc);
	}
	else
	{
		finishBack.Draw(rc);
	}

	topix[topixIndex].Draw(rc);
}