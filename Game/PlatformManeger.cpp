#include "stdafx.h"
#include "PlatformManeger.h"
#include "Player.h"
#include "Platform.h"

PlatformManeger::PlatformManeger()
{
	
}

PlatformManeger::~PlatformManeger()
{

}

void PlatformManeger::PlatformManegerInit()
{
	//モデル読み込み
	if (noteGorIndex == 0)
	{
		noteGor[0].IniTranslucent("Assets/modelData/note_quarterNote_Gor.tkm");
	}
	if (noteGorIndex == 1)
	{
		noteGor[1].IniTranslucent("Assets/modelData/note2_Gor.tkm");
	}
	if (noteGorIndex == 2)
	{
		noteGor[2].IniTranslucent("Assets/modelData/note3_Gor.tkm");
	}
	if (noteGorIndex == 3)
	{
		noteGor[3].IniTranslucent("Assets/modelData/quarterRest_Gor.tkm");
	}
	if (noteGorIndex == 4)
	{
		noteGor[4].IniTranslucent("Assets/modelData/halfRest_Gor.tkm");
	}

	//半透明モデル限定初期化
	rotX.SetRotationDegX(-90.0f);
	if (noteGorIndex != 4)
	{
		noteGor[noteGorIndex].SetScale(1.5f, 1.5f, 1.5f);
	}
	if (noteGorIndex == 3)
	{
		noteGor[noteGorIndex].SetScale(3.0f, 3.0f, 3.0f);
	}

	noteGor[noteGorIndex].SetRotation(noteRotate);

	//playerを更新
	player = FindGO<Player>("player");
}

void PlatformManeger::Update()
{
	if (player->isWait == true)
	{
		return;
	}

	//足場の操作
	Operation();

	//カメラの向きとplayerの座標、入力に応じて座標を決める
	noteGorPos = player->position + g_camera3D->GetForward() * depth;

	//座標＆角度の更新
	noteGor[noteGorIndex].SetPosition(noteGorPos);
	rotY.SetRotationDegY(rot);

	//X軸回転とY軸回転を合成
	noteRotate = rotY * rotX;

	noteGor[noteGorIndex].SetRotation(noteRotate);

	noteGor[noteGorIndex].Update();
}

//足場を操作する
void PlatformManeger::Operation()
{
	//奥行きの操作
	if (g_pad[0]->IsPress(nearButton))
	{
		depth -= 10.0f;
	}
	if (g_pad[0]->IsPress(farButton))
	{
		depth += 10.0f;
	}
	if (depth <= 300.0f)
	{
		depth = 300.0f;
	}
	if (depth >= 1000.0f)
	{
		depth = 1000.0f;
	}

	//回転操作
	if (g_pad[0]->IsPress(rotButtonR))
	{
		rot += 4.0f;
	}
	if (g_pad[0]->IsPress(rotButtonL))
	{
		rot -= 4.0f;
	}
}

//足場を設置する
void PlatformManeger::PlatformInstallation()
{
	//半透明モデルの座標、形状を受け継ぐ
	if (noteGorIndex < 3)
	{
		platform = NewGO<Platform>(0, "platform");
	}
	else if (noteGorIndex == 3)
	{
		platform = NewGO<Platform>(0, "wall");
	}
	else if (noteGorIndex == 4)
	{
		platform = NewGO<Platform>(0, "wall2");
	}
	platform->notePos = noteGorPos;
	platform->noteIndex = noteGorIndex;
	platform->noteRotate = rotY;
	platform->Index = platformIndex;
	platformIndex += 1;
	//引継ぎが終わったら足場の初期化作業
	platform->InitPlatform();

	//半透明モデルを削除
	//player->platformManeger = nullptr;
	DeleteGO(this);
}

void PlatformManeger::Render(RenderContext& rc)
{
	noteGor[noteGorIndex].Draw(rc);
}