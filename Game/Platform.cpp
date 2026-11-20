#include "stdafx.h"
#include "Platform.h"
#include "FaseTime.h"
#include "Bullet.h"
#include "EnemyBullet.h"

Platform::Platform()
{
	
}

Platform::~Platform()
{

}

void Platform::InitPlatform()
{
	//初期化
	if (noteIndex == 0)
	{
		note[0].Init("Assets/modelData/note_quarterNote.tkm");
	}
	if (noteIndex == 1)
	{
		note[1].Init("Assets/modelData/note2.tkm");
	}
	if (noteIndex == 2)
	{
		note[2].Init("Assets/modelData/note3.tkm");
	}
	if (noteIndex == 3)
	{
		note[3].Init("Assets/modelData/quarterRest.tkm");
	}
	if (noteIndex == 4)
	{
		note[4].Init("Assets/modelData/halfRest.tkm");
	}

	note[noteIndex].SetPosition(notePos);
	note[noteIndex].SetRotation(noteRotate);
	if (noteIndex != 4)
	{
		note[noteIndex].SetScale(1.5f, 1.5f, 1.5f);
	}
	if (noteIndex == 3)
	{
		note[noteIndex].SetScale(3.0f, 3.0f, 3.0f);
	}
	note[noteIndex].Update();
	noteObject.CreateFromModel(note[noteIndex].GetModel(), note[noteIndex].GetModel().GetWorldMatrix());

	faseTime = FindGO<FaseTime>("faseTime");
	crieteFase = faseTime->TurnCount;

	isInit = true;
}

void Platform::Update()
{
	//足場の寿命が来ると削除
	if (dethFase == faseTime->TurnCount - crieteFase)
	{
		DeleteGO(this);
	}

	//HPが尽きても削除
	if (platformHP <= 0)
	{
		DeleteGO(this);
	}
}

void Platform::Hit(int Index, int attack)
{
	//敵の弾を防ぐ
	if (noteIndex == 3 && Index == 1)
	{
		platformHP -= attack;

		if (platformHP <= 0)
		{
			DeleteGO(this);
		}
	}
	//自分の弾を強化する
	else if (noteIndex == 4 && Index == 2)
	{
		if (bullet->IsBuff == false)
		{
			bullet->Attack *= 2;
			bullet->IsBuff = true;
		}
	}
}

void Platform::Render(RenderContext& rc)
{
	if (dethFase - (faseTime->TurnCount - crieteFase) == 1)
	{
		game.Blinking(0.3, note[noteIndex], rc);
	}
	else
	{
		note[noteIndex].Draw(rc);
	}
}

void Platform::Init()
{
	DeleteGO(this);
}