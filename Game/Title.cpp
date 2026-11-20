#include "stdafx.h"
#include "Title.h"

Title::Title()
{
	first[0].Init("Assets/sprite/title_back1.DDS", 1920.0f, 1080.0f);
	first[1].Init("Assets/sprite/title_note.DDS", 1920.0f, 1080.0f);
	first[2].Init("Assets/sprite/title_sentence.DDS", 1920.0f, 1080.0f);
	all.Init("Assets/sprite/title_back2.DDS", 2840.0f, 2160.0f);
	after[0].Init("Assets/sprite/title_rogo.DDS", 1920.0f, 1080.0f);
	after[1].Init("Assets/sprite/title_start1.DDS", 1920.0f, 1080.0f);
	after[2].Init("Assets/sprite/title_config1.DDS", 1920.0f, 1080.0f);
	after[3].Init("Assets/sprite/title_start2.DDS", 1920.0f, 1080.0f);
	after[4].Init("Assets/sprite/title_config2.DDS", 1920.0f, 1080.0f);
}

Title::~Title()
{

}

void Title::Update()
{
	switch (titleState)
	{
	case wait:
		if (g_pad[0]->IsPressAnyKey())
		{
			titleState = move;
		}
		break;
	case move:
		break;
	case title:
		break;
	default:
		break;
	}
}

void Title::SpriteUpdate()
{
	switch (titleState)
	{
	case wait:
		break;
	case move:
		break;
	case title:
		break;
	default:
		break;
	}
}

void Title::Render(RenderContext& rc)
{
	
}