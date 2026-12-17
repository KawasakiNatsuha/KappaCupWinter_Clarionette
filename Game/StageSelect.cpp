
//ステージセレクト(難易度選択)画面のシーンクラス。

#include "stdafx.h"
#include "StageSelect.h"
#include "Player.h"
#include "Enemy.h"
#include "Game.h"
#include "Loading.h"

StageSelect::StageSelect()
{
	//モデルの初期化
	box.Init("Assets/modelData/stageSelectBox.tkm");
	textBox.Init("Assets/modelData/textBox.tkm");
	box.SetScale({ 0.5f,0.5f,0.5f });
	textBox.SetScale({ 0.5f,0.5f,0.5f });
	box.Update();
	textBox.Update();
	boxObject.CreateFromModel(box.GetModel(), box.GetModel().GetWorldMatrix());
	textObject.CreateFromModel(textBox.GetModel(), textBox.GetModel().GetWorldMatrix());

	//画像の初期化
	stageIcon[0].Init("Assets/sprite/piano_Icon.DDS", 518.0f, 330.0f);
	stageIcon[1].Init("Assets/sprite/vaio_Icon.DDS", 518.0f, 330.0f);
	stageIcon[2].Init("Assets/sprite/clari_Icon.DDS", 518.0f, 330.0f);

	player = FindGO<Player>("player");
	game = FindGO<Game>("game");

	loading = NewGO<Loading>(0, "loading");
	loading->Deactivate();
}

StageSelect::~StageSelect()
{
	
}

void StageSelect::Update()
{
	box.Update();
	textBox.Update();

	for (int i = 0;i < 3;i++)
	{
		g_camera3D->CalcScreenPositionFromWorldPosition(iconPosS[i], iconPosW[i]);
		stageIcon[i].SetPosition({ iconPosS[i].x,iconPosS[i].y,0.0f });
		stageIcon[i].Update();

		//ステージの詳細画像が表示されている間
		if (player->position.x<iconXPosB[i] && player->position.x> iconXPosL[i])
		{
			if (player->position.z<iconZPosB[i] && player->position.z> iconZPosL[i])
			{
				if (g_pad[0]->IsTrigger(enButtonA))
				{
					//ここからバトルの初期化！
					loading->Activate();
					loading->stageNumber = i;
					game->isInGame = true;
					game->ReSet();
					DeleteGO(this);
				}
			}
		}
	}
}

void StageSelect::Render(RenderContext& rc)
{
	box.Draw(rc);
	textBox.Draw(rc);

	for (int i = 0;i < 3;i++)
	{
		if (player->position.x<iconXPosB[i] && player->position.x> iconXPosL[i])
		{
			if (player->position.z<iconZPosB[i] && player->position.z> iconZPosL[i])
			{
				stageIcon[i].Draw(rc);
			}
		}
	}
}