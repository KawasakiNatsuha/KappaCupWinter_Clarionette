#pragma once

class Enemy;
class UI;
class FaseTime;
class Platform;

class Bullet:public IGameObject
{
public:
	Bullet();
	~Bullet();
	void Update();
	void Render(RenderContext& rc);
	void BulletMove();
	void Fire(const Vector3& pos, const Vector3& dir,int attack,int bulletNumber);
	void Hit();

	//移動する方向
	Vector3 bulletMoveVec;
	//弾の座標
	Vector3 bulletPos;
	//弾の移動速度
	float bulletMoveSpeed = 550.0f;

	//弾の種類(memo::後で増やすこと)
	enum noteState
	{
		//四分音符
		quarterNote,
		//八分音符
		eighthNote,
		//連符
		duplet,
	};

	noteState BulletKind;
	int BulletNumber;

	//攻撃力
	int Attack = 5;

	//二分休符に強化されたか
	bool IsBuff = false;

private:
	//弾のモデル
	ModelRender bulletModel[3];

	GameTime gameTime;

	// 弾が飛んだ距離の上限
	float m_maxDistance = 3000.0f;

	// 発射地点
	Vector3 m_startPos;

	//敵との衝突判定用
	Enemy* enemy;
	//エフェクト表示用
	UI* ui;
	//弾の一括削除用
	FaseTime* faseTime;
};

