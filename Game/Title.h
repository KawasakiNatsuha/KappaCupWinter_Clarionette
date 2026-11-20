#pragma once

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

	enum state
	{
		wait,			//最初のボタン入力待機画面
		move,			//タイトルへ移動中
		title,			//本タイトル画面
	};

	state titleState = wait;
};

