#pragma once

class Game;
class Player;
class Enemy;
class Loading;

class StageSelect:public IGameObject
{
public:
	StageSelect();
	~StageSelect();
	void Update();
	void Render(RenderContext& rc);
private:
	ModelRender box;
	ModelRender textBox;
	PhysicsStaticObject boxObject;
	PhysicsStaticObject textObject;
	SpriteRender stageIcon[3];			//ステージセレクトの看板に表示するアイコン。0がピアノ～2がクラリ
	Vector3 iconPosW[3] =				//それぞれのアイコンが表示されるべきワールド座標。
	{
		{0.0f,-200.0f,-215.0f},
		{0.0f,-200.0f,215.0f},
		{-215.0f,-200.0f,0.0f}
	};
	Vector2 iconPosS[3];				//それぞれのアイコンが表示されるべきスクリーン座標。
	float iconXPosL[3]					//それぞれのアイコンが表示されるようになるx座標の小さい方。
	{
		-90.0f,-90.0f,-240.0f
	};
	float iconXPosB[3]					//それぞれのアイコンが表示されるようになるx座標の大きい方。
	{
		90.0f,90.0f,-190.0f
	};
	float iconZPosL[3]					//それぞれのアイコンが表示されるようになるz座標の小さい方。
	{
		-240.0f,190.0f,-90.0f
	};
	float iconZPosB[3]					//それぞれのアイコンが表示されるようになるz座標の大きい方。
	{
		-190.0f,240.0f,90.0f
	};

	Player* player;
	Enemy* enemy;
	Game* game;
	Loading* loading;
};

