#include "stdafx.h"
#include "GameOver.h"
#include "Result.h"
#include "Title.h"
#include "Game.h"
#include "SoundManager.h"

namespace
{
	const char* OVERFAIL_PATH_1 = "Assets/Sprite/GameOver.dds";
}

bool GameOver::Start()
{
	m_gameOver.Init(OVERFAIL_PATH_1, 1920.0f, 1080.0f);
	m_YfontRender.SetText(L"Yボタンでタイトル");
	m_YfontRender.SetPosition(m_pos);
	m_YfontRender.SetScale(2.2f);
	return true;
}

void GameOver::Update()
{
	if (g_pad[0]->IsTrigger(enButtonY))
	{
		NewGO<Title>(0, "title");
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_clickSe = sound->PlayingSound(Sound::enSound_ClickSe, false, 3.0f);
		DeleteGO(this);
	}
}

void GameOver::Render(RenderContext& rc)
{
	//ゲームオーバーの描画。
	m_gameOver.Draw(rc);
	//テキストの描画(タイトルへ)。
	m_YfontRender.Draw(rc);
}