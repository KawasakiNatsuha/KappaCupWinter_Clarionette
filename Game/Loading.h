#pragma once


class Loading:public IGameObject
{
public:
private:
	SpriteRender back;				//ローディング画面の背景
	SpriteRender finishBack;		//ローディング終了後の背景
	SpriteRender topix[10];			//下の方に出るトピックス
};

