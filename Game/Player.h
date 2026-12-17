#pragma once
#include "ObjectPool.h"
#include "Bullet.h"

class PlatformManeger;
class FaseTime;
class Enemy;
class UI;
class Game;
class Plarform;

class Player:public IGameObject
	
{
public:
	Player();
	~Player();
	void Update();
	void Render(RenderContext& rc);
	void PlayerMove();
	void PlayerRotate();
	void ManagePlayerState();
	void PlayerAnimetion();
	void PlayerAttack();
	void Hit(int damege);
	void GameOber();
	void Init();
	void Item(int itemIndex);

	//メンバ変数。
	ModelRender modelRender;	//モデルレンダ―。
	Vector3 position;			//座標。
	enum EnAnimationClip {		//アニメーション。
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Jump,
		enAnimationClip_Run,
		enAnimationClip_Deth,
		enAnimationClip_Num,
	};
	AnimationClip animationClips[enAnimationClip_Num];		//アニメーションクリップ。
	CharacterController characterController;  //キャラクターコントローラー。
	Vector3 moveSpeed;		//移動速度。
	Quaternion rotation;  //クォータニオン。
	int playerState = 0;	//プレイヤーのステート(状態)を表す変数。
	Vector3 dushSpeed;		//慣性ジャンプに使うダッシュ速度

	PlatformManeger* platformManeger;

	//モード
	enum PlayerMode
	{
		attack,           //攻撃モード。攻撃ボタンで攻撃できる。
		installation,     //設置モード。位置を決めて足場を設置できる。
	};
	PlayerMode playerMode = attack;
	void PlayerModeChange(PlayerMode playermode);

	int HP = 100;				//playerのHP
	int MaxHP = 100;			//playerの最大HP
	int player_noteIndex = 0;	//音符の形状

	bool isWait = true;			//trueのとき他のクラスが停止する
	bool isRimit = false;		//敵から離れすぎているかどうか
	bool isPause = false;		//ポーズ中かどうか
	bool isInGame = false;		//ゲーム(戦闘)中かどうか

	bool pleseCameraReset = false;		//trueのときはカメラにリセットしてもらいたいとき

	//ボタン。memo::操作感を見ながら調整。
	EnButton attackButton = enButtonRB2;		//攻撃ボタン。
	EnButton platformButton = enButtonLB2;		//足場設置ボタン。
	EnButton switchButton = enButtonRB1;        //モード切替ボタン1。
	EnButton switchButton2 = enButtonLB1;		//モード切替ボタン2。
	EnButton jumpButton = enButtonA;			//ジャンプボタン。
	EnButton dashButton = enButtonB;			//ダッシュボタン。

	SpriteRender fadeOUT;			//ゲームオーバー時のフェードアウト用の黒画像
	float coloer = 0.0f;			//フェードアウトに使う不透明度


	int attackUp = 0;			//攻撃力アップ
	int CTdown = 0;				//CT短縮、速度アップ
	int jumpPlaus = 0;			//ジャンプ回数+1
	bool deleteEnemyBullet = false;		//trueになったとき敵の弾削除

private:
	//音符の種類に応じた発射クールタイム。memo::後で増やすよ
	float noteCoolTime[3] =
	{
		0.3,0.1,0.2
	};
	//その時のクールタイム。
	float coolTime;
	//音符の種類に応じた攻撃力。
	int noteAttack[3] =
	{
		5,1,3
	};

	GameTime gametime;

	//弾用のオブジェクトプール
	ObjectPool<Bullet> m_bulletPool;

	FaseTime* faseTime;
	UI* ui;
	Game* game;
	Enemy* enemy;

	int isJump = 0;		//二段ジャンプ用

	Vector3 buckPosition;		//落下したとき戻る座標

	int fallCount = 0;			//連続落下した回数(3回以上で初期の足場に戻る)
	bool inDamage = false;		//ダメージ後の無敵時間中か
	float invincibleTime = 3.0f;	//無敵時間

	FontRender posFont[3];

	bool isBuff = false;		//バフがかかっているかどうか
	int enemyBulletBuffer = 0;	//敵の弾削除からの経過フレーム
};

