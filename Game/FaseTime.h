#pragma once
#include <random>

class Player;
class UI;
class Game;

class FaseTime:public IGameObject
{
public:
	FaseTime();
	~FaseTime();
	void Update();
	void Render(RenderContext& rc);
	void Init();

	enum Fase
	{
		attackFase,
		evadeFase,
	};
	Fase nowFase = evadeFase;		//現在のフェーズ
	int TurnCount = 0;				//経過ターン
	int faseTimer = 0;				//制限時間(変わる方)

	//抽選された音符(三択)
	int nowNoteIndex[3];

private:
	FontRender timeFont;
	GameTime gameTime;
	wchar_t font[256];		//残り時間表示用フォント
	int firstTime = 15;     //制限時間(変わらない方)
	float deltaTime;		//1フレームの経過時間
	Player* player;			//プレイヤー(フェーズ切り替え時に攻撃モードに戻すのに使う)
	UI* ui;					//UI(フェーズ切り替え時の演出に使う)
	Game* game;
	
	std::mt19937 gen;		//乱数
	std::uniform_int_distribution<int> notemode;		//音符の種類抽選
	std::uniform_int_distribution<int> item;			//アイテムが出るかどうか
	std::uniform_int_distribution<int> itemPos;			//アイテムの種類

	int isBefereItem = 0;								//前回アイテムが発生したターンと現在のターンの差
	bool isItem = false;								//アイテムが発生しているかどうか
	Vector3 randPos;									//アイテムが発生する座標
	int itemIndex = 0;									//発生するアイテムの種類
};

