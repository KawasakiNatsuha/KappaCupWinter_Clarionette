#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "GameCamera.h"
#include "DebugStage.h"
#include "Enemy.h"
#include "EnemyBullet.h"
#include "PlatformManeger.h"
#include "FaseTime.h"
#include "Platform.h"
#include "UI.h"
#include "Bullet.h"
#include "Sound.h"
#include "Pause.h"
#include "Title.h"

bool Game::Start()
{	
	ui = NewGO<UI>(0, "ui");
	player = NewGO<Player>(0, "player");
	gameCamera = NewGO<GameCamera>(0, "gamecamera");
	NewGO<Pause>(0, "puase");
	faseTime = NewGO<FaseTime>(0, "faseTime");

	//音
	sound = NewGO<Sound>(0, "sound");

	//テスト用初期化
	ui->InitUI();

	//スカイキューブ
	SkyCube* skyCube = NewGO<SkyCube>(0, "skycube");
	skyCube->SetType(enSkyCubeType_NightToon_2);
	skyCube->SetScale(5000.0f);
	g_renderingEngine->SetAmbientByIBLTexture(skyCube->GetTextureFilePath(), 0.5f);

	//memo::仮のBGM再生
	IsPlaySound(100);

	NewGO<Title>(0, "title");

	return true;
}

void Game::Update()
{
	
}

void Game::Render(RenderContext& rc)
{
	
}

void Game::Blinking(float interval, ModelRender& model, RenderContext& rc)
{
	deltaTime += gameTime.GetFrameDeltaTime();
	if (deltaTime >= interval)
	{
		isDrow = !isDrow;
		deltaTime -= interval;
	}

	if (isDrow == true)
	{
		model.Draw(rc);
	}
}

//初期化・リセット
void Game::ReSet()
{
	if (isInGame == true)
	{
		if (enemy == nullptr)
		{
			enemy = NewGO<Enemy>(0, "enemy");
			debugStage = NewGO<DebugStage>(0, "debugstage");
		}
		enemy->Init(100, 10, 0.1f, 100.0f, 1.0f);
	}
	for (auto platforms : FindGOs<Platform>("platform"))
	{
		platforms->Init();
	}
	if (player->platformManeger != nullptr)
	{
		DeleteGO(player->platformManeger);
	}
	for (auto enemyBullets : FindGOs<EnemyBullet>("enemyBullet"))
	{
		enemyBullets->Deactivate();
	}
	for (auto bullets : FindGOs<Bullet>("bullet"))
	{
		bullets->Deactivate();
	}
	player->Init();
	faseTime->Init();
	//初期足場
	platform = NewGO<Platform>(0, "platform");
	platform->noteIndex = 2;
	platform->InitPlatform();
	if (isInGame == false)
	{
		DeleteGO(platform);
	}
}

void Game::IsPlaySound(int numbers)
{
	if (numbers <= 100)
	{
		sound->PlaySE(numbers);
	}
	else
	{
		sound->PlayBGM(numbers);
	}
}