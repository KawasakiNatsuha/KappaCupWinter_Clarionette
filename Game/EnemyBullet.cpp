#include "stdafx.h"
#include "EnemyBullet.h"
#include "Player.h"
#include "FaseTime.h"
#include "Platform.h"

EnemyBullet::EnemyBullet()
{
	debugBullet.Init("Assets/modelData/enemyBullet.tkm");
	faseTime = FindGO<FaseTime>("faseTime");
	player = FindGO<Player>("player");
}

EnemyBullet::~EnemyBullet()
{

}

void EnemyBullet::Fire(const Vector3& pos, const Vector3& dir, int attack)
{
	bulletPos = pos;
	bulletMoveVec = dir;
	m_startPos = pos;
	Attack = attack;

	debugBullet.SetPosition(bulletPos);

	debugBullet.Update();

	isInit = true;

	Activate();
}

void EnemyBullet::Update()
{
	// 使用中でなければ処理しない
	if (IsActive() == false)
	{
		return;
	}
	if (player == nullptr)
	{
		isInit = false;
		Deactivate();
		return;
	}

	if (faseTime == nullptr)
	{
		faseTime = FindGO<FaseTime>("faseTime");
	}

	if (player->isWait == true)
	{
		return;
	}

	if (faseTime->nowFase == FaseTime::Fase::attackFase)
	{
		isInit = false;
		Deactivate();
		return;
	}

	for (auto platform : FindGOs<Platform>("wall"))
	{
		Vector3 diff = platform->notePos - bulletPos;
		Vector3 diffUp = { diff.x,diff.y + 500.0f,diff.y };
		if (diff.LengthSq() <= 2000.0f)
		{
			platform->Hit(1, Attack);
			isInit = false;
			Deactivate();
			break;
		}
		else if (diffUp.LengthSq() <= 4000.0f)
		{
			platform->Hit(1, Attack);
			isInit = false;
			Deactivate();
			break;
		}
	}

	if (player->deleteEnemyBullet == true)
	{
		Init();
	}

	BulletMove();
	Hit();
	debugBullet.Update();
}

void EnemyBullet::Render(RenderContext& rc)
{
	if (IsActive() == true && isInit == true)
	{
		debugBullet.Draw(rc);
	}
}

void EnemyBullet::BulletMove()
{
	// 使用中でなければ処理しない
	if (IsActive() == false)
	{
		return;
	}
	//フレームごとの経過時間
	float deltaTime = gameTime.GetFrameDeltaTime();
	bulletPos += bulletMoveVec * bulletMoveSpeed * deltaTime * -1.0f;
	debugBullet.SetPosition(bulletPos);

	// 発射地点から一定距離を飛んだら再利用可能にする
	Vector3 diff = bulletPos - m_startPos;

	if (diff.LengthSq() >= m_maxDistance * m_maxDistance)
	{
		isInit = false;
		Deactivate();
		return;
	}
}

void EnemyBullet::Hit()
{
	// 使用中でなければ処理しない
	if (IsActive() == false)
	{
		return;
	}
	if (player != nullptr)
	{
		//当たり判定
		Vector3 diff = bulletPos - player->position;
		//縦の当たり判定
		Vector3 enemyUp = player->position;
		enemyUp.y += 70.0f;
		Vector3 diffUp = bulletPos - enemyUp;
		//弾が当たり判定の内部に行ったら
		if (diff.LengthSq() <= 1600.0f)
		{
			player->Hit(Attack);
			isInit = false;
			Deactivate();
			return;
		}
		else if (diffUp.LengthSq() <= 1600.0f)
		{
			player->Hit(Attack);
			isInit = false;
			Deactivate();
			return;
		}
	}
}

void EnemyBullet::Init()
{
	Deactivate();
}