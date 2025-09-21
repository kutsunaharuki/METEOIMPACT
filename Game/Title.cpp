#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "Load.h"
#include "SoundManager.h"

namespace
{
	const char* SPRITE_PATH_1 = "Assets/Sprite/Title.dds";
}

bool Title::Start()
{
	//m_titleFontRender.SetText(L"メテオインパクト");
	//m_titleFontRender.SetPosition(m_pos);
	//m_titleFontRender.SetScale(3.0f);
	//m_titleFontRender.SetColor(g_vec4White);

	m_AfontRender.SetText(L"Xボタンでスタート");
	m_AfontRender.SetPosition({ -350,-240.0f,0.0f });
	m_AfontRender.SetScale(2.6f);

	m_titleRender.Init(SPRITE_PATH_1, 1920.0f, 1080.0f);

	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_titleBGM = sound->PlayingSound(Sound::enSound_TitleBGM, true, 3.0f);
	return true;
}

void Title::Update()
{
	if (g_pad[0]->IsTrigger(enButtonX))
	{
		NewGO<Load>(0, "load");
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_clickSe = sound->PlayingSound(Sound::enSound_ClickSe, false, 3.0f);
		DeleteGO(m_titleBGM);
		DeleteGO(this);
	}

	switch (m_state) {
	case enState_FadeIn:
		m_currentAlpha -= 0.5f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha <= 0.0f) {
			m_currentAlpha = 0.0f;
			m_state = enState_FadeOut;
		}
		break;
	case enState_FadeOut:
		m_currentAlpha += 0.5f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha >= 1.0f) {
			m_currentAlpha = 1.0f;
			m_state = enState_FadeIn;
		}
		break;
	}
}

void Title::Render(RenderContext& rc)
{
	m_titleRender.Draw(rc);
	//m_titleFontRender.Draw(rc);
	if (m_currentAlpha > 0.0f) {
		m_AfontRender.SetColor({ 5.0f,m_currentAlpha,m_currentAlpha,m_currentAlpha });
		m_AfontRender.Draw(rc);
	}
}