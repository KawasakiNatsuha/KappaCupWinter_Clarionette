#pragma once

class Player;
class Enemy;
class FaseTime;
class Game;

class UI:public IGameObject
{
public:
	UI();
	~UI();
	void Update();
	void Render(RenderContext& rc);
	void GageUpdate();					//HPゲージの更新
	void FontUI(RenderContext& rc);		//数字フォントの表示
	void ChangePhase();
	void ChangeAction();
	void GameOber(RenderContext& rc);
	void Init();

	//画像読み込みをコンストラクタですると絶対ごちゃつくのでここで代用。
	void InitUI();

	/// <summary>
	/// エフェクトの再生。
	/// </summary>
	/// <param name="effectNumber">再生したいエフェクトの番号。1=敵に音符が当たった際のエフェクト/2=ステージの限界点に到達した際のエフェクト</param>
	/// <param name="position">エフェクトを表示する座標</param>
	/// <param name="rotate">座標限界の時のみ使う。1でX軸回転、2でY軸回転となる</param>
	/// <param name="itemIndex">アイテムの種類。</param>
	void PlayEffects(int effectNumber, Vector3 position, int rotate = 0, int itemIndex = 0);

	/// <summary>
	/// カード抽選演出。
	/// </summary>
	void CardLottery();

	//アイテムが出現したときの通知
	void PlayItem();

	//アイテムをゲットしたときの通知
	void GetItem(int index)
	{
		itemIndex = index - 1;
		itemGet = true;
	}

	//アイテムの消去
	void DeleteItem();

	//フェーズ切り替え演出中かどうか
	bool IsChange = false;

	int PhaseIndex;

	// ゲーム内フォント。とりあえず数字だけ。配列の数字と実際の画像の数字は一致させること。
	SpriteRender NumberFont[11];

	EnButton chooseButton = enButtonA;

private:
	//インゲーム中のUI。0は画面全体の固定UI、1は自分のHPバー、2は敵のHPバー、3はHPバーの背景、4は照準。
	SpriteRender InGameUI[6];
	//現在の音符を表すUI。player、platform等の配列番号と一致している。
	SpriteRender noteUI[5];
	//フェーズ切り替えの際のUI。0はプレイヤーの攻撃フェーズ、1は敵の攻撃フェーズに切り替わる際の画像
	SpriteRender ChangePhaseUI[2];
	//フェーズをわかりやすく表すためのUI。0はプレイヤー、1は敵のフェーズ時にうっすら表示するフィルター的なもの
	SpriteRender PhaseUI[2];
	//抽選時のカード。EXは裏面。
	SpriteRender CardKind[3][6];
	//抽選時の背景と選択肢。1=背景、2=選択時のフレーム
	SpriteRender ChooseTime[2];
	//ゲームオーバー時のフェードインに使う画像。1=背景、2=常に表示させる画像、3=カーソル
	SpriteRender GameOberUI[3];
	//プレイヤーのモードを可視化するためのUI。
	SpriteRender PlayerModeUI[3];
	//アイテムが出現したことを通知するためのUI。
	SpriteRender ItemSpon;
	//アイテムをゲットしたことを通知するためのUI。
	SpriteRender isGetItem[5];
	
	//カードの座標。
	Vector3 CardPos[3];
	enum CardStep
	{
		move,		//上から降りてくる
		stop,		//止まって裏返る
		choose,		//選んでもらう
		fadeOut		//選択後、消える
	};
	CardStep State;

	//ここからエフェクト
	Effect HitEfeccts;			//攻撃が敵に命中したときのエフェクト
	Effect RimitEffects;		//ステージの端に言ったら出る予定だったエフェクト(もう却下)
	Effect Ryuusi;				//なんか情報量増やすための粒子エフェクト
	Effect Item[6];				//アイテムのエフェクト(0=ハイライト用の灰色、1=紫、2=緑、3=赤、4=青、5=オレンジ)
	Effect BuffEffect[3];		//バフ効果のエフェクト(0=攻撃力アップ、1=弾性能アップ、2=ジャンプ回数追加)

	//エフェクトの角度
	Quaternion EfectRotate;

	Vector3 position;					//フェーズ切り替え演出の座標
	float startPosition = 1000.0f;		//フェーズ切り替え時の画像の初期座標
	float endPosition = 0.0f;			//画像の終了時の座標
	float easingRadio;					//お試し(多分うまくいってない)
	float stopTime = 1.5f;				//フェーズ切り替え演出の停止時間
	bool faseChanged = false;			//フェーズ切り替え演出中か
	Quaternion CardRot;					//カード回転演出のためのクォータニオン
	float rot;							//カード回転演出の角度
	bool StopCard[3] = { false };		//カードが止まったかどうか
	int cardCoose = 0;					//現在選んでいるカードの番号
	float deltaTime = 0.0f;				//1フレームの経過時間
	float coloer = 0.0f;				//フェードインのための不透明度
	Vector3 carPos;						//ゲームオーバー時のカーソルの座標
	bool Reset = false;
	bool IsitemSpon = false;			//アイテム出現しているか。表示が終わればfalse
	Vector3 SpomPos;					//出現通知の座標
	bool itemGet = false;				//アイテムをゲットした通知が表示されているかどうか
	int itemIndex = 0;					//通知に使うアイテムの種類
	Vector3 GetPos;						//ゲット通知の座標
	bool isBuffEffect = false;			//バフエフェクトが出る
	int buffIndex = 0;

	FaseTime* faseTime;
	Game* game;
	Player* player;
};

