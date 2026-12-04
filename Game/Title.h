#pragma once

class Game;

class Title:public IGameObject
{
public:
	Title();
	~Title();
	void Update();
	void SpriteUpdate();
	void Render(RenderContext& rc);

private:
	SpriteRender first[3];		//最初の画像。0が背景、1が音符、2が文字
	SpriteRender all;			//タイトル画面の全体図。ボタン入力で置き換え
	SpriteRender after[5];		//後の画像。0がロゴ、1がスタート1、2がコンフィグ1、3がスタート2、4がコンフィグ2

	EnButton startButton = enButtonA;		//決定のボタン。設定の反転のオンオフで切り替わる。

	Game* game;

	enum state
	{
		wait,			//最初のボタン入力待機画面
		move,			//タイトルへ移動中
		title,			//本タイトル画面
	};
	state titleState = wait;

	bool select = true;				//カーソルの位置。trueが左(スタート)、falseが右(コンフィグ)
	bool noteRumine = false;		//trueだと不透明度+、falseだと不透明度-。音符用。
	bool sentenceRumine = false;	//trueだと不透明度+、falseだと不透明度-。文字用。
	bool dopagakiButton = false;	//タイトルの移動中、いずれかのボタン入力でドパガキモードになる
	bool startON = false;			//タイトル到達後、左右どちらかの入力でtrueになる。
	float noteColoer = 0.5f;		//最初の画面の音符の不透明度。
	float sentenceColoer = 1.0f;	//最初の画面の文字の不透明度。
	float allColoer = 0.0f;
	float moveSpeed = 100.0f;		//タイトルの全体像の移動速度。
	float afterColoer = 0.0f;		//タイトルロゴ、文字のフェードインのための不透明度。
	float nowPos = 550.0f;			//移動速度の変化に使う基準値。
	Vector3 allPos;					//全体的なタイトル画面の座標。始めは上の方を写し、徐々に下がっていく
};

