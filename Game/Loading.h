#pragma once

class Player;

class Loading:public IGameObject
{
public:
	Loading();
	~Loading();
	void Update();
	void Render(RenderContext& rc);
private:
	SpriteRender back;				//ローディング画面の背景
	SpriteRender finishBack;		//ローディング終了後の背景
	SpriteRender topix[10];			//下の方に出るトピックス
	int topixIndex = 0;				//今表示しているトピックスの番号
	float allDeltaTime = 0;			//ロード画面が生成されてから累計の経過時間
	float topixDeltaTime = 0;		//今のトピックスが表示されてからの経過時間

	Player* player;
};

