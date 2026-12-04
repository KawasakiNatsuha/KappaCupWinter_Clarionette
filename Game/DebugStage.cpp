#include "stdafx.h"
#include "DebugStage.h"

DebugStage::DebugStage()
{
	for (int i = 0;i < maxModel;i++)
	{
		modelRender[i].Init("Assets/modelData/Note_Obj.tkm");
		modelRender[i].SetPosition(positions[i]);
		quats[i].SetRotationDegY(rots[i]);
		modelRender->SetRotation(quats[i]);
		modelRender[i].Update();
		//physicsStaticObject.CreateFromModel(modelRender[i].GetModel(), modelRender[i].GetModel().GetWorldMatrix());
	}
}

DebugStage::~DebugStage()
{

}

void DebugStage::Update()
{

}

void DebugStage::Render(RenderContext& rc)
{
	for (int i = 0;i < maxModel;i++)
	{
		modelRender[i].Draw(rc);
	}
}
