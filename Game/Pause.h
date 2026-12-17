#pragma once

class Player;
class Game;
class UI;
class Enemy;
class StageSelect;

class Pause:public IGameObject
{
public:
	Pause();
	void Update();
	void Render(RenderContext& rc);
private:
	SpriteRender back;
	SpriteRender car;
	SpriteRender mode[2];
	SpriteRender mirrer[2];

	Vector3 carPos;
	Player* player;
	Game* game;
	UI* ui;
	int carPosNumber = 0;

	EnButton button = enButtonA;

	//0=オン、1=オフ
	int ConfigMode = 1;

	bool isMirrer = false;
};

