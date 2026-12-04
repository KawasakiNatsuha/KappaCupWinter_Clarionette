#pragma once
class DebugStage : public IGameObject
{
public:
	DebugStage();
	~DebugStage();
	void Update();
	void Render(RenderContext& rc);

	ModelRender modelRender[11];
	ModelRender kabe;
	PhysicsStaticObject physicsStaticObject;
	int maxModel = 11;			//オブジェクトの最大数
	float rots[11] = { 100.0f,50.0f,30.0f,80.0f,0.0f,130.0f,0.0f,150.0f,180.0f,30.0f,50.0f };
	Quaternion quats[11];
	Vector3 positions[11] = 
	{
		{ 900.0f,0.0f,800.0f },
		{ -600.0f,100.0f,900.0f },
		{ -1000.0f,400.0f,900.0f },
		{ 1500.0f,300.0f,0.0f } ,
		{-1300.0f,-10.0f,100.0f},
		{1200.0f,800.0f,-600.0f},
		{-1500.0f,0.0f,-500.0f},
		{300.0f,500.0f,1300.0f},
		{400.0f,100.0f,-1600.0f},
		{-1600.0f,400.0f,-1500.0f},
		{-1200.0f,-200.0f,-1000.0f}
	};
};

