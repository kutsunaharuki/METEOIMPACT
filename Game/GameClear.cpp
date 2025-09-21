#include "stdafx.h"
#include "GameClear.h"
#include "Game.h"
#include "Result.h"
#include "Title.h"
#include "SoundManager.h"

namespace
{
	const char* CLEARFAIL_PATH_1 = "Assets/Sprite/GameClear.dds";
}

bool GameClear::Start()
{
	m_gameClear.Init(CLEARFAIL_PATH_1, 1920.0f, 1080.0f);
	m_YfontRender.SetText(L"Yボタンでタイトル");
	m_YfontRender.SetPosition(m_pos);
	m_YfontRender.SetScale(2.2f);
	return true;
}

void GameClear::Update()
{
	if (g_pad[0]->IsTrigger(enButtonY))
	{
		NewGO<Title>(0, "title");
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_clickSe = sound->PlayingSound(Sound::enSound_ClickSe, false, 3.0f);
		DeleteGO(this);
	}
}

void GameClear::Render(RenderContext& rc)
{
	//ゲームクリアの描画。
	m_gameClear.Draw(rc);
	//Yボタンフォントの描画。
	m_YfontRender.Draw(rc);
}