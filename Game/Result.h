#pragma once

class UI;
class Game;
class FaseTime;
class Player;
class StageSelect;

class Result:public IGameObject
{
public:
	Result();
	void Update();
	void Render(RenderContext& rc);
	void Move();
private:
	SpriteRender back[4];			//背景の黒画像、垂れ幕右、垂れ幕左、垂れ幕上
	SpriteRender sentence;			//表示する白文字
	SpriteRender next;				//不透明度で点滅させる文字
	SpriteRender turnUI[2][10];		//表示する経過ターン数
	int turn;						//累計経過ターン数
	float coler;					//不透明度
	bool PorM;						//不透明度が上がるか下がるか

	bool isMoveFinish = false;		//垂れ幕が動くアニメーションが終了したかどうか
	Vector3 position[2];			//垂れ幕の座標(0=垂れ幕右、1=垂れ幕左)

	int phaseCount_keta = 0;		//経過ターンの桁(最大2)
	int counts[2];					//経過ターンの各数

	Game* game;
	FaseTime* faseTime;
	UI* ui;
};

